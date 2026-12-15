// A replay's video on Android (port/include/port/video_export.h): the system's MediaCodec encoders (H.264,
// "video/avc", and AAC, "audio/mp4a-latm", the device's own, usually its hardware's) and MediaMuxer, through the
// NDK's C API (libmediandk), into an MP4. No codec is shipped with Paper Cut (docs/THIRD_PARTY.md).
//
// The frames go in as NV12 (COLOR_FormatYUV420SemiPlanar, which every Android encoder takes; made here by
// portVideoRgbaToNv12), the sound as 48 kHz 16-bit stereo PCM. The muxer starts once both encoders have said
// their output format; what they make before that is kept and written then. All on the export's own thread.
#ifdef __ANDROID__

#include "port/video_export.h"

#include <fcntl.h>
#include <media/NdkMediaCodec.h>
#include <media/NdkMediaFormat.h>
#include <media/NdkMediaMuxer.h>
#include <unistd.h>

#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

namespace {

constexpr int kColorFormatNv12 = 21; // MediaCodecInfo.CodecCapabilities.COLOR_FormatYUV420SemiPlanar
constexpr int64_t kWaitUs = 10000;

struct Pending { // output made before the muxer started
  bool video;
  std::vector<uint8_t> data;
  AMediaCodecBufferInfo info;
};

struct AndroidEncoder {
  std::string path;
  int fd = -1;
  AMediaMuxer* muxer = nullptr;
  AMediaCodec* video = nullptr;
  AMediaCodec* audio = nullptr;
  ssize_t videoTrack = -1, audioTrack = -1;
  bool muxing = false;
  bool videoDone = false, audioDone = false;
  int width = 0, height = 0, fps = 60;
  unsigned long long audioFrames = 0;
  unsigned videoFrames = 0;
  std::vector<unsigned char> nv12;
  std::vector<Pending> pending;
};

void startMuxer(AndroidEncoder* e) {
  if (e->muxing || e->videoTrack < 0 || (e->audio != nullptr && e->audioTrack < 0)) {
    return;
  }
  if (AMediaMuxer_start(e->muxer) != AMEDIA_OK) {
    std::printf("[video] MediaMuxer: it won't start\n");
    return;
  }
  e->muxing = true;
  for (Pending& p : e->pending) {
    AMediaMuxer_writeSampleData(e->muxer, static_cast<size_t>(p.video ? e->videoTrack : e->audioTrack),
                                p.data.data(), &p.info);
  }
  e->pending.clear();
}

// what the codec has made, to the muxer (eos: until its end of stream)
bool drain(AndroidEncoder* e, AMediaCodec* codec, bool isVideo, bool eos) {
  int waits = 0;
  for (;;) {
    AMediaCodecBufferInfo info;
    const ssize_t at = AMediaCodec_dequeueOutputBuffer(codec, &info, eos ? kWaitUs : 0);
    if (at == AMEDIACODEC_INFO_TRY_AGAIN_LATER) {
      if (!eos) {
        return true;
      }
      if (++waits > 500) { // (5 s with no end of stream: the encoder is stuck)
        std::printf("[video] MediaCodec: no end of stream\n");
        return false;
      }
      continue;
    }
    if (at == AMEDIACODEC_INFO_OUTPUT_FORMAT_CHANGED) {
      AMediaFormat* format = AMediaCodec_getOutputFormat(codec);
      const ssize_t track = AMediaMuxer_addTrack(e->muxer, format);
      AMediaFormat_delete(format);
      if (track < 0) {
        std::printf("[video] MediaMuxer: no %s track\n", isVideo ? "video" : "sound");
        return false;
      }
      (isVideo ? e->videoTrack : e->audioTrack) = track;
      startMuxer(e);
      continue;
    }
    if (at < 0) {
      continue; // (AMEDIACODEC_INFO_OUTPUT_BUFFERS_CHANGED: nothing to do with the NDK's buffers)
    }
    size_t size = 0;
    uint8_t* data = AMediaCodec_getOutputBuffer(codec, static_cast<size_t>(at), &size);
    const bool config = (info.flags & AMEDIACODEC_BUFFER_FLAG_CODEC_CONFIG) != 0; // (in the track's format already)
    if (data != nullptr && info.size > 0 && !config) {
      if (e->muxing) {
        AMediaMuxer_writeSampleData(e->muxer, static_cast<size_t>(isVideo ? e->videoTrack : e->audioTrack),
                                    data + info.offset, &info);
      } else {
        Pending p;
        p.video = isVideo;
        p.data.assign(data + info.offset, data + info.offset + info.size);
        p.info = info;
        p.info.offset = 0;
        e->pending.push_back(std::move(p));
      }
    }
    AMediaCodec_releaseOutputBuffer(codec, static_cast<size_t>(at), false);
    if ((info.flags & AMEDIACODEC_BUFFER_FLAG_END_OF_STREAM) != 0) {
      (isVideo ? e->videoDone : e->audioDone) = true;
      return true;
    }
  }
}

// bytes into the codec's input at time us (flags: the end of stream), its output drained meanwhile
bool feed(AndroidEncoder* e, AMediaCodec* codec, bool isVideo, const uint8_t* data, size_t bytes, int64_t us,
          uint32_t flags) {
  size_t done = 0;
  do {
    const ssize_t at = AMediaCodec_dequeueInputBuffer(codec, kWaitUs);
    if (at < 0) {
      if (!drain(e, codec, isVideo, false)) {
        return false;
      }
      continue;
    }
    size_t room = 0;
    uint8_t* to = AMediaCodec_getInputBuffer(codec, static_cast<size_t>(at), &room);
    const size_t n = bytes - done < room ? bytes - done : room;
    if (to == nullptr || (n == 0 && bytes > 0)) {
      return false;
    }
    if (n > 0) {
      std::memcpy(to, data + done, n);
    }
    // (a sound chunk bigger than the buffer: its later pieces timed from where they start)
    const int64_t at_us = isVideo ? us : us + static_cast<int64_t>(done / 4) * 1000000 / PORT_VIDEO_AUDIO_RATE;
    done += n;
    if (AMediaCodec_queueInputBuffer(codec, static_cast<size_t>(at), 0, n, static_cast<uint64_t>(at_us),
                                     done >= bytes ? flags : 0) != AMEDIA_OK) {
      return false;
    }
  } while (done < bytes);
  return drain(e, codec, isVideo, false);
}

AMediaCodec* makeCodec(const char* mime, AMediaFormat* format) {
  AMediaCodec* codec = AMediaCodec_createEncoderByType(mime);
  if (codec == nullptr) {
    return nullptr;
  }
  if (AMediaCodec_configure(codec, format, nullptr, nullptr, AMEDIACODEC_CONFIGURE_FLAG_ENCODE) != AMEDIA_OK ||
      AMediaCodec_start(codec) != AMEDIA_OK) {
    AMediaCodec_delete(codec);
    return nullptr;
  }
  return codec;
}

void destroy(AndroidEncoder* e) {
  if (e->video != nullptr) {
    AMediaCodec_stop(e->video);
    AMediaCodec_delete(e->video);
  }
  if (e->audio != nullptr) {
    AMediaCodec_stop(e->audio);
    AMediaCodec_delete(e->audio);
  }
  if (e->muxer != nullptr) {
    if (e->muxing) {
      AMediaMuxer_stop(e->muxer);
    }
    AMediaMuxer_delete(e->muxer);
  }
  if (e->fd >= 0) {
    ::close(e->fd);
  }
  delete e;
}

int androidVideo(void* self, const unsigned char* rgba, unsigned index) {
  AndroidEncoder* e = static_cast<AndroidEncoder*>(self);
  portVideoRgbaToNv12(rgba, e->width, e->height, e->nv12.data());
  const int64_t us = static_cast<int64_t>(index) * 1000000 / e->fps;
  e->videoFrames = index + 1;
  return feed(e, e->video, true, e->nv12.data(), e->nv12.size(), us, 0) ? 1 : 0;
}

int androidAudio(void* self, const short* stereo, unsigned frames) {
  AndroidEncoder* e = static_cast<AndroidEncoder*>(self);
  if (e->audio == nullptr) {
    return 1; // (a video without sound: said when it opened)
  }
  const int64_t us = static_cast<int64_t>(e->audioFrames * 1000000ULL / PORT_VIDEO_AUDIO_RATE);
  e->audioFrames += frames;
  return feed(e, e->audio, false, reinterpret_cast<const uint8_t*>(stereo), static_cast<size_t>(frames) * 4, us, 0)
             ? 1
             : 0;
}

int androidClose(void* self, int keep, char* err, size_t errSize) {
  AndroidEncoder* e = static_cast<AndroidEncoder*>(self);
  int ok = 1;
  if (keep) {
    // each encoder's end of stream, then all it still had
    const int64_t videoEnd = static_cast<int64_t>(e->videoFrames) * 1000000 / e->fps;
    ok = feed(e, e->video, true, nullptr, 0, videoEnd, AMEDIACODEC_BUFFER_FLAG_END_OF_STREAM) &&
         drain(e, e->video, true, true);
    if (ok && e->audio != nullptr) {
      const int64_t us = static_cast<int64_t>(e->audioFrames * 1000000ULL / PORT_VIDEO_AUDIO_RATE);
      ok = feed(e, e->audio, false, nullptr, 0, us, AMEDIACODEC_BUFFER_FLAG_END_OF_STREAM) &&
           drain(e, e->audio, false, true);
    }
    if (!ok || !e->muxing) {
      std::snprintf(err, errSize, "MediaCodec: the file couldn't be finished");
      ok = 0;
    }
  }
  const std::string path = e->path;
  destroy(e); // (the muxer stopped: the file finished)
  if (!keep || !ok) {
    unlink(path.c_str());
  }
  return ok;
}

} // namespace

