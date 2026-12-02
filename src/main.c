#include <stdio.h>
#include <sys/utsname.h>
#include "../include/game.h"
#include "../include/menu.h"

int child_exit_code = 0;


int main(void) {
    int option = 0;
    stats game_data = start_game();

    while (option != -1) {
        show_options_message();
        scanf("%d", &option);
        process_menu_option(option, &game_data);
    }

    return 0;
}
