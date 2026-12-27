#include "main.h"
#include "Game/game.h"

int main(){
    bool status = EXIT_FAILURE;
    struct Game *game = NULL ; 
    if(game_new(&game)){
        game_run(game);
        status = EXIT_SUCCESS; 
    }
    game_free(&game);
    return status; 
}