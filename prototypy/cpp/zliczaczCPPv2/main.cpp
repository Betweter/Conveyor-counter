#include <iostream>
#include <map>
#include <set>
#include <vector>
#include <cmath>
#include <string>
#include <limits>

#include "basic_structures.h"
#include "img_processing.h"
#include "contour.h"
#include "video_capture.h"
#include "visualization.h"

using namespace std;

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cerr << "Usage: " << argv[0] << " <video_file>" << endl;
        return 1;
    }

    string video_path = argv[1];

    cout << "Opening video: " << video_path << endl;
    VideoCapture video(video_path);

    if (!video.isOpened()) {
        cerr << "Error: Cannot open video" << endl;
        return 1;
    }

    cout << "Video size: " << video.getWidth() << "x" << video.getHeight() << endl;

    int count = 0;
    int line_x = video.getWidth()/2;
    int max_distance = 80;
    int max_missing_frames = 15;
    map<int, TrackedObject> tracked_objects;
    int next_object_id = 1;
    int frame_count = 0;

    Image frame;
    while (video.read(frame)) {
        frame_count++;
        cout << "\r[Frame " << frame_count << "] Processing..." << flush;


        GrayscaleImage grayscale = cvtColor_BGR2GRAY(frame);
        GrayscaleImage binary    = threshold(grayscale, 80, 255);
        GrayscaleImage closed    = morphologyEx_CLOSE(binary, 5);

        vector<Contour> contours = findContours(closed);


        Pixel green = {0, 255, 0, 255};
        drawLine(frame, line_x, 0, line_x, frame.height, green);

        set<int> used_ids;

        for (const auto& contour : contours) {
            double blob_area = contour.area();
            if (blob_area < 1000) continue;

            BoundingRect bbox(contour);
            int centroid_x = bbox.x + bbox.width  / 2;
            int centroid_y = bbox.y + bbox.height / 2;

            Pixel red  = {0, 0, 255, 255};
            Pixel blue = {255, 0, 0, 255};
            drawRectangle(frame, bbox.x, bbox.y, bbox.width, bbox.height, red);
            drawCircle(frame, centroid_x, centroid_y, 5, blue);


            int matched_id = -1;
            double min_distance = numeric_limits<double>::infinity();

            for (auto& [object_id, obj] : tracked_objects) {
                if (used_ids.count(object_id)) continue;

                double distance = sqrt(
                    pow(centroid_x - obj.centroid.first,  2) +
                    pow(centroid_y - obj.centroid.second, 2)
                );

                if (distance < min_distance && distance < max_distance) {
                    min_distance = distance;
                    matched_id   = object_id;
                }
            }

            if (matched_id != -1) {
                int previous_x = tracked_objects[matched_id].centroid.first;

                if (previous_x > line_x && centroid_x <= line_x &&
                    !tracked_objects[matched_id].counted) {
                    count++;
                    tracked_objects[matched_id].counted = true;
                }

                tracked_objects[matched_id].centroid       = {centroid_x, centroid_y};
                tracked_objects[matched_id].missing_frames = 0;
                used_ids.insert(matched_id);
            } else {
                tracked_objects[next_object_id] = {{centroid_x, centroid_y}, false, 0};
                used_ids.insert(next_object_id);
                next_object_id++;
            }
        }

        vector<int> to_delete;
        for (auto& [object_id, obj] : tracked_objects) {
            if (!used_ids.count(object_id)) {
                if (++obj.missing_frames > max_missing_frames)
                    to_delete.push_back(object_id);
            }
        }
        for (int id : to_delete)
            tracked_objects.erase(id);


        if (frame_count % 30 == 0) {
            cout << "\n  Active tracked objects: " << tracked_objects.size() << endl;
            writePPM("output_frame_" + to_string(frame_count) + ".ppm", frame);
            writePPM_Gray("grey_frame_" + to_string(frame_count) + ".ppm", closed);
        }
    }

    cout << "\n\n=== FINAL RESULTS ===" << endl;
    cout << "Total frames processed: " << frame_count << endl;
    cout << "Total count: "            << count       << endl;
    cout << "Active tracked objects: " << tracked_objects.size() << endl;

    return 0;
}
