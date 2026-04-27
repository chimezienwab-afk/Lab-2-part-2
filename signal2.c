#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

int handled = 0;

void handler(int signum) {
    printf("Hello World!\n");
    handled = 1;
}

int main(int argc, char * argv[]) {
    // Register the signal handler once
    signal(SIGALRM, handler);
    
    // Infinite loop to keep the program running
    while(1) {
        alarm(5);          // Schedule next alarm
        handled = 0;       // Reset our flag
        
        while(!handled);   // Busy wait
        
        printf("Turing was right!\n");
    }
    
    return 0;
}