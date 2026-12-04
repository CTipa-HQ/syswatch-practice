#ifndef GAME_H
#define GAME_H

typedef struct {
    int lives;
    int cash;
    int turn;

} stats;

stats start_game(void);
void show_game_stats(stats game_data);
void apply_player_effect(stats *game_data, int coin, int live);

#endif
