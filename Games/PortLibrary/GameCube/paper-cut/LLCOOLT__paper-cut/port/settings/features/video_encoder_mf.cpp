// A replay's video on Windows (port/include/port/video_export.h): Media Foundation's sink writer, with the H.264
// and AAC encoders Windows itself has (a graphics card's own H.264 encoder when it offers one), into an MP4. No
// codec is shipped with Paper Cut (docs/THIRD_PARTY.md). Windows "N" editions without the Media Feature Pack have
// none: portVideoEncoderSystem says so and the export writes its PNG sequence instead.
//
// The frames go in as NV12 (BT.709, the video range: what an HD video's players expect), made here from the
// RGBA picture (portVideoRgbaToNv12), the sound as 48 kHz 16-bit stereo PCM. All of it on the export's own
// thread (COM and Media Foundation started there, ended in close).
#ifdef _WIN32

#include "port/video_export.h"

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <mfapi.h>
#include <mferror.h>
#include <mfidl.h>
#include <mfreadwrite.h>
#include <codecapi.h>

#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

namespace {

template <class T> void release(T*& p) {
  if (p != nullptr) {
    p->Release();
    p = nullptr;
  }
}

struct MfEncoder {
  IMFSinkWriter* writer = nullptr;
  DWORD videoStream = 0, audioStream = 0;
  bool hasAudio = false;
  bool comStarted = false, mfStarted = false;
  int width = 0, height = 0, fps = 60;
  unsigned long long audioFrames = 0;
  std::vector<unsigned char> nv12;
  std::wstring path;
};

std::wstring widen(const char* utf8) {
  const int n = MultiByteToWideChar(CP_UTF8, 0, utf8, -1, nullptr, 0);
  std::wstring out(n > 0 ? static_cast<size_t>(n) : 1, L'\0');
  if (n > 0) {
    MultiByteToWideChar(CP_UTF8, 0, utf8, -1, out.data(), n);
  }
  out.resize(wcslen(out.c_str()));
  return out;
}

void say(char* err, size_t errSize, const char* what, HRESULT hr) {
  if (err != nullptr && errSize > 0) {
    std::snprintf(err, errSize, "Media Foundation: %s (0x%08lx)", what, static_cast<unsigned long>(hr));
  }
}

void shutdown(MfEncoder* e) {
  release(e->writer);
  if (e->mfStarted) {
    MFShutdown();
    e->mfStarted = false;
  }
  if (e->comStarted) {
    CoUninitialize();
    e->comStarted = false;
  }
}

// the colours as an HD video's (the input's; the encoder writes them into the stream's VUI)
void colours(IMFMediaType* t) {
  t->SetUINT32(MF_MT_YUV_MATRIX, MFVideoTransferMatrix_BT709);
  t->SetUINT32(MF_MT_VIDEO_PRIMARIES, MFVideoPrimaries_BT709);
  t->SetUINT32(MF_MT_TRANSFER_FUNCTION, MFVideoTransFunc_709);
  t->SetUINT32(MF_MT_VIDEO_NOMINAL_RANGE, MFNominalRange_16_235);
}

HRESULT videoTypes(MfEncoder* e, char* err, size_t errSize) {
  IMFMediaType* out = nullptr;
  IMFMediaType* in = nullptr;
  HRESULT hr = MFCreateMediaType(&out);
  if (SUCCEEDED(hr)) {
    out->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Video);
    out->SetGUID(MF_MT_SUBTYPE, MFVideoFormat_H264);
    // about 0.15 bits a pixel at 60 fps: 8 Mbit/s at 720p, 18 at 1080p (a game's sharp edges and text)
    out->SetUINT32(MF_MT_AVG_BITRATE, e->height >= 1080 ? 18000000u : 8000000u);
    out->SetUINT32(MF_MT_INTERLACE_MODE, MFVideoInterlace_Progressive);
    out->SetUINT32(MF_MT_MPEG2_PROFILE, eAVEncH264VProfile_High);
    MFSetAttributeSize(out, MF_MT_FRAME_SIZE, static_cast<UINT32>(e->width), static_cast<UINT32>(e->height));
    MFSetAttributeRatio(out, MF_MT_FRAME_RATE, static_cast<UINT32>(e->fps), 1);
    MFSetAttributeRatio(out, MF_MT_PIXEL_ASPECT_RATIO, 1, 1);
    colours(out);
    hr = e->writer->AddStream(out, &e->videoStream);
    if (FAILED(hr)) {
      // (an encoder that won't take the High profile: its default)
      out->DeleteItem(MF_MT_MPEG2_PROFILE);
      hr = e->writer->AddStream(out, &e->videoStream);
    }
    if (FAILED(hr)) {
      say(err, errSize, "no H.264 encoder (an N edition of Windows needs the Media Feature Pack)", hr);
    }
  }
  if (SUCCEEDED(hr)) {
    hr = MFCreateMediaType(&in);
  }
  if (SUCCEEDED(hr)) {
    in->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Video);
    in->SetGUID(MF_MT_SUBTYPE, MFVideoFormat_NV12);
    in->SetUINT32(MF_MT_INTERLACE_MODE, MFVideoInterlace_Progressive);
    in->SetUINT32(MF_MT_DEFAULT_STRIDE, static_cast<UINT32>(e->width));
    in->SetUINT32(MF_MT_ALL_SAMPLES_INDEPENDENT, TRUE);
    MFSetAttributeSize(in, MF_MT_FRAME_SIZE, static_cast<UINT32>(e->width), static_cast<UINT32>(e->height));
    MFSetAttributeRatio(in, MF_MT_FRAME_RATE, static_cast<UINT32>(e->fps), 1);
    MFSetAttributeRatio(in, MF_MT_PIXEL_ASPECT_RATIO, 1, 1);
    colours(in);
    hr = e->writer->SetInputMediaType(e->videoStream, in, nullptr);
    if (FAILED(hr)) {
      say(err, errSize, "the H.264 encoder won't take the frames", hr);
    }
  }
  release(in);
  release(out);
  return hr;
}

