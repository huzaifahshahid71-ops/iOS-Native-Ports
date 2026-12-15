// A replay's video through a system ffmpeg (port/include/port/video_export.h): Linux's encoder, as Linux has no
// system one of its own. Paper Cut ships no ffmpeg and links none: the player's own ffmpeg ($TTYD_FFMPEG, else
// "ffmpeg" on the PATH), run as a separate program, takes the frames on its standard input as raw RGBA and
// encodes them with whatever H.264 (or other MP4) encoder it was built with; the sound is kept in a WAV file
// beside it, and a second run puts the two together (the video copied, the sound to AAC). Where none is found,
// the export writes its PNG sequence and WAV instead. Other systems use it only when asked
// ($TTYD_VIDEO_ENCODER=ffmpeg, tests).
#include "port/video_export.h"

#include <SDL3/SDL.h>

#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

namespace {

struct FfmpegEncoder {
  std::string exe, path, tmpVideo, tmpAudio;
  int width = 0, height = 0, fps = 60;
  SDL_Process* process = nullptr;
  SDL_IOStream* input = nullptr; // the process's standard input
  SDL_IOStream* wav = nullptr;
  unsigned long long audioFrames = 0;
};

// ffmpeg's path: $TTYD_FFMPEG, or the first on the PATH; "" when there is none
std::string findFfmpeg() {
  if (const char* own = SDL_getenv("TTYD_FFMPEG"); own != nullptr && own[0] != '\0') {
    SDL_PathInfo info;
    return SDL_GetPathInfo(own, &info) && info.type == SDL_PATHTYPE_FILE ? std::string(own) : std::string();
  }
  const char* path = SDL_getenv("PATH");
  if (path == nullptr) {
    return {};
  }
#ifdef _WIN32
  const char sep = ';';
  const char* name = "ffmpeg.exe";
#else
  const char sep = ':';
  const char* name = "ffmpeg";
#endif
  const std::string all = path;
  size_t at = 0;
  while (at <= all.size()) {
    size_t end = all.find(sep, at);
    if (end == std::string::npos) {
      end = all.size();
    }
    std::string dir = all.substr(at, end - at);
    at = end + 1;
    if (dir.empty()) {
      continue;
    }
    if (dir.back() != '/' && dir.back() != '\\') {
      dir += '/';
    }
    const std::string candidate = dir + name;
    SDL_PathInfo info;
    if (SDL_GetPathInfo(candidate.c_str(), &info) && info.type == SDL_PATHTYPE_FILE) {
      return candidate;
    }
  }
  return {};
}

SDL_Process* run(const std::vector<std::string>& args, bool input) {
  std::vector<const char*> argv;
  for (const std::string& a : args) {
    argv.push_back(a.c_str());
  }
  argv.push_back(nullptr);
  const SDL_PropertiesID props = SDL_CreateProperties();
  SDL_SetPointerProperty(props, SDL_PROP_PROCESS_CREATE_ARGS_POINTER, argv.data());
  SDL_SetNumberProperty(props, SDL_PROP_PROCESS_CREATE_STDIN_NUMBER,
                        input ? SDL_PROCESS_STDIO_APP : SDL_PROCESS_STDIO_NULL);
  SDL_SetNumberProperty(props, SDL_PROP_PROCESS_CREATE_STDOUT_NUMBER, SDL_PROCESS_STDIO_INHERITED);
  SDL_SetNumberProperty(props, SDL_PROP_PROCESS_CREATE_STDERR_NUMBER, SDL_PROCESS_STDIO_INHERITED);
  SDL_Process* p = SDL_CreateProcessWithProperties(props);
  SDL_DestroyProperties(props);
  return p;
}

void wavHeader(FfmpegEncoder* e) {
  unsigned char h[44];
  const unsigned rate = PORT_VIDEO_AUDIO_RATE, avg = rate * 4;
  const unsigned data = static_cast<unsigned>(e->audioFrames * 4), riff = data + 36;
  const unsigned char fmt[8] = {16, 0, 0, 0, 1, 0, 2, 0}; // 16 bytes of format, PCM, two channels
  std::memcpy(h, "RIFF", 4);
  std::memcpy(h + 4, &riff, 4); // (little-endian hosts)
  std::memcpy(h + 8, "WAVEfmt ", 8);
  std::memcpy(h + 16, fmt, 8);
  std::memcpy(h + 24, &rate, 4);
  std::memcpy(h + 28, &avg, 4);
  h[32] = 4;
  h[33] = 0;
  h[34] = 16;
  h[35] = 0;
  std::memcpy(h + 36, "data", 4);
  std::memcpy(h + 40, &data, 4);
  SDL_SeekIO(e->wav, 0, SDL_IO_SEEK_SET);
  SDL_WriteIO(e->wav, h, sizeof(h));
  SDL_SeekIO(e->wav, 0, SDL_IO_SEEK_END);
}

int ffVideo(void* self, const unsigned char* rgba, unsigned index) {
  FfmpegEncoder* e = static_cast<FfmpegEncoder*>(self);
  (void)index; // (the frames come in order, one each: ffmpeg's -r times them)
  const size_t bytes = static_cast<size_t>(e->width) * e->height * 4;
  size_t done = 0;
  while (done < bytes) {
    const size_t n = SDL_WriteIO(e->input, rgba + done, bytes - done);
    if (n == 0) {
      std::printf("[video] ffmpeg stopped taking frames: %s\n", SDL_GetError());
      return 0;
    }
    done += n;
  }
  return 1;
}

int ffAudio(void* self, const short* stereo, unsigned frames) {
  FfmpegEncoder* e = static_cast<FfmpegEncoder*>(self);
  if (SDL_WriteIO(e->wav, stereo, static_cast<size_t>(frames) * 4) != static_cast<size_t>(frames) * 4) {
    return 0;
  }
  e->audioFrames += frames;
  return 1;
}

int ffClose(void* self, int keep, char* err, size_t errSize) {
  FfmpegEncoder* e = static_cast<FfmpegEncoder*>(self);
  int ok = 1;
  if (e->wav != nullptr) {
    wavHeader(e);
    SDL_CloseIO(e->wav);
    e->wav = nullptr;
  }
  int code = -1;
  if (e->input != nullptr) {
    SDL_CloseIO(e->input); // (its end: ffmpeg finishes the file)
    e->input = nullptr;
  }
  if (e->process != nullptr) {
    SDL_WaitProcess(e->process, true, &code);
    SDL_DestroyProcess(e->process);
    e->process = nullptr;
  }
  if (keep && code != 0) {
    std::snprintf(err, errSize, "ffmpeg ended with %d", code);
    ok = 0;
  }
  if (keep && ok) {
    // the picture copied as it is, the sound to AAC, into the one file
    SDL_Process* mux = run({e->exe, "-hide_banner", "-loglevel", "error", "-nostdin", "-y", "-i", e->tmpVideo, "-i",
                            e->tmpAudio, "-map", "0:v:0", "-map", "1:a:0", "-c:v", "copy", "-c:a", "aac", "-b:a",
                            "192k", "-movflags", "+faststart", e->path},
                           false);
    code = -1;
    if (mux != nullptr) {
      SDL_WaitProcess(mux, true, &code);
      SDL_DestroyProcess(mux);
    }
    if (code != 0) {
      std::snprintf(err, errSize, "ffmpeg couldn't put the picture and the sound together (%d)", code);
      ok = 0;
    }
  }
  SDL_RemovePath(e->tmpVideo.c_str());
  SDL_RemovePath(e->tmpAudio.c_str());
  if (!keep || !ok) {
    SDL_RemovePath(e->path.c_str());
  }
  delete e;
  return ok;
}

} // namespace

