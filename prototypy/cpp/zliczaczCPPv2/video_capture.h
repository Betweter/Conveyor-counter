#pragma once

#include <string>

extern "C" {
#include <libavformat/avformat.h>
#include <libswscale/swscale.h>
#include <libavcodec/avcodec.h>
#include <libavutil/imgutils.h>
}

#include "basic_structures.h"

class VideoCapture {
public:
    VideoCapture() = default;
    VideoCapture(const std::string& filename);
    ~VideoCapture();

    bool open(const std::string& filename);
    bool read(Image& image);
    void close();

    bool isOpened() const;

    int getWidth() const;
    int getHeight() const;

private:

    AVFormatContext* fmt_ctx = nullptr;
    AVCodecContext*  codec_ctx = nullptr;
    const AVCodec*   codec = nullptr;

    SwsContext* sws_ctx = nullptr;

    AVFrame* frame = nullptr;
    AVFrame* frame_rgb = nullptr;

    uint8_t* rgb_buffer = nullptr;

    int video_stream_idx = -1;

    int width = 0;
    int height = 0;

    int scaled_width = 0;
    int scaled_height = 0;

    bool is_open = false;
};
