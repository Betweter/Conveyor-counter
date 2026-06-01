#include "img_processing.h"
#include <cmath>
#include <algorithm>
#include <vector>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

GrayscaleImage cvtColor_BGR2GRAY(const Image& bgr) {
    GrayscaleImage gray(bgr.width, bgr.height);

    for (int y = 0; y < bgr.height; y++) {
        for (int x = 0; x < bgr.width; x++) {
            const Pixel& p = bgr.at(x, y);
            gray.at(x, y) = (uint8_t)(0.114 * p.b + 0.587 * p.g + 0.299 * p.r);
        }
    }

    return gray;
}

GrayscaleImage threshold(const GrayscaleImage& src, uint8_t thresh_value, uint8_t max_value) {
    GrayscaleImage dst(src.width, src.height);

    for (int y = 0; y < src.height; y++)
        for (int x = 0; x < src.width; x++)
            dst.at(x, y) = (src.at(x, y) > thresh_value) ? max_value : 0;

    return dst;
}

GrayscaleImage morphologyEx_CLOSE(const GrayscaleImage& src, int kernel_size) {
    
    GrayscaleImage dilated(src.width, src.height);
    int half = kernel_size / 2;

    for (int y = 0; y < src.height; y++) {
        for (int x = 0; x < src.width; x++) {
            uint8_t max_val = 0;
            for (int i = -half; i <= half; i++) {
                for (int j = -half; j <= half; j++) {
                    int py = min(max(y + i, 0), src.height - 1);
                    int px = min(max(x + j, 0), src.width - 1);
                    max_val = max(max_val, src.at(px, py));
                }
            }
            dilated.at(x, y) = max_val;
        }
    }


    GrayscaleImage eroded(src.width, src.height);
    for (int y = 0; y < src.height; y++) {
        for (int x = 0; x < src.width; x++) {
            uint8_t min_val = 255;
            for (int i = -half; i <= half; i++) {
                for (int j = -half; j <= half; j++) {
                    int py = min(max(y + i, 0), src.height - 1);
                    int px = min(max(x + j, 0), src.width - 1);
                    min_val = min(min_val, dilated.at(px, py));
                }
            }
            eroded.at(x, y) = min_val;
        }
    }

    return eroded;
}
