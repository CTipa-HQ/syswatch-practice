
#include <sys/utsname.h>
#include <stdio.h>
#include "../include/system.h"
#include "../include/game.h"
#include "../include/missions.h"

void process_menu_option(int option, stats *game_data){
    struct utsname info;

    switch (option) {
        case 0:
            show_game_stats(*game_data);
            break;

        case 1:
            show_system_info(&info);
            break;

        case 2:
            create_child_process();
            break;

        case 3:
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
    printf("0. Show game stats\n");
    printf("1. Show system information\n");
    printf("2. Send a child on a mission\n");
    printf("3. Pending\n");
    printf("-1. Exit\n");
    printf("Select an option: ");
}
