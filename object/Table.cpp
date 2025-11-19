// dining_table_long_FIXED.cpp
// Bàn ăn dài 6-8 chỗ – ĐÃ SỬA HOÀN TOÀN LỖI – CHẠY NGAY
#include <GL/freeglut.h>
#include <GL/glu.h>        // cần cho gluNewQuadric (nếu dùng ở đây nhưng để an toàn)

// Vẽ hộp có normal chuẩn
static void box(float w, float h, float d)
{
    float hw = w * 0.5f;
    float hh = h * 0.5f;
    float hd = d * 0.5f;

    glBegin(GL_QUADS);
    // Front
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(-hw, -hh, hd); glVertex3f(hw, -hh, hd);
    glVertex3f(hw, hh, hd); glVertex3f(-hw, hh, hd);
    // Back
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(-hw, -hh, -hd); glVertex3f(-hw, hh, -hd);
    glVertex3f(hw, hh, -hd); glVertex3f(hw, -hh, -hd);
    // Top
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(-hw, hh, -hd); glVertex3f(-hw, hh, hd);
    glVertex3f(hw, hh, hd); glVertex3f(hw, hh, -hd);
    // Bottom
    glNormal3f(0.0f, -1.0f, 0.0f);
    glVertex3f(-hw, -hh, -hd); glVertex3f(hw, -hh, -hd);
    glVertex3f(hw, -hh, hd); glVertex3f(-hw, -hh, hd);
    // Right
    glNormal3f(1.0f, 0.0f, 0.0f);
    glVertex3f(hw, -hh, -hd); glVertex3f(hw, -hh, hd);
    glVertex3f(hw, hh, hd); glVertex3f(hw, hh, -hd);
    // Left
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glVertex3f(-hw, -hh, -hd); glVertex3f(-hw, -hh, hd);
    glVertex3f(-hw, hh, hd); glVertex3f(-hw, hh, -hd);
    glEnd();
}

void drawDiningTable()
{
    // Mặt bàn – gỗ óc chó dày 8cm
    glColor3f(0.38f, 0.24f, 0.15f);
    GLfloat woodSpec[] = { 0.6f, 0.5f, 0.4f, 1.0f };
    glMaterialfv(GL_FRONT, GL_SPECULAR, woodSpec);
    glMaterialf(GL_FRONT, GL_SHININESS, 40.0f);

    glPushMatrix();
    glTranslatef(0.0f, 0.78f, 0.0f);      // cao bàn 78cm
    glScalef(3.0f, 0.08f, 1.2f);           // dài 3m, rộng 1.2m
    box(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    // 4 chân vuông chắc chắn
    glColor3f(0.30f, 0.18f, 0.12f);
    float leg[4][2] = {
        {-1.35f,  0.50f}, { 1.35f,  0.50f},
        {-1.35f, -0.50f}, { 1.35f, -0.50f}
    };

    for (int i = 0; i < 4; i++)
    {
        glPushMatrix();
        glTranslatef(leg[i][0], 0.35f, leg[i][1]);   // chân cao 70cm
        glScalef(0.12f, 0.70f, 0.12f);
        box(1.0f, 1.0f, 1.0f);
        glPopMatrix();
    }
}
