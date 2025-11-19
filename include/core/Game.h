#ifndef GAME_H
#define GAME_H

#include "../core/Camera.h"
#include "../scenes/Room.h"

struct Game {
    Camera camera;
    Room* room;
    int keysCollected;
    bool gameWon;
    float winTimer;
    bool showNotEnoughItems;
    float messageTimer;
    
    Game();
    ~Game();
    void init();
    void update();
    void render();
    void processKey(unsigned char key, bool pressed);
    void processMouse(int x, int y);
    float distance(float x1, float y1, float z1, float x2, float y2, float z2);
};

#endif

