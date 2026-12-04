
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include "../include/missions.h"
#include <stdlib.h>

typedef enum {
    MISSION_CRITICAL_FAILURE = 0,
    MISSION_FAILURE = 1,
    MISSION_SUCCESS = 2,
    MISSION_CRITICAL_SUCCESS = 3
} MissionOutcome;

enum {
    CRIT_FAIL_MAX = 20,
    FAIL_MAX      = 50,
    SUCCESS_MAX   = 85
};

static MissionOutcome mission_result(int random_number) {
    if (random_number < CRIT_FAIL_MAX) {
        return MISSION_CRITICAL_FAILURE;
    }
    if (random_number < FAIL_MAX) {
        return MISSION_FAILURE;
    }
    if (random_number < SUCCESS_MAX) {
        return MISSION_SUCCESS;
    }
    return MISSION_CRITICAL_SUCCESS;
}

static int outcome_to_points(int exit_code, int *coin){
    switch (exit_code) {
        case MISSION_CRITICAL_FAILURE: return -2;
        case MISSION_FAILURE:          return -1;
        case MISSION_SUCCESS:          *coin+=5;return 1;
        case MISSION_CRITICAL_SUCCESS: *coin+=10;return 2;
        default:                       return -1;
    }

}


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



int create_child_process(stats *game_data){
    int random_number = rand() % 100;
    pid_t child_pid;
    int live_delta;
    int coin = 0;


    fflush(stdout);

    child_pid = fork();

    if (child_pid == -1) {
        perror("fork");
        return -1;
    }

    else if (child_pid == 0) {
        printf("I'm the child, my PID is: %ld\n", (long)getpid());
        fflush(stdout); // Flush stdout buffer before _exit() discards it
        _exit(mission_result(random_number));
    }

    live_delta = outcome_to_points(wait_child(child_pid), &coin);
    apply_player_effect(game_data, coin, live_delta);

    return 0;

}
