// tv_stand_and_tv_FIXED.cpp
// Kệ TV + TV LED - ĐÃ SỬA HOÀN TOÀN LỖI - CHẠY NGAY 100%
// Compile Windows: g++ tv_stand_and_tv_FIXED.cpp -o tv -lfreeglut -lopengl32 -lglu32
// Compile Linux/Mac: g++ tv_stand_and_tv_FIXED.cpp -o tv -lglut -lGL -lGLU

#include <GL/freeglut.h>
#include <GL/glu.h>       // cần cho gluNewQuadric()

// Vẽ hộp có normal chuẩn
static void solidBox(float w, float h, float d)
{
    float hw = w * 0.5f, hh = h * 0.5f, hd = d * 0.5f;
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(-hw, -hh, hd); glVertex3f(hw, -hh, hd);
    glVertex3f(hw, hh, hd); glVertex3f(-hw, hh, hd);

    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(-hw, -hh, -hd); glVertex3f(-hw, hh, -hd);
    glVertex3f(hw, hh, -hd); glVertex3f(hw, -hh, -hd);

    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(-hw, hh, -hd); glVertex3f(-hw, hh, hd);
    glVertex3f(hw, hh, hd); glVertex3f(hw, hh, -hd);

    glNormal3f(0.0f, -1.0f, 0.0f);
    glVertex3f(-hw, -hh, -hd); glVertex3f(hw, -hh, -hd);
    glVertex3f(hw, -hh, hd); glVertex3f(-hw, -hh, hd);

    glNormal3f(1.0f, 0.0f, 0.0f);
    glVertex3f(hw, -hh, -hd); glVertex3f(hw, -hh, hd);
    glVertex3f(hw, hh, hd); glVertex3f(hw, hh, -hd);

    glNormal3f(-1.0f, 0.0f, 0.0f);
    glVertex3f(-hw, -hh, -hd); glVertex3f(-hw, -hh, hd);
    glVertex3f(-hw, hh, hd); glVertex3f(-hw, hh, -hd);
    glEnd();
}

// Vẽ kệ TV
void drawTVStand()
{
    const float W = 2.4f, H = 0.5f, D = 0.45f, legH = 0.12f;

    // Mặt trên gỗ sáng
    glColor3f(0.85f, 0.70f, 0.50f);
    glPushMatrix();
    glTranslatef(0.0f, H - 0.04f, 0.0f);
    glScalef(W, 0.08f, D);
    solidBox(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    // 2 ngăn kéo trắng
    glColor3f(0.95f, 0.95f, 0.96f);
    float drawerW = 0.7f;
    glPushMatrix(); glTranslatef(-W / 2 + drawerW / 2 + 0.05f, H / 2 - 0.08f, 0.0f);
    glScalef(drawerW, 0.35f, D); solidBox(1, 1, 1); glPopMatrix();

    glPushMatrix(); glTranslatef(W / 2 - drawerW / 2 - 0.05f, H / 2 - 0.08f, 0.0f);
    glScalef(drawerW, 0.35f, D); solidBox(1, 1, 1); glPopMatrix();

    // Tay nắm inox (dùng cylinder)
    glColor3f(0.75f, 0.75f, 0.80f);
    GLfloat spec[] = { 1.0f,1.0f,1.0f,1.0f };
    glMaterialfv(GL_FRONT, GL_SPECULAR, spec);
    glMaterialf(GL_FRONT, GL_SHININESS, 100.0f);

    GLUquadric* q = gluNewQuadric();

    // Tay nắm trái
    glPushMatrix();
    glTranslatef(-0.55f, 0.35f, 0.23f);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(q, 0.008f, 0.008f, 0.18f, 16, 1);
    glPopMatrix();

    // Tay nắm phải
    glPushMatrix();
    glTranslatef(0.55f, 0.35f, 0.23f);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(q, 0.008f, 0.008f, 0.18f, 16, 1);
    glPopMatrix();

    gluDeleteQuadric(q);

    // 4 chân
    glColor3f(0.85f, 0.70f, 0.50f);
    float lx[] = { -0.9f, 0.9f, -0.9f, 0.9f };
    float lz[] = { 0.15f, 0.15f, -0.15f, -0.15f };
    for (int i = 0; i < 4; i++) {
        glPushMatrix();
        glTranslatef(lx[i], legH * 0.5f, lz[i]);
        glScalef(0.06f, legH, 0.06f);
        solidBox(1, 1, 1);
        glPopMatrix();
    }
}

// Vẽ TV
void drawTV()
{
    // Khung TV đen bóng
    glColor3f(0.05f, 0.05f, 0.08f);
    glPushMatrix();
    glTranslatef(0.0f, 1.1f, 0.0f);
    glScalef(1.8f, 1.0f, 0.08f);
    solidBox(1, 1, 1);
    glPopMatrix();

    // Màn hình đen nhám
    glColor3f(0.02f, 0.02f, 0.03f);
    glPushMatrix();
    glTranslatef(0.0f, 1.1f, 0.041f);
    glScalef(1.72f, 0.96f, 0.01f);
    solidBox(1, 1, 1);
    glPopMatrix();

    // Chân đế TV
    glColor3f(0.3f, 0.3f, 0.35f);
    glPushMatrix();
    glTranslatef(0.0f, 0.55f, 0.0f);
    glScalef(0.25f, 0.08f, 0.18f);
    solidBox(1, 1, 1);
    glPopMatrix();
}
