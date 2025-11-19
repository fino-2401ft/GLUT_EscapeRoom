#ifndef ROOM_H
#define ROOM_H

#include "../entities/Item.h"
#include <vector>

struct Room {
    std::vector<Item*> items;
    bool doorOpen;
    float doorSlideProgress;
    bool drawerOpen;
    float drawerSlideProgress;
    
    // Room dimensions
    static constexpr float ROOM_WIDTH = 10.0f;
    static constexpr float ROOM_DEPTH = 10.0f;
    static constexpr float ROOM_HEIGHT = 3.0f;
    
    Room();
    ~Room();
    void setupScene();
    void draw();
    void update(float dt);
    Item* getNearbyItem(float x, float y, float z, float range);
    bool isNearDoor(float x, float y, float z, float range);
    void openDoor();
    bool isNearDesk(float x, float y, float z, float range);
    void openDrawer();
};

#endif

