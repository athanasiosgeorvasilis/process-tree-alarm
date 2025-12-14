#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>

// Signal handler for the alarm in process Z
void alarm_handler(int sig) {
    // Exit after the alarm goes off
    // Do nothing here, just wake up
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <seconds>\n", argv[0]);
        exit(1);
    }

    int sec = atoi(argv[1]);
    pid_t pid_a, pid_b, pid_x, pid_y, pid_z;
    pid_t pid_ejec = getpid();

    printf("I’m the process ejec: my pid is %d\n", getpid());

    // Create process A
    pid_a = fork();
    if (pid_a == 0) {
        pid_a = getpid();
        // Process A
        printf("I’m the process A: my pid is %d. My father is %d\n", getpid(), pid_ejec);

        // Create process B
        pid_b = fork();
        if (pid_b == 0) {
            // Process B
            pid_b = getpid();
            printf("I’m the process B: my pid is %d. My father is %d, grandfather %d\n", getpid(), getppid(), pid_ejec);

            // Create processes X, Y, Z
            pid_x = fork();
            if (pid_x == 0) {

                printf("I’m the process X: my pid is %d. My father is %d, grandfather %d, great-grandfather is %d\n", getpid(), getppid(), pid_a, pid_ejec);
                raise(SIGSTOP);  // Pause this process using SIGSTOP
                printf("I am X (PID: %d) and I die\n", getpid());
                exit(0);  // Process X terminates
            }

            pid_y = fork();
            if (pid_y == 0) {
                printf("I’m the process Y: my pid is %d. My father is %d, grandfather %d, great-grandfather is %d\n", getpid(), getppid(), pid_a, pid_ejec);
                raise(SIGSTOP);  // Pause this process using SIGSTOP
                printf("I am Y (PID: %d) and I die\n", getpid());
                exit(0);  // Process Y terminates
            }

            pid_z = fork();
            if (pid_z == 0) {
                // Process Z
                printf("I’m the process Z: my pid is %d. My father is %d, grandfather %d, great-grandfather is %d\n", getpid(), getppid(), pid_a, pid_ejec);

                // Set the alarm for Z
                signal(SIGALRM, alarm_handler);
                alarm(sec);  // Set the alarm for the given seconds

                pause();  // Wait until a signal (alarm) is received
                printf("I am Z (PID: %d) and I die\n", getpid());
                exit(0);  // Process Z terminates
            }

            // Process B waits for Z to finish
            waitpid(pid_z, NULL, 0);  // Wait for Z to finish
            
            // After Z is done, wake up X and Y
            kill(pid_y, SIGCONT);  // Send SIGCONT to X
            kill(pid_x, SIGCONT);  // Send SIGCONT to Y

            // Process B waits for X and Y to finish
            waitpid(pid_y, NULL, 0);
            waitpid(pid_x, NULL, 0);
            printf("I am B (PID: %d) and I die\n", getpid());
            exit(0);  // Process B terminates
        }

        // Process A waits for B to finish
        wait(NULL);
        printf("I am A (PID: %d) and I die\n", getpid());
        exit(0);  // Process A terminates
    }

    // Parent (ejec) waits for A to finish
    wait(NULL);
    printf("I am ejec (PID: %d) and I die\n", getpid());
    return 0;
}
