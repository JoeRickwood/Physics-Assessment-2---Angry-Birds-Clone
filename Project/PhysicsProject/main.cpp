#include "PhysicsObject.h"
#include "PhysicsLibrary.h"


#include <iostream>
#include <vector>
#include <windows.h>
#include "Game.h"

using namespace std;


int main()
{
    Game* game = new Game();

    game->StartGame();

    delete game;

    return 0;
}