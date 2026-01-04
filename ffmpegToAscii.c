#include "ffmpegToAscii.h"

int getVideoResolution(const char *filename, int *width, int *height)
{
    char cmd[512];
    snprintf(cmd, sizeof(cmd),
             "ffprobe -v error -select_streams v:0 "
             "-show_entries stream=width,height "
             "-of csv=p=0 \"%s\"",
             filename);

    FILE *fp = popen(cmd, "r");
    if (!fp)
        return -1;

    if (fscanf(fp, "%d,%d", width, height) != 2)
    {
        pclose(fp);
        return -1;
    }

    pclose(fp);
    return 0;
}

void outputToTerminal(unsigned char frameResized[RESIZE_HEIGHT][RESIZE_WIDTH])
{
    const char *chars = " .:-=+*#%@";
    int levels = strlen(chars) - 1;

    for (int y = 0; y < RESIZE_HEIGHT; y++)
    {
        for (int x = 0; x < RESIZE_WIDTH; x++)
        {
            int idx = frameResized[y][x] * levels / 255;
            putchar(chars[idx]);
            putchar(chars[idx]);
        }
        putchar('\n');
    }
    putchar('\n');
    usleep(33000);
}

void imageScaleDown(
    const struct Frame *src,
    unsigned char dst[RESIZE_HEIGHT][RESIZE_WIDTH])
{
    for (int y = 0; y < RESIZE_HEIGHT; ++y)
    {
        for (int x = 0; x < RESIZE_WIDTH; ++x)
        {
            int srcY = y * src->height / RESIZE_HEIGHT;
            int srcX = x * src->width / RESIZE_WIDTH;

            int i = (srcY * src->width + srcX) * 3;

            dst[y][x] =
                (src->data[i + 0] +
                 src->data[i + 1] +
                 src->data[i + 2]) /
                3;
        }
    }
}

int readFrame(FILE *pipe, struct Frame *frame)
{
    size_t size = frame->width * frame->height * 3;
    return fread(frame->data, 1, size, pipe) == size;
}

int openVideo(const char *path, FILE **pipe, struct Frame *frame)
{
    char cmd[512];

    if (getVideoResolution(path, &frame->width, &frame->height) != 0)
    {
        fprintf(stderr, "Failed to get video resolution\n");
        EXIT_FAILURE;
    }

    printf("Video resolution: %dx%d\n", frame->width, frame->height);

    frame->data = malloc(frame->width * frame->height * 3);
    if (!frame->data)
        EXIT_FAILURE;

    snprintf(cmd, sizeof(cmd),
             "ffmpeg -i \"%s\" "
             "-f image2pipe -vcodec rawvideo -pix_fmt rgb24 -",
             path);

    *pipe = popen(cmd, "r");
    if (!*pipe)
    {
        fprintf(stderr, "Failed to open pipe\n");
        free(frame->data);
        EXIT_FAILURE;
    }

    return 0;
}

void ffmpegToAsciiWrapper()
{
    FILE *pipe = NULL;
    struct Frame videoFrame = {0};

    unsigned char frameResized[RESIZE_HEIGHT][RESIZE_WIDTH];
    char inputPath[512];

    printf("ENTER FILE PATH:\n");
    scanf("%511s", inputPath);

    if (openVideo(inputPath, &pipe, &videoFrame) != 0)
        EXIT_FAILURE;

    while (readFrame(pipe, &videoFrame))
    {
        imageScaleDown(&videoFrame, frameResized);
        outputToTerminal(frameResized);
    }

    pclose(pipe);
    free(videoFrame.data);
}
