#include "visualization.h"
#include <fstream>
#include <algorithm>

void drawLine(Image& img, int x1, int y1, int x2, int y2, Pixel color) {
    if (x1 == x2) {
        for (int y = min(y1, y2); y <= max(y1, y2); y++)
            img.at(x1, y) = color;
    } else if (y1 == y2) {
        for (int x = min(x1, x2); x <= max(x1, x2); x++)
            img.at(x, y1) = color;
    }
}

void drawRectangle(Image& img, int x, int y, int w, int h, Pixel color) {
    for (int i = 0; i < w; i++) {
        img.at(x + i, y) = color;
        img.at(x + i, y + h - 1) = color;
    }
    for (int i = 0; i < h; i++) {
        img.at(x, y + i) = color;
        img.at(x + w - 1, y + i) = color;
    }
}

void drawCircle(Image& img, int cx, int cy, int radius, Pixel color) {
    for (int dy = -radius; dy <= radius; dy++) {
        for (int dx = -radius; dx <= radius; dx++) {
            if (dx*dx + dy*dy <= radius*radius) {
                int px = cx + dx;
                int py = cy + dy;
                if (px >= 0 && px < img.width && py >= 0 && py < img.height)
                    img.at(px, py) = color;
            }
        }
    }
}

void writePPM_Gray(const string& filename, const GrayscaleImage& img) {
    ofstream file(filename, ios::binary);
    file << "P5\n" << img.width << " " << img.height << "\n255\n";
    for (const auto& val : img.data)
        file << val;
    file.close();
}

void writePPM(const string& filename, const Image& img) {
    ofstream file(filename, ios::binary);
    file << "P6\n" << img.width << " " << img.height << "\n255\n";
    for (const auto& p : img.data)
        file << p.r << p.g << p.b;
    file.close();
}
