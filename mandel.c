//
// mandel.c
//
// Based on example code found here:
// https://users.cs.fiu.edu/~cpoellab/teaching/cop4610_fall22/project3.html
//
// Converted to use jpg instead of BMP and other minor changes
//

#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include "jpegrw.h"
#include <pthread.h>

/* local routines */
static int iteration_to_color(int iters, int max);
static int iterations_at_point(double x, double y, int max);
static void compute_image(imgRawImage *img,
                          double xmin,
                          double xmax,
                          double ymin,
                          double ymax,
                          int max,
                          int num_threads);
static void show_help();

typedef struct
{
    imgRawImage *img;

    double xmin;
    double xmax;

    double ymin;
    double ymax;

    int max;

    int start_row;
    int end_row;

} thread_data;

int main(int argc, char *argv[])
{
    char c;

    /* Default configuration values */
    const char *outfile = "mandel.jpg";
    double xcenter = 0;
    double ycenter = 0;
    double xscale = 4;
    double yscale = 0;
    int image_width = 1000;
    int image_height = 1000;
    int max = 1000;
    int threads = 1;

    while ((c = getopt(argc, argv, "x:y:s:W:H:m:o:t:h")) != -1)
    {
        switch (c)
        {
            case 'x':
                xcenter = atof(optarg);
                break;

            case 'y':
                ycenter = atof(optarg);
                break;

            case 's':
                xscale = atof(optarg);
                break;

            case 'W':
                image_width = atoi(optarg);
                break;

            case 'H':
                image_height = atoi(optarg);
                break;

            case 'm':
                max = atoi(optarg);
                break;

            case 'o':
                outfile = optarg;
                break;

            case 'h':
                show_help();
                return 0;
            case 't':
                threads = atoi(optarg);
                if(threads < 1)
                    threads = 1;
                if(threads > 20)
                    threads = 20;
                break;
        }
    }

    /* Calculate y scale based on x scale and aspect ratio */
    yscale = xscale / image_width * image_height;

    printf(
        "mandel: x=%lf y=%lf xscale=%lf yscale=%lf max=%d outfile=%s\n", xcenter, ycenter, xscale, yscale, max, outfile);

    imgRawImage *img = initRawImage(image_width, image_height);

    setImageCOLOR(img, 0);

    compute_image(img, xcenter - xscale / 2, xcenter + xscale / 2, ycenter - yscale / 2, ycenter + yscale / 2, max, threads);

    storeJpegImageFile(img, outfile);

    freeRawImage(img);

    return 0;
}

/*
 * Return the number of iterations at point x,y
 * up to a maximum of max.
 */
int iterations_at_point(double x, double y, int max){
    double x0 = x;
    double y0 = y;
    int iter = 0;

    while ((x * x + y * y <= 4.0) && iter < max) {
        double xt = x * x - y * y + x0;
        double yt = 2 * x * y + y0;

        x = xt;
        y = yt;

        iter++;
    }

    return iter;
}

void *compute_region(void *arg)
{
    thread_data *data =
        (thread_data *)arg;

    int width =
        data->img->width;

    int height =
        data->img->height;

    for(int j = data->start_row;
        j < data->end_row;
        j++)
    {
        for(int i = 0;
            i < width;
            i++)
        {
            double x =
                data->xmin +
                i *
                (data->xmax -
                 data->xmin)
                / width;

            double y =
                data->ymin +
                j *
                (data->ymax -
                 data->ymin)
                / height;

            int iters =
                iterations_at_point(
                    x,
                    y,
                    data->max);

            setPixelCOLOR(
                data->img,
                i,
                j,
                iteration_to_color(
                    iters,
                    data->max));
        }
    }

    return NULL;
}

/*
 * Compute an entire Mandelbrot image.
 */
void compute_image(imgRawImage *img, double xmin, double xmax, double ymin, double ymax, int max, int num_threads){
    pthread_t tid[20];

    thread_data td[20];

    int rows_per_thread =
        img->height /
        num_threads;

    for(int i = 0; i < num_threads; i++){
        td[i].img = img;

        td[i].xmin = xmin;
        td[i].xmax = xmax;

        td[i].ymin = ymin;
        td[i].ymax = ymax;

        td[i].max = max;

        td[i].start_row =
            i * rows_per_thread;

        if(i == num_threads - 1)
        {
            td[i].end_row =
                img->height;
        }
        else
        {
            td[i].end_row =
                (i + 1) *
                rows_per_thread;
        }

        pthread_create(&tid[i], NULL, compute_region, &td[i]);
    }

    for(int i = 0;i < num_threads; i++){
        pthread_join(tid[i], NULL);
    }
}

/*
 * Convert an iteration count to a color.
 */
int iteration_to_color(int iters, int max){
    return (int)(0xFFFFFF * iters / (double)max);
}

/* Show help */
void show_help(void)
{
    printf("Use: mandel [options]\n");
    printf("Where options are:\n");
    printf("-m <max>     Maximum iterations per point (default=1000)\n");
    printf("-x <coord>   X coordinate of image center (default=0)\n");
    printf("-y <coord>   Y coordinate of image center (default=0)\n");
    printf("-s <scale>   Image scale (default=4)\n");
    printf("-W <pixels>  Image width in pixels (default=1000)\n");
    printf("-H <pixels>  Image height in pixels (default=1000)\n");
    printf("-o <file>    Output filename (default=mandel.jpg)\n");
    printf("-h           Show this help\n");

    printf("\nExamples:\n");
    printf("mandel -x -0.5 -y -0.5 -s 0.2\n");
    printf("mandel -x -.38 -y -.665 -s .05 -m 100\n");
    printf("mandel -x 0.286932 -y 0.014287 -s .0005 -m 1000\n");
}