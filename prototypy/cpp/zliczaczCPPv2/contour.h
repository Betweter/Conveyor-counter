#pragma once
#include "basic_structures.h"
#include <vector>
#include <utility>

struct Point2i {
    int x, y;
    Point2i() : x(0), y(0) {}
    Point2i(int _x, int _y) : x(_x), y(_y) {}
};

struct Contour {
    vector<Point2i> points;

    // Zwraca liczbę pikseli bloba (poprawna miara powierzchni dla connected components)
    double area() const {
        return (double)points.size();
    }
};

struct BoundingRect {
    int x, y, width, height;

    BoundingRect() : x(0), y(0), width(0), height(0) {}
    explicit BoundingRect(const Contour& contour);
};

struct TrackedObject {
    pair<int, int> centroid;
    bool counted;
    int missing_frames;
};

vector<Contour> findContours(GrayscaleImage& binary_image);
