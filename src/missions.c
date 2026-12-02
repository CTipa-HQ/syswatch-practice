
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include "../include/missions.h"


static int wait_child(pid_t child){
    int child_status;

    pid_t wait_pid = waitpid(child, &child_status, 0);

    if (wait_pid == -1){
        perror("waitpid");
        return -1;
    }

    if (WIFEXITED(child_status)) {
        return WEXITSTATUS(child_status);
    }

    return 1;

}

int create_child_process(void){
    pid_t child_pid;
    int exit_code;

    fflush(stdout);

    child_pid = fork();

    if (child_pid == -1) {
        perror("fork");
        return -1;
    }

    else if (child_pid == 0) {
        printf("I'm the child, my PID is: %ld\n", (long)getpid());
        fflush(stdout); // Flush stdout buffer before _exit() discards it
        _exit(0);
    }

    exit_code = wait_child(child_pid);
    return exit_code;
}
