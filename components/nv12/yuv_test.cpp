#include "yuv.hpp"
#include <algorithm>
#include <cassert>
#include <random>
#include <vector>

int main() {
    std::mt19937 rand(123);
    for (unsigned w : {2u, 12u, 1600u, 1920u, 2560u}) {
        unsigned pitch = w + 18, h = w == 2560 ? 1600 : 96;
        std::vector<uint8_t> src(pitch*h*3/2);
        std::vector<uint32_t> pixels(w*h);
        for (auto &v : src) v = rand();
        convertNV12(pixels.data(), src.data(), pitch, w, h);
        for (unsigned y=0; y<h; ++y) {
            for (unsigned x=0; x<w; ++x) {
                const auto uv=src.data()+(h+y/2)*pitch+(x&~1u);
                int u=uv[0]-128, v=uv[1]-128, l=298*(src[y*pitch+x]-16)+128;
                auto clip=[](int c){return unsigned(std::clamp(c >> 8,0,255));};
                unsigned check=clip(l+541*u)|(clip(l-55*u-136*v)<<8)|(clip(l+459*v)<<16);
                assert(pixels[y*w+x]==check);
            }
        }
    }
}
