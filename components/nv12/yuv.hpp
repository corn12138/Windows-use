#pragma once
#include <cstdint>
#include <emmintrin.h>

// BT.709 video range. U and V are shared by each 2x2 group. Keep the
// 32-bit intermediates so bright reds and blues don't wrap on saturation.
inline __m128i rgbChannel(__m128i lo, __m128i hi, __m128i offset) {
    lo = _mm_add_epi32(lo, _mm_unpacklo_epi32(offset, offset));
    hi = _mm_add_epi32(hi, _mm_unpackhi_epi32(offset, offset));
    return _mm_packus_epi16(_mm_packs_epi32(_mm_srai_epi32(lo, 8), _mm_srai_epi32(hi, 8)),
                            _mm_setzero_si128());
}
inline void convertNV12(uint32_t *dst, const uint8_t *src, unsigned pitch, unsigned w, unsigned h) {
    const auto zero = _mm_setzero_si128();
    const auto factors = _mm_set1_epi32((128 << 16) | 298);
    for (unsigned y = 0; y < h; y += 2) {
        const auto *uv = src + pitch * (h + y / 2);
        unsigned x = 0;
        for (; x + 8 <= w; x += 8) {
            auto chroma = _mm_loadl_epi64((const __m128i *)(uv + x));
            chroma = _mm_sub_epi16(_mm_unpacklo_epi8(chroma, zero), _mm_set1_epi16(128));
            auto red = _mm_madd_epi16(chroma, _mm_set1_epi32(459 << 16));
            auto green = _mm_madd_epi16(chroma, _mm_set_epi16(-136,-55,-136,-55,-136,-55,-136,-55));
            auto blue = _mm_madd_epi16(chroma, _mm_set1_epi32(541));
            for (unsigned line = y; line < y + 2; ++line) {
                auto v = _mm_loadl_epi64((const __m128i *)(src + line * pitch + x));
                v = _mm_sub_epi16(_mm_unpacklo_epi8(v, zero), _mm_set1_epi16(16));
                auto lo = _mm_madd_epi16(_mm_unpacklo_epi16(v, _mm_set1_epi16(1)), factors);
                auto hi = _mm_madd_epi16(_mm_unpackhi_epi16(v, _mm_set1_epi16(1)), factors);
                auto bg = _mm_unpacklo_epi8(rgbChannel(lo, hi, blue), rgbChannel(lo, hi, green));
                auto rz = _mm_unpacklo_epi8(rgbChannel(lo, hi, red), zero);
                auto *p = (__m128i *)(dst + line * w + x);
                _mm_storeu_si128(p, _mm_unpacklo_epi16(bg, rz));
                _mm_storeu_si128(p + 1, _mm_unpackhi_epi16(bg, rz));
            }
        }
        for (; x < w; ++x) {
            int u = uv[x & ~1u] - 128, v = uv[x | 1u] - 128;
            auto sat = [](int a) -> unsigned { return a < 0 ? 0 : a > 65535 ? 255 : (a >> 8); };
            for (unsigned line = y; line < y + 2; ++line) {
                int l = 298 * (src[line * pitch + x] - 16) + 128;
                dst[line*w + x] = (sat(l+459*v)<<16) | (sat(l-55*u-136*v)<<8) | sat(l+541*u);
            }
        }
    }
}
