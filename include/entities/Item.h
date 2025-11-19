#ifndef ITEM_H
#define ITEM_H

struct Item {
    float x, y, z;
    bool collected;
    float rotation;  // For animation
    
    Item(float px, float py, float pz);
    void update(float dt);
    void draw();
    bool isNear(float px, float py, float pz, float range);
};

#endif

