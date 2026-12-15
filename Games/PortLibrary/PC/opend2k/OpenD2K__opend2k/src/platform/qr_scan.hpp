#pragma once
// Reading QR codes from camera frames ("Send to another device", platform/wifi_send.hpp): a thin wrapper over quirc
// (Daniel Beer, ISC, third_party/quirc). Pure: no SDL (tested by game_test: testWifiSend).

#include <cstdint>
#include <string>
#include <vector>

struct quirc;

namespace d2k::platform {

class QrScanner {
public:
    QrScanner();
    ~QrScanner();
    QrScanner(const QrScanner&) = delete;
    QrScanner& operator=(const QrScanner&) = delete;
    // The payloads of the QR codes in an 8-bit grayscale image (`stride` bytes per row). A mirrored code (a front camera)
    // is read too. Empty when none decodes.
    std::vector<std::string> scan(const std::uint8_t* gray, int w, int h, int stride);

private:
    struct quirc* q_ = nullptr;
    int w_ = 0, h_ = 0;
};

// Grayscale of a 32-bit pixel row (any byte order with the colour bytes at `r`, `g`, `b`): (r*77 + g*150 + b*29) >> 8.
void rgbaToGray(const std::uint8_t* src, int pixels, int r, int g, int b, std::uint8_t* dst);

}  // namespace d2k::platform