HRESULT audioTypes(MfEncoder* e) {
  IMFMediaType* out = nullptr;
  IMFMediaType* in = nullptr;
  HRESULT hr = MFCreateMediaType(&out);
  if (SUCCEEDED(hr)) {
    out->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Audio);
    out->SetGUID(MF_MT_SUBTYPE, MFAudioFormat_AAC);
    out->SetUINT32(MF_MT_AUDIO_BITS_PER_SAMPLE, 16);
    out->SetUINT32(MF_MT_AUDIO_SAMPLES_PER_SECOND, PORT_VIDEO_AUDIO_RATE);
    out->SetUINT32(MF_MT_AUDIO_NUM_CHANNELS, 2);
    out->SetUINT32(MF_MT_AUDIO_AVG_BYTES_PER_SECOND, 24000); // 192 kbit/s (the encoder's highest)
    hr = e->writer->AddStream(out, &e->audioStream);
  }
  if (SUCCEEDED(hr)) {
    hr = MFCreateMediaType(&in);
  }
  if (SUCCEEDED(hr)) {
    in->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Audio);
    in->SetGUID(MF_MT_SUBTYPE, MFAudioFormat_PCM);
    in->SetUINT32(MF_MT_AUDIO_BITS_PER_SAMPLE, 16);
    in->SetUINT32(MF_MT_AUDIO_SAMPLES_PER_SECOND, PORT_VIDEO_AUDIO_RATE);
    in->SetUINT32(MF_MT_AUDIO_NUM_CHANNELS, 2);
    in->SetUINT32(MF_MT_AUDIO_BLOCK_ALIGNMENT, 4);
    in->SetUINT32(MF_MT_AUDIO_AVG_BYTES_PER_SECOND, PORT_VIDEO_AUDIO_RATE * 4);
    hr = e->writer->SetInputMediaType(e->audioStream, in, nullptr);
  }
  release(in);
  release(out);
  return hr;
}

