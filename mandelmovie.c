/**********************************************
* Filename: mandelmovie.c
* Description: Generate Mandelbrot movie frames
* Author: James F. Connelly
**********************************************/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <math.h>

#define NUM_FRAMES 150

int main(int argc, char *argv[]){
    int max_children = 1;
    int threads = 1;

    int opt;

    while((opt = getopt(argc, argv, "p:t:")) != -1){
        switch(opt){
            case 'p':
                max_children = atoi(optarg);
                break;
            case 't':
                threads = atoi(optarg);
                break;
        }
    }

    int active_children = 0;
    int frame = 0;

    while(frame < NUM_FRAMES){
        if(active_children < max_children){
            pid_t pid = fork();

            if(pid == 0){
                char filename[64];
                char scale_str[64];
                char thread_str[16];

                sprintf(filename, "mandel%d.jpg", frame);

                double scale = 4.0 * pow(0.90, frame);

                sprintf(thread_str, "%d", threads);

                sprintf(scale_str, "%lf", scale);

                execl("./mandel", "./mandel", "-x", "-0.743643887037151", "-y", "0.131825904205330", "-s", scale_str, "-t", thread_str, "-o", filename, NULL);

                perror("execl");
                exit(1);
            }

            active_children++;
            frame++;
        } else {
            wait(NULL);
            active_children--;
        }
    }

    while(active_children > 0){
        wait(NULL);
        active_children--;
    }

    return 0;
}