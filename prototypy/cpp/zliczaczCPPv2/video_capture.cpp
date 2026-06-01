#include "video_capture.h"

#include <iostream>

using namespace std;

VideoCapture::VideoCapture(const string& filename) {
    open(filename);
}

VideoCapture::~VideoCapture() {
    close();
}

bool VideoCapture::open(const string& filename) {
    close();

    if (avformat_open_input(&fmt_ctx, filename.c_str(), nullptr, nullptr) < 0) {
        cerr << "Error: Cannot open file " << filename << endl;
        return false;
    }

    if (avformat_find_stream_info(fmt_ctx, nullptr) < 0) {
        cerr << "Error: Cannot find stream info" << endl;
        avformat_close_input(&fmt_ctx);
        return false;
    }

    video_stream_idx = -1;

    for (int i = 0; i < (int)fmt_ctx->nb_streams; i++) {
        if (fmt_ctx->streams[i]->codecpar->codec_type == AVMEDIA_TYPE_VIDEO) {
            video_stream_idx = i;
            break;
        }
    }

    if (video_stream_idx < 0) {
        cerr << "Error: No video stream found" << endl;
        avformat_close_input(&fmt_ctx);
        return false;
    }

    codec = avcodec_find_decoder(
        fmt_ctx->streams[video_stream_idx]->codecpar->codec_id
    );

    if (!codec) {
        cerr << "Error: Codec not found" << endl;
        avformat_close_input(&fmt_ctx);
        return false;
    }

    codec_ctx = avcodec_alloc_context3(codec);

    if (!codec_ctx) {
        cerr << "Error: Cannot allocate codec context" << endl;
        avformat_close_input(&fmt_ctx);
        return false;
    }

    if (avcodec_parameters_to_context(
            codec_ctx,
            fmt_ctx->streams[video_stream_idx]->codecpar
        ) < 0) {

        cerr << "Error: Cannot copy codec parameters" << endl;

        avcodec_free_context(&codec_ctx);
        avformat_close_input(&fmt_ctx);

        return false;
    }

    if (avcodec_open2(codec_ctx, codec, nullptr) < 0) {
        cerr << "Error: Cannot open codec" << endl;

        avcodec_free_context(&codec_ctx);
        avformat_close_input(&fmt_ctx);

        return false;
    }

    width  = codec_ctx->width;
    height = codec_ctx->height;

    // SCALE x0.5
    scaled_width  = width / 3;
    scaled_height = height / 3;

    frame = av_frame_alloc();
    frame_rgb = av_frame_alloc();

    if (!frame || !frame_rgb) {
        cerr << "Error: Cannot allocate frames" << endl;
        close();
        return false;
    }

    sws_ctx = sws_getContext(
        width,
        height,
        codec_ctx->pix_fmt,

        scaled_width,
        scaled_height,
        AV_PIX_FMT_BGR24,

        SWS_BILINEAR,
        nullptr,
        nullptr,
        nullptr
    );

    if (!sws_ctx) {
        cerr << "Error: Cannot create conversion context" << endl;
        close();
        return false;
    }

    int buffer_size = av_image_get_buffer_size(
        AV_PIX_FMT_BGR24,
        scaled_width,
        scaled_height,
        1
    );

    rgb_buffer = (uint8_t*)av_malloc(buffer_size);

    if (!rgb_buffer) {
        cerr << "Error: Cannot allocate RGB buffer" << endl;
        close();
        return false;
    }

    av_image_fill_arrays(
        frame_rgb->data,
        frame_rgb->linesize,
        rgb_buffer,
        AV_PIX_FMT_BGR24,
        scaled_width,
        scaled_height,
        1
    );

    is_open = true;

    return true;
}

bool VideoCapture::read(Image& image) {
    if (!is_open)
        return false;

    image = Image(scaled_width, scaled_height);

    AVPacket packet;

    while (av_read_frame(fmt_ctx, &packet) >= 0) {

        if (packet.stream_index == video_stream_idx) {

            int ret = avcodec_send_packet(codec_ctx, &packet);

            if (ret < 0) {
                av_packet_unref(&packet);
                continue;
            }

            ret = avcodec_receive_frame(codec_ctx, frame);

            if (ret == AVERROR(EAGAIN) || ret == AVERROR_EOF) {
                av_packet_unref(&packet);
                continue;
            }

            if (ret < 0) {
                av_packet_unref(&packet);
                continue;
            }

            sws_scale(
                sws_ctx,
                (const uint8_t* const*)frame->data,
                frame->linesize,
                0,
                height,
                frame_rgb->data,
                frame_rgb->linesize
            );

            for (int y = 0; y < scaled_height; y++) {

                uint8_t* row =
                    frame_rgb->data[0] + y * frame_rgb->linesize[0];

                for (int x = 0; x < scaled_width; x++) {

                    int idx = x * 3;

                    image.at(x, y).b = row[idx];
                    image.at(x, y).g = row[idx + 1];
                    image.at(x, y).r = row[idx + 2];
                    image.at(x, y).a = 255;
                }
            }

            av_packet_unref(&packet);

            return true;
        }

        av_packet_unref(&packet);
    }

    return false;
}

bool VideoCapture::isOpened() const {
    return is_open;
}

int VideoCapture::getWidth() const {
    return scaled_width;
}

int VideoCapture::getHeight() const {
    return scaled_height;
}

void VideoCapture::close() {

    if (rgb_buffer) {
        av_free(rgb_buffer);
        rgb_buffer = nullptr;
    }

    if (frame_rgb) {
        av_frame_free(&frame_rgb);
    }

    if (frame) {
        av_frame_free(&frame);
    }

    if (sws_ctx) {
        sws_freeContext(sws_ctx);
        sws_ctx = nullptr;
    }

    if (codec_ctx) {
        avcodec_free_context(&codec_ctx);
    }

    if (fmt_ctx) {
        avformat_close_input(&fmt_ctx);
    }

    is_open = false;
}
