#ifndef CAMERA_H
#define CAMERA_H

struct Camera {
    float posX, posY, posZ;
    float yaw, pitch;
    float speed;
    float mouseSensitivity;
    bool firstMouse;
    int lastMouseX, lastMouseY;
    
    Camera();
    void update();
    void processKeyboard(unsigned char key, bool pressed);
    void processMouse(int x, int y);
    void apply();
    bool checkCollision(float newX, float newY, float newZ);
};

#endif

