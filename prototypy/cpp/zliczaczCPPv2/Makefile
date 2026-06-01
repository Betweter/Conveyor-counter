CXX      := g++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra \
            $(shell pkg-config --cflags libavformat libavcodec libswscale libavutil)
LDFLAGS  := $(shell pkg-config --libs   libavformat libavcodec libswscale libavutil)

TARGET   := tracking

SRCS := main.cpp \
        basic_structutes.cpp \
        img_processing.cpp \
        contour.cpp \
        video_capture.cpp \
        visualization.cpp

OBJS := $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

# Zależności nagłówkowe
main.o:           main.cpp basic_structures.h img_processing.h contour.h video_capture.h visualization.h
basic_structutes.o: basic_structutes.cpp basic_structures.h
img_processing.o: img_processing.cpp img_processing.h basic_structures.h
contour.o:        contour.cpp contour.h basic_structures.h
video_capture.o:  video_capture.cpp video_capture.h basic_structures.h
visualization.o:  visualization.cpp visualization.h basic_structures.h

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
