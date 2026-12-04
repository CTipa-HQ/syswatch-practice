
#include <sys/utsname.h>
#include <stdio.h>
#include "../include/system.h"
#include "../include/game.h"
#include "../include/missions.h"

void process_menu_option(int option, stats *game_data){
    struct utsname info;

    switch (option) {
        case 0:
            show_system_info(&info);
            break;

        case 1:
            create_child_process(game_data);
            show_game_stats(*game_data);
            break;

        case 2:
            break;

        case -1:
            printf("Exiting game...\n");
            break;

        default:
            printf("Invalid option. Try again.\n");
            break;
    }
}

void show_options_message(void) {
    printf("\n=== SysWatch ===\n");
    printf("0. Show system information\n");
    printf("1. Send a child on a mission\n");
    printf("2. Pending\n");
    printf("-1. Exit\n");
    printf("Select an option: ");
}
