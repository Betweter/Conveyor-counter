#include "contour.h"
#include <queue>
#include <algorithm>
#include <climits>


BoundingRect::BoundingRect(const Contour& contour)
    : x(0), y(0), width(0), height(0) {
    if (contour.points.empty()) return;

    int min_x = contour.points[0].x;
    int max_x = contour.points[0].x;
    int min_y = contour.points[0].y;
    int max_y = contour.points[0].y;

    for (const auto& p : contour.points) {
        min_x = min(min_x, p.x);
        max_x = max(max_x, p.x);
        min_y = min(min_y, p.y);
        max_y = max(max_y, p.y);
    }

    x = min_x;
    y = min_y;
    width  = max_x - min_x + 1;
    height = max_y - min_y + 1;
}

vector<Contour> findContours(GrayscaleImage& binary_image) {
    vector<Contour> contours;
    vector<vector<bool>> visited(binary_image.height,
                                 vector<bool>(binary_image.width, false));

    const int dx[] = {0, 0, 1, -1};
    const int dy[] = {1, -1, 0, 0};

    for (int y = 0; y < binary_image.height; y++) {
        for (int x = 0; x < binary_image.width; x++) {
            if (binary_image.at(x, y) > 0 && !visited[y][x]) {
                Contour contour;
                queue<Point2i> q;
                q.push(Point2i(x, y));
                visited[y][x] = true;

                while (!q.empty()) {
                    Point2i p = q.front();
                    q.pop();
                    contour.points.push_back(p);

                    for (int i = 0; i < 4; i++) {
                        int nx = p.x + dx[i];
                        int ny = p.y + dy[i];

                        if (nx >= 0 && nx < binary_image.width &&
                            ny >= 0 && ny < binary_image.height &&
                            binary_image.at(nx, ny) > 0 && !visited[ny][nx]) {
                                visited[ny][nx] = true;
                                q.push(Point2i(nx, ny));
                        }
                    }
                }

                if (!contour.points.empty()) {
                    contours.push_back(contour);
                }
            }
        }
    }

    return contours;
}
