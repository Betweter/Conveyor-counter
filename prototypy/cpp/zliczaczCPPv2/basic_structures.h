#pragma once
#include <vector>
#include <cstdint>

using namespace std;

struct Pixel {
    uint8_t b, g, r, a = 255;
};

struct Image {
    vector<Pixel> data;
    int width;
    int height;

    Image() : width(0), height(0) {}
    Image(int w, int h) : width(w), height(h), data(w * h) {}

    Pixel& at(int x, int y) {
        if (x < 0 || x >= width || y < 0 || y >= height) {
            static Pixel black = {0, 0, 0, 255};
            return black;
        }
        return data[y * width + x];
    }

    const Pixel& at(int x, int y) const {
        if (x < 0 || x >= width || y < 0 || y >= height) {
            static Pixel black = {0, 0, 0, 255};
            return black;
        }
        return data[y * width + x];
    }

    void fill(Pixel p) {
        std::fill(data.begin(), data.end(), p);
    }
};

struct GrayscaleImage {
    vector<uint8_t> data;
    int width;
    int height;

    GrayscaleImage() : width(0), height(0) {}
    GrayscaleImage(int w, int h) : width(w), height(h), data(w * h, 0) {}

    uint8_t& at(int x, int y) {
        if (x < 0 || x >= width || y < 0 || y >= height) {
            static uint8_t zero = 0;
            return zero;
        }
        return data[y * width + x];
    }

    const uint8_t& at(int x, int y) const {
        if (x < 0 || x >= width || y < 0 || y >= height) {
            static uint8_t zero = 0;
            return zero;
        }
        return data[y * width + x];
    }
};