// one sample of bytes at time (100 ns units) for duration
// the H.264 encoder the sink writer chose for the video: its name, and whether it is the graphics card's
void sayEncoder(MfEncoder* e) {
  IMFSinkWriterEx* ex = nullptr;
  if (FAILED(e->writer->QueryInterface(IID_PPV_ARGS(&ex)))) {
    std::printf("[video] Media Foundation: H.264 encoder not known\n");
    std::fflush(stdout);
    return;
  }
  bool said = false;
  for (DWORD i = 0; !said; i++) {
    GUID category{};
    IMFTransform* mft = nullptr;
    if (FAILED(ex->GetTransformForStream(e->videoStream, i, &category, &mft))) {
      break;
    }
    if (category == MFT_CATEGORY_VIDEO_ENCODER) {
      IMFAttributes* a = nullptr;
      wchar_t name[128] = L"?";
      bool hardware = false;
      if (SUCCEEDED(mft->GetAttributes(&a)) && a != nullptr) {
        a->GetString(MFT_FRIENDLY_NAME_Attribute, name, 128, nullptr);
        UINT32 n = 0;
        hardware = SUCCEEDED(a->GetStringLength(MFT_ENUM_HARDWARE_URL_Attribute, &n));
      }
      std::printf("[video] Media Foundation: H.264 encoder %ls (%s)\n", name, hardware ? "hardware" : "software");
      std::fflush(stdout);
      said = true;
      release(a);
    }
    release(mft);
  }
  if (!said) {
    std::printf("[video] Media Foundation: H.264 encoder not known\n");
    std::fflush(stdout);
  }
  release(ex);
}

HRESULT writeSample(MfEncoder* e, DWORD stream, const void* data, size_t bytes, LONGLONG time, LONGLONG duration) {
  IMFMediaBuffer* buffer = nullptr;
  IMFSample* sample = nullptr;
  BYTE* to = nullptr;
  HRESULT hr = MFCreateMemoryBuffer(static_cast<DWORD>(bytes), &buffer);
  if (SUCCEEDED(hr)) {
    hr = buffer->Lock(&to, nullptr, nullptr);
  }
  if (SUCCEEDED(hr)) {
    std::memcpy(to, data, bytes);
    buffer->Unlock();
    hr = buffer->SetCurrentLength(static_cast<DWORD>(bytes));
  }
  if (SUCCEEDED(hr)) {
    hr = MFCreateSample(&sample);
  }
  if (SUCCEEDED(hr)) {
    hr = sample->AddBuffer(buffer);
  }
  if (SUCCEEDED(hr)) {
    hr = sample->SetSampleTime(time);
  }
  if (SUCCEEDED(hr)) {
    hr = sample->SetSampleDuration(duration);
  }
  if (SUCCEEDED(hr)) {
    hr = e->writer->WriteSample(stream, sample);
  }
  release(sample);
  release(buffer);
  return hr;
}

int mfVideo(void* self, const unsigned char* rgba, unsigned index) {
  MfEncoder* e = static_cast<MfEncoder*>(self);
  portVideoRgbaToNv12(rgba, e->width, e->height, e->nv12.data());
  const LONGLONG t0 = static_cast<LONGLONG>(index) * 10000000LL / e->fps;
  const LONGLONG t1 = static_cast<LONGLONG>(index + 1) * 10000000LL / e->fps;
  const HRESULT hr = writeSample(e, e->videoStream, e->nv12.data(), e->nv12.size(), t0, t1 - t0);
  if (FAILED(hr)) {
    std::printf("[video] Media Foundation: frame %u not written (0x%08lx)\n", index, static_cast<unsigned long>(hr));
    return 0;
  }
  return 1;
}

