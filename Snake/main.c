#include "main.h"
#include "init/game_init.h"

int main(){
    bool status = EXIT_FAILURE; 
    struct Application *app = NULL;
    if(app_new(&app)){
        app_run(app);
        status = EXIT_SUCCESS;
    }
    app_free(&app);
    return status;
}