extern "C" int portVideoEncoderSystem(PortVideoEncoder* out, const char* path, int width, int height, int fps,
                                      char* err, size_t errSize) {
  AndroidEncoder* e = new AndroidEncoder();
  e->path = path;
  e->width = width;
  e->height = height;
  e->fps = fps;
  e->nv12.resize(static_cast<size_t>(width) * height * 3 / 2);
  e->fd = open(path, O_CREAT | O_TRUNC | O_RDWR, 0644);
  if (e->fd < 0) {
    std::snprintf(err, errSize, "%s can't be made", path);
    destroy(e);
    return 0;
  }
  e->muxer = AMediaMuxer_new(e->fd, AMEDIAMUXER_OUTPUT_FORMAT_MPEG_4);
  AMediaFormat* video = AMediaFormat_new();
  AMediaFormat_setString(video, AMEDIAFORMAT_KEY_MIME, "video/avc");
  AMediaFormat_setInt32(video, AMEDIAFORMAT_KEY_WIDTH, width);
  AMediaFormat_setInt32(video, AMEDIAFORMAT_KEY_HEIGHT, height);
  AMediaFormat_setInt32(video, AMEDIAFORMAT_KEY_BIT_RATE, height >= 1080 ? 18000000 : 8000000);
  AMediaFormat_setInt32(video, AMEDIAFORMAT_KEY_FRAME_RATE, fps);
  AMediaFormat_setInt32(video, AMEDIAFORMAT_KEY_I_FRAME_INTERVAL, 1);
  AMediaFormat_setInt32(video, AMEDIAFORMAT_KEY_COLOR_FORMAT, kColorFormatNv12);
  e->video = e->muxer != nullptr ? makeCodec("video/avc", video) : nullptr;
  AMediaFormat_delete(video);
  if (e->video == nullptr) {
    std::snprintf(err, errSize, "MediaCodec: no H.264 encoder for %dx%d", width, height);
    destroy(e);
    unlink(path);
    return 0;
  }
  AMediaFormat* sound = AMediaFormat_new();
  AMediaFormat_setString(sound, AMEDIAFORMAT_KEY_MIME, "audio/mp4a-latm");
  AMediaFormat_setInt32(sound, AMEDIAFORMAT_KEY_SAMPLE_RATE, PORT_VIDEO_AUDIO_RATE);
  AMediaFormat_setInt32(sound, AMEDIAFORMAT_KEY_CHANNEL_COUNT, 2);
  AMediaFormat_setInt32(sound, AMEDIAFORMAT_KEY_BIT_RATE, 192000);
  AMediaFormat_setInt32(sound, AMEDIAFORMAT_KEY_AAC_PROFILE, 2); // AAC LC
  AMediaFormat_setInt32(sound, AMEDIAFORMAT_KEY_MAX_INPUT_SIZE, 4800 * 4);
  e->audio = makeCodec("audio/mp4a-latm", sound);
  AMediaFormat_delete(sound);
  if (e->audio == nullptr) {
    std::printf("[video] MediaCodec: no AAC encoder: the video has no sound\n");
  }
  out->self = e;
  out->video = androidVideo;
  out->audio = androidAudio;
  out->close = androidClose;
  out->name = "MediaCodec (H.264, AAC)";
  return 1;
}

#endif
