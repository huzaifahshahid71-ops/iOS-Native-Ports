// QR code reading (platform/qr_scan.hpp) with quirc (third_party/quirc, ISC).

#include "platform/qr_scan.hpp"

#include <cstring>

#include "quirc.h"  // (its own extern "C")

namespace d2k::platform {

QrScanner::QrScanner() : q_(quirc_new()) {}

QrScanner::~QrScanner() {
    if (q_) quirc_destroy(q_);
}

std::vector<std::string> QrScanner::scan(const std::uint8_t* gray, int w, int h, int stride) {
    std::vector<std::string> out;
    if (!q_ || !gray || w <= 0 || h <= 0 || stride < w) return out;
    if (w != w_ || h != h_) {
        if (quirc_resize(q_, w, h) < 0) return out;
        w_ = w;
        h_ = h;
    }
    int qw = 0, qh = 0;
    std::uint8_t* img = quirc_begin(q_, &qw, &qh);
    for (int y = 0; y < h; ++y) std::memcpy(img + std::size_t(y) * std::size_t(qw), gray + std::size_t(y) * std::size_t(stride), std::size_t(w));
    quirc_end(q_);
    const int n = quirc_count(q_);
    for (int i = 0; i < n; ++i) {
        quirc_code code;
        quirc_data data;
        quirc_extract(q_, i, &code);
        quirc_decode_error_t e = quirc_decode(&code, &data);
        if (e == QUIRC_ERROR_DATA_ECC || e == QUIRC_ERROR_FORMAT_ECC) {  // maybe mirrored
            quirc_flip(&code);
            e = quirc_decode(&code, &data);
        }
        if (e == QUIRC_SUCCESS && data.payload_len > 0)
            out.emplace_back(reinterpret_cast<const char*>(data.payload), std::size_t(data.payload_len));
    }
    return out;
}

void rgbaToGray(const std::uint8_t* src, int pixels, int r, int g, int b, std::uint8_t* dst) {
    for (int i = 0; i < pixels; ++i, src += 4) dst[i] = std::uint8_t((src[r] * 77 + src[g] * 150 + src[b] * 29) >> 8);
}

}  // namespace d2k::platform