extern "C" int portVideoEncoderFfmpeg(PortVideoEncoder* out, const char* path, int width, int height, int fps,
                                      char* err, size_t errSize) {
  const std::string exe = findFfmpeg();
  if (exe.empty()) {
    std::snprintf(err, errSize, "no ffmpeg on the PATH ($TTYD_FFMPEG names one elsewhere)");
    return 0;
  }
  FfmpegEncoder* e = new FfmpegEncoder();
  e->exe = exe;
  e->path = path;
  e->tmpVideo = e->path + ".video.mp4";
  e->tmpAudio = e->path + ".audio.wav";
  e->width = width;
  e->height = height;
  e->fps = fps;
  e->wav = SDL_IOFromFile(e->tmpAudio.c_str(), "wb");
  if (e->wav == nullptr) {
    std::snprintf(err, errSize, "%s: %s", e->tmpAudio.c_str(), SDL_GetError());
    delete e;
    return 0;
  }
  const unsigned char room[44] = {0}; // the header's place, written at the end
  SDL_WriteIO(e->wav, room, sizeof(room));
  char size[32], rate[16];
  std::snprintf(size, sizeof(size), "%dx%d", width, height);
  std::snprintf(rate, sizeof(rate), "%d", fps);
  e->process = run({exe, "-hide_banner", "-loglevel", "error", "-y", "-f", "rawvideo", "-pix_fmt", "rgba", "-s",
                    size, "-r", rate, "-i", "-", "-an", "-pix_fmt", "yuv420p", "-b:v",
                    height >= 1080 ? "18M" : "8M", e->tmpVideo},
                   true);
  e->input = e->process != nullptr ? SDL_GetProcessInput(e->process) : nullptr;
  if (e->input == nullptr) {
    std::snprintf(err, errSize, "%s couldn't be started: %s", exe.c_str(), SDL_GetError());
    if (e->process != nullptr) {
      SDL_KillProcess(e->process, true);
      SDL_DestroyProcess(e->process);
    }
    SDL_CloseIO(e->wav);
    SDL_RemovePath(e->tmpAudio.c_str());
    delete e;
    return 0;
  }
  std::printf("[video] ffmpeg: %s\n", exe.c_str());
  out->self = e;
  out->video = ffVideo;
  out->audio = ffAudio;
  out->close = ffClose;
  out->name = "ffmpeg (the system's)";
  return 1;
}
