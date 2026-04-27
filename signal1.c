#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

// Global variable to act as a flag
int handled = 0;

void handler(int signum) {
    printf("Hello World!\n");
    // Set the flag to 1 instead of exiting
    handled = 1; 
}

int main(int argc, char * argv[]) {
    // Register the signal handler
    signal(SIGALRM, handler);
    
    // Schedule a SIGALRM for 5 seconds from now
    alarm(5);
    
    // Busy wait until the signal is delivered and handled
    while(!handled); 
    
    // Control returns here after the handler finishes
    printf("Turing was right!\n");
    
    return 0;
}