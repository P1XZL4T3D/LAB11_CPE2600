Lab 11 Multiprocessing Mandelbrot Movie

Author
James F. Connelly

Overview
The program mandelmovie uses fork() and execl() to create child processes that execute the mandel program. Each child process generates a single frame of a Mandelbrot zoom animation. The number of simultaneous child processes is controlled by the command-line option -p. The parent process waits for child processes to complete before creating additional processes until all 50 frames have been generated.

Build Instructions
Compile the programs using:

make


LAB 11 QUESTIONS
___________________________________
Increasing the number of child processes reduced the overall runtime required to generate the 50 images. The runtime decreased from 213.365 seconds using a single process to 36.702 seconds using 20 processes. The speedup was significant but not linear because process creation, scheduling overhead, and CPU resource limitations prevent perfect scaling. The largest improvement occurred when increasing the process count from 1 to 5, while additional processes provided progressively smaller performance gains.


Runtime Results

| Processes | Runtime (seconds) |
|-----------|---------|
|     1     | 213.365 |
|     2     | 124.221 |
|     5     |  58.633 |
|     10    |  45.062 |
|     20    |  36.702 |
|     35    |  34.305 |
|     50    |  27.853 |


LAB 12 QUESTIONS
___________________________________
Multithreading had a greater impact on runtime compared to multiprocessing. Both techniques significantly improved performance; however, multithreading allowed each Mandelbrot image to be divided into smaller regions that could be processed simultaneously with relatively little overhead because threads share memory within the same process. Multiprocessing also improved performance by generating multiple images simultaneously, but process creation and scheduling introduced additional overhead.

The Mandelbrot calculation is considered an embarrassingly parallel problem because each pixel can be calculated independently of every other pixel. As a result, multithreading was particularly effective at accelerating image generation.

The performance sweet spot observed during testing was 20 threads and 5 processes, which produced the lowest runtime of 21.273 seconds. Increasing the number of threads or processes beyond that point did not consistently improve performance and often caused runtime to increase slightly due to operating system scheduling overhead and increased competition for CPU resources.



Using ffplay on the .mpg would result in the image not loading. to avoid this I used:
> ffmpeg -framerate 20 -i mandel%d.jpg -c:v libx264 -pix_fmt yuv420p mandel.mp4
> explorer.exe mandel.mpg

Runtime Comparison Table

Record measured runtimes for the combinations below.

| Threads[v] | Processes[->] |    1    |    2    |    5    |    10    |    20    |    35    |    50    |
|----------------------------|---------|---------|---------|----------|----------|----------|----------|
|             1              | 138.795 |  86.445 |  50.261 |  27.684  |  23.973  |  23.314  |  24.375  |
|             2              |  98.422 |  53.857 |  33.841 |  21.962  |  21.650  |  21.535  |  22.236  |
|             5              |  53.520 |  46.128 |  28.503 |  24.938  |  21.273  |  23.529  |  22.468  |
|             10             |  41.895 |  28.958 |  28.019 |  24.107  |  23.331  |  22.321  |  25.296  |
|             20             |  30.333 |  27.635 |  27.541 |  23.403  |  23.937  |  25.316  |  23.077  |
|             35             |  26.565 |  30.352 |  26.431 |  21.474  |  25.739  |  24.747  |  26.406  |
|             50             |  28.492 |  27.331 |  22.902 |  23.796  |  25.903  |  21.896  |  25.226  |