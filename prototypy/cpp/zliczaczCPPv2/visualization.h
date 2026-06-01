#pragma once
#include "basic_structures.h"
#include <string>

void drawLine(Image& img, int x1, int y1, int x2, int y2, Pixel color);
void drawRectangle(Image& img, int x, int y, int w, int h, Pixel color);
void drawCircle(Image& img, int cx, int cy, int radius, Pixel color);
void writePPM_Gray(const string& filename, const GrayscaleImage& img);
void writePPM(const string& filename, const Image& img);
