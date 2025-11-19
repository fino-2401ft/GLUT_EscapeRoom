// key_gold_FINAL.cpp
// Chỉ vẽ chìa khóa vàng - CHẠY LÀ THẤY NGAY, KHÔNG LỖI
#include <GL/freeglut.h>

// Hàm vẽ chìa khóa vàng
void drawKey()
{
    glColor3f(1.0f, 0.85f, 0.0f);   // màu vàng óng

    // 1. Tay cầm tròn có lỗ
    glPushMatrix();
    glTranslatef(-1.3f, 0.0f, 0.0f);
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
    glutSolidTorus(0.15f, 0.4f, 20, 30);   // vòng dày + lỗ giữa
    glPopMatrix();

    // 2. Thân chìa khóa dài
    glPushMatrix();
    glTranslatef(0.3f, 0.0f, 0.0f);
    glScalef(2.4f, 0.18f, 0.18f);
    glutSolidCube(1.0f);
    glPopMatrix();

    // 3. Đầu chìa khóa (phần vuông)
    glPushMatrix();
    glTranslatef(1.5f, 0.0f, 0.0f);
    glScalef(0.6f, 0.45f, 0.25f);
    glutSolidCube(1.0f);
    glPopMatrix();

    // 4. Răng cưa
    glPushMatrix();
    glTranslatef(1.75f, 0.13f, 0.0f);
    glScalef(0.3f, 0.15f, 0.2f);
    glutSolidCube(1.0f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(1.75f, -0.13f, 0.0f);
    glScalef(0.3f, 0.15f, 0.2f);
    glutSolidCube(1.0f);
    glPopMatrix();
}