int mfAudio(void* self, const short* stereo, unsigned frames) {
  MfEncoder* e = static_cast<MfEncoder*>(self);
  if (!e->hasAudio) {
    return 1; // (a video without sound: said when it opened)
  }
  const LONGLONG t0 = static_cast<LONGLONG>(e->audioFrames * 10000000ULL / PORT_VIDEO_AUDIO_RATE);
  e->audioFrames += frames;
  const LONGLONG t1 = static_cast<LONGLONG>(e->audioFrames * 10000000ULL / PORT_VIDEO_AUDIO_RATE);
  const HRESULT hr = writeSample(e, e->audioStream, stereo, static_cast<size_t>(frames) * 4, t0, t1 - t0);
  if (FAILED(hr)) {
    std::printf("[video] Media Foundation: sound not written (0x%08lx)\n", static_cast<unsigned long>(hr));
    return 0;
  }
  return 1;
}

int mfClose(void* self, int keep, char* err, size_t errSize) {
  MfEncoder* e = static_cast<MfEncoder*>(self);
  int ok = 1;
  if (keep && e->writer != nullptr) {
    const HRESULT hr = e->writer->Finalize();
    if (FAILED(hr)) {
      say(err, errSize, "the file couldn't be finished", hr);
      ok = 0;
    }
  }
  shutdown(e);
  if (!keep || !ok) {
    DeleteFileW(e->path.c_str()); // (a partial file: nothing left behind)
  }
  delete e;
  return ok;
}

} // namespace

extern "C" int portVideoEncoderSystem(PortVideoEncoder* out, const char* path, int width, int height, int fps,
                                      char* err, size_t errSize) {
  MfEncoder* e = new MfEncoder();
  e->width = width;
  e->height = height;
  e->fps = fps;
  e->path = widen(path);
  e->nv12.resize(static_cast<size_t>(width) * height * 3 / 2);
  HRESULT hr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
  e->comStarted = SUCCEEDED(hr); // (S_FALSE too: started already on this thread, ended as many times)
  hr = MFStartup(MF_VERSION, MFSTARTUP_LITE);
  if (FAILED(hr)) {
    say(err, errSize, "not available on this system", hr);
    shutdown(e);
    delete e;
    return 0;
  }
  e->mfStarted = true;
  IMFAttributes* attributes = nullptr;
  hr = MFCreateAttributes(&attributes, 3);
  if (SUCCEEDED(hr)) {
    attributes->SetUINT32(MF_READWRITE_ENABLE_HARDWARE_TRANSFORMS, TRUE); // the graphics card's encoder, if any
    attributes->SetGUID(MF_TRANSCODE_CONTAINERTYPE, MFTranscodeContainerType_MPEG4);
    attributes->SetUINT32(MF_SINK_WRITER_DISABLE_THROTTLING, FALSE); // (WriteSample waits for the encoder)
    hr = MFCreateSinkWriterFromURL(e->path.c_str(), nullptr, attributes, &e->writer);
    if (FAILED(hr)) {
      say(err, errSize, "the file can't be made", hr);
    }
  }
  release(attributes);
  if (SUCCEEDED(hr)) {
    hr = videoTypes(e, err, errSize);
  }
  if (SUCCEEDED(hr)) {
    const HRESULT ahr = audioTypes(e);
    e->hasAudio = SUCCEEDED(ahr);
    if (!e->hasAudio) {
      std::printf("[video] Media Foundation: no AAC encoder (0x%08lx): the video has no sound\n",
                  static_cast<unsigned long>(ahr));
    }
  }
  if (SUCCEEDED(hr)) {
    hr = e->writer->BeginWriting();
    if (FAILED(hr)) {
      say(err, errSize, "the encoder won't start", hr);
    }
  }
  if (SUCCEEDED(hr)) {
    sayEncoder(e);
  }
  if (FAILED(hr)) {
    shutdown(e);
    DeleteFileW(e->path.c_str());
    delete e;
    return 0;
  }
  out->self = e;
  out->video = mfVideo;
  out->audio = mfAudio;
  out->close = mfClose;
  out->name = "Media Foundation (H.264, AAC)";
  return 1;
}

#endif
