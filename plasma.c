/* plasma.c - Classic plasma effect with 256-color ANSI.
 * Build: gcc plasma.c -o plasma -lm */
#include <stdio.h>
#include <math.h>
#include <unistd.h>
#include <signal.h>

#define W 80
#define H 40

static volatile int running = 1;
static void stop(int s){ (void)s; running = 0; }

int main(void){
    signal(SIGINT, stop);
    printf("\033[2J\033[?25l");
    double t = 0;
    while (running){
        printf("\033[H");
        for (int y = 0; y < H; y++){
            for (int x = 0; x < W; x++){
                double v = sin(x*0.2 + t)
                         + sin(y*0.3 + t*1.3)
                         + sin((x+y)*0.15 + t*0.7)
                         + sin(sqrt((double)((x-W/2)*(x-W/2)+(y-H/2)*(y-H/2)))*0.3 - t);
                int c = (int)((v + 4) / 8 * 215) + 16;  /* 16..231 color cube */
                printf("\033[48;5;%dm ", c);
            }
            printf("\033[0m\n");
        }
        fflush(stdout);
        t += 0.15;
        usleep(50000);
    }
    printf("\033[0m\033[?25h\033[2J\033[H");
    return 0;
}
