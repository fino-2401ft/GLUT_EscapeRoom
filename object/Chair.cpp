// simple_chair.cpp - Ghế 4 chân cơ bản (đẹp, sạch, dễ hiểu)
// Compile: g++ simple_chair.cpp -o chair -lfreeglut -lopengl32 -lglu32

#include <GL/freeglut.h>

// Vẽ khối hộp (có normal để tô bóng)
static void box(float w, float h, float d)
{
    float hw = w / 2, hh = h / 2, hd = d / 2;
    glBegin(GL_QUADS);
    // Mặt trước
    glNormal3f(0, 0, 1);
    glVertex3f(-hw, -hh, hd); glVertex3f(hw, -hh, hd);
    glVertex3f(hw, hh, hd); glVertex3f(-hw, hh, hd);
    // Mặt sau
    glNormal3f(0, 0, -1);
    glVertex3f(-hw, -hh, -hd); glVertex3f(-hw, hh, -hd);
    glVertex3f(hw, hh, -hd); glVertex3f(hw, -hh, -hd);
    // Mặt trên
    glNormal3f(0, 1, 0);
    glVertex3f(-hw, hh, -hd); glVertex3f(-hw, hh, hd);
    glVertex3f(hw, hh, hd); glVertex3f(hw, hh, -hd);
    // Mặt dưới
    glNormal3f(0, -1, 0);
    glVertex3f(-hw, -hh, -hd); glVertex3f(hw, -hh, -hd);
    glVertex3f(hw, -hh, hd); glVertex3f(-hw, -hh, hd);
    // Mặt phải
    glNormal3f(1, 0, 0);
    glVertex3f(hw, -hh, -hd); glVertex3f(hw, -hh, hd);
    glVertex3f(hw, hh, hd); glVertex3f(hw, hh, -hd);
    // Mặt trái
    glNormal3f(-1, 0, 0);
    glVertex3f(-hw, -hh, -hd); glVertex3f(-hw, -hh, hd);
    glVertex3f(-hw, hh, hd); glVertex3f(-hw, hh, -hd);
    glEnd();
}

// Vẽ ghế 4 chân cơ bản
void drawChair()
{
    // 1. Mặt ngồi (gỗ nâu)
    glColor3f(0.65f, 0.40f, 0.20f);
    glPushMatrix();
    glTranslatef(0.0f, 0.75f, 0.0f);
    glScalef(0.9f, 0.1f, 0.9f);
    box(1, 1, 1);
    glPopMatrix();

    // 2. Tựa lưng (gỗ nâu)
    glPushMatrix();
    glTranslatef(0.0f, 1.3f, -0.35f);
    glScalef(0.9f, 1.0f, 0.1f);
    box(1, 1, 1);
    glPopMatrix();

    // 3. 4 chân ghế (cao 0.75)
    glColor3f(0.50f, 0.30f, 0.15f);
    glPushMatrix(); glTranslatef(-0.35f, 0.35f, -0.35f); glScalef(0.1f, 0.75f, 0.1f); box(1, 1, 1); glPopMatrix();
    glPushMatrix(); glTranslatef(0.35f, 0.35f, -0.35f); glScalef(0.1f, 0.75f, 0.1f); box(1, 1, 1); glPopMatrix();
    glPushMatrix(); glTranslatef(-0.35f, 0.35f, 0.35f); glScalef(0.1f, 0.75f, 0.1f); box(1, 1, 1); glPopMatrix();
    glPushMatrix(); glTranslatef(0.35f, 0.35f, 0.35f); glScalef(0.1f, 0.75f, 0.1f); box(1, 1, 1); glPopMatrix();
}
