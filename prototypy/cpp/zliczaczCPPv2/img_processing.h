#pragma once
#include "basic_structures.h"

GrayscaleImage cvtColor_BGR2GRAY(const Image& bgr);
GrayscaleImage GaussianBlur(const GrayscaleImage& src, int kernel_size, double sigma);
GrayscaleImage threshold(const GrayscaleImage& src, uint8_t thresh_value, uint8_t max_value);
GrayscaleImage morphologyEx_CLOSE(const GrayscaleImage& src, int kernel_size);
