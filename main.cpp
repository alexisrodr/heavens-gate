#include "scenemenu.h"
#include "sceneloading.h"
#include "scenegame.h"
#include "scenegame2.h"
#include "sceneselection.h"
#include "scenegame3.h"
#include "scenegame4.h"
#include "scenegame5.h"
#include "scenescoreboard.h"
#include "sceneconsole.h"
#include "scenehowtoplay.h"
#include "ywgo.h"
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>


using namespace sf;

    const int gameWidth = 800;
    const int gameHeight = 700;



int main(){

    RenderWindow window(VideoMode(gameWidth, gameHeight), "Heaven's Gate", Style::Close);
    window.setFramerateLimit(60);
    window.setVerticalSyncEnabled(true);
    int menures , res1, res2, res3, res4, res5, cons;

    while(window.isOpen()){


        menures = menu(window);
        if(menures == 1){
            loading(window);
            res1 = juego(window);
            if(res1 == 1){
                    selection(window);
                    res2 = juego2(window);
                    if(res2 == 1){
                        selection(window);
                        res3 = juego3(window);
                        if(res3 == 1){
                            selection(window);
                            res4 = juego4(window);
                            if(res4 == 1){
                                selection(window);
                                res5 = juego5(window);
                                if(res5 == 3){
                                    YouWin(window);
                                }

                                if(res5 == 2){
                                    YouLose(window);
                                }
                            }
                            if(res4 == 2){
                                YouLose(window);
                            }
                        }
                        if(res3 == 2){
                            YouLose(window);
                        }

                    }
                    if(res2 == 2){
                        YouLose(window);
                    }
            }
            if(res1 == 2){
                YouLose(window);

            }
        }
        if(menures == 2){

            HowToPlay(window);

        }
        if(menures == 3){

            scoreboard(window);

        }
        if(menures == 4){

            cons = console(window);
            if(cons == 1){
                loading(window);
                juego(window);
            }
            if(cons == 2){
                loading(window);
                selection(window);
                juego2(window);
            }
            if(cons == 3){
                loading(window);
                selection(window);
                juego3(window);
            }
            if(cons == 4){
                loading(window);
                selection(window);
                juego4(window);
            }
            if(cons == 5){
                loading(window);
                selection(window);
                juego5(window);
            }

        }


    }

    return 1;

}

