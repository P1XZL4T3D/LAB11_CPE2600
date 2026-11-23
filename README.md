The program mandelmovie uses fork() and execl() to create child processes that execute the mandel program. Each child process generates a single frame of a Mandelbrot zoom animation. The number of simultaneous child processes is controlled by the command-line option -p. The parent process waits for children to complete and continues creating new children until all 50 frames have been generated.v 


LAB QUESTIONS
___________________________________
Increasing the number of child processes reduced the overall runtime required to generate the 50 images. The runtime decreased from 213.365 seconds using a single process to 36.702 seconds using 20 processes. The speedup was significant but not linear because process creation, scheduling overhead, and CPU resource limitations prevent perfect scaling. The largest improvement occurred when increasing the process count from 1 to 5, while additional processes provided progressively smaller performance gains.