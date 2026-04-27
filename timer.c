#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <time.h>

int handled = 0;
int alarms_delivered = 0;
time_t start_time;

// Handler for the alarm (triggers every 1 second)
void alarm_handler(int signum) {
    alarms_delivered++;
    handled = 1;
}

// Handler for CTRL-C (SIGINT)
void sigint_handler(int signum) {
    time_t end_time = time(NULL);
    int total_time = (int)(end_time - start_time);
    
    printf("\n--- Program Terminated ---\n");
    printf("Total alarms delivered: %d\n", alarms_delivered);
    printf("Total execution time: %d seconds\n", total_time);
    
    // Exit gracefully
    exit(0);
}

int main(int argc, char * argv[]) {
    // Record the exact time the program starts
    start_time = time(NULL);
    
    // Register both signal handlers
    signal(SIGALRM, alarm_handler);
    signal(SIGINT, sigint_handler);
    
    while(1) {
        alarm(1);        // Schedule alarm for 1 second
        handled = 0;     // Reset flag
        
        while(!handled); // Busy wait
        
        // Optional: Uncomment the lines below if you still need the text output
        // printf("Hello World!\n");
        // printf("Turing was right!\n");
    }
    
    return 0;
}