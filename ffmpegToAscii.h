#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <unistd.h>
#include <stdlib.h>

#define RESIZE_WIDTH 64
#define RESIZE_HEIGHT 64

struct Frame
{
    int width;
    int height;
    unsigned char *data;
};

int getVideoResolution(const char *filename, int *width, int *height);

void outputToTerminal(unsigned char frameResized[RESIZE_HEIGHT][RESIZE_WIDTH]);

void imageScaleDown(const struct Frame *src, unsigned char dst[RESIZE_HEIGHT][RESIZE_WIDTH]);

int readFrame(FILE *pipe, struct Frame *frame);

int openVideo(const char *path, FILE **pipe, struct Frame *frame);

void ffmpegToAsciiWrapper();
