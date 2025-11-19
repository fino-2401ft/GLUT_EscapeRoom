#include <GL/freeglut.h>
#include <cmath>
#include <vector>
#include <iostream>
using namespace std;

// ====================== MATERIAL ======================
static const GLfloat WOOD_SPEC[] = {0.60f, 0.50f, 0.40f, 1.0f};
static const GLfloat LEATHER_SPEC[] = {0.40f, 0.40f, 0.40f, 1.0f};
static const GLfloat FABRIC_SPEC[] = {0.30f, 0.30f, 0.30f, 1.0f};

// ====================== CAMERA FPS ======================
float posX = 0.0f, posZ = 0.0f;
int windowWidth = 1200;
int windowHeight = 700;
float angleY = 0.0f, angleP = 0.0f;
float lookX, lookZ;
float moveSpeed = 0.156f; // tăng 30% tốc độ cho phòng to hơn
float mouseSpeed = 0.2f;
bool firstMouse = true;

// ====================== KEY & TRẠNG THÁI ======================
struct KeyObj
{
    float x, y, z;
    bool collected = false;
    KeyObj(float xx, float yy, float zz) : x(xx), y(yy), z(zz) {}
};
vector<KeyObj> keys;
int collectedCount = 0;
bool doorOpened = false;
bool gameWon = false;

// TỶ LỆ PHÓNG TO 30%
const float SCALE = 1.3f;

// ====================== HỘP CÓ NORMAL ======================
void drawSolidBox(float w, float h, float d)
{
    float hw = w * 0.5f, hh = h * 0.5f, hd = d * 0.5f;
    glBegin(GL_QUADS);
    glNormal3f(0, 0, 1);
    glVertex3f(-hw, -hh, hd);
    glVertex3f(hw, -hh, hd);
    glVertex3f(hw, hh, hd);
    glVertex3f(-hw, hh, hd);
    glNormal3f(0, 0, -1);
    glVertex3f(-hw, -hh, -hd);
    glVertex3f(-hw, hh, -hd);
    glVertex3f(hw, hh, -hd);
    glVertex3f(hw, -hh, -hd);
    glNormal3f(0, 1, 0);
    glVertex3f(-hw, hh, -hd);
    glVertex3f(-hw, hh, hd);
    glVertex3f(hw, hh, hd);
    glVertex3f(hw, hh, -hd);
    glNormal3f(0, -1, 0);
    glVertex3f(-hw, -hh, -hd);
    glVertex3f(hw, -hh, -hd);
    glVertex3f(hw, -hh, hd);
    glVertex3f(-hw, -hh, hd);
    glNormal3f(1, 0, 0);
    glVertex3f(hw, -hh, -hd);
    glVertex3f(hw, -hh, hd);
    glVertex3f(hw, hh, hd);
    glVertex3f(hw, hh, -hd);
    glNormal3f(-1, 0, 0);
    glVertex3f(-hw, -hh, -hd);
    glVertex3f(-hw, -hh, hd);
    glVertex3f(-hw, hh, hd);
    glVertex3f(-hw, hh, -hd);
    glEnd();
}

// ====================== TỌA ĐỘ ĐÃ SCALE ======================
void scaledTranslate(float x, float y, float z) { glTranslatef(x * SCALE, y * SCALE, z * SCALE); }
void scaledScale(float x, float y, float z) { glScalef(x * SCALE, y * SCALE, z * SCALE); }

// ====================== KỆ TV ======================
void drawTVStand()
{
    glPushMatrix();
    scaledTranslate(0.0f, 0.0f, -5.0f); // SÁT HOÀN TOÀN tường Nam (6.5 - 0.5*chiều sâu tủ)

    const float W = 2.4f, H = 0.5f, D = 0.45f, legH = 0.12f;

    // Mặt trên kệ
    glColor3f(0.85f, 0.70f, 0.50f);
    glPushMatrix();
    glTranslatef(0, H - 0.04f, 0);
    scaledScale(W, 0.08f, D);
    drawSolidBox(1, 1, 1);
    glPopMatrix();

    // Ngăn kéo
    glColor3f(0.95f, 0.95f, 0.96f);
    float dw = 0.7f;
    glPushMatrix();
    scaledTranslate(-W / 2 + dw / 2 + 0.05f, H / 2 - 0.08f, 0);
    scaledScale(dw, 0.35f, D);
    drawSolidBox(1, 1, 1);
    glPopMatrix();
    glPushMatrix();
    scaledTranslate(W / 2 - dw / 2 - 0.05f, H / 2 - 0.08f, 0);
    scaledScale(dw, 0.35f, D);
    drawSolidBox(1, 1, 1);
    glPopMatrix();

    // Tay nắm
    GLUquadric *q = gluNewQuadric();
    glColor3f(0.75f, 0.75f, 0.80f);
    glPushMatrix();
    glTranslatef(-0.55f * SCALE, 0.35f * SCALE, 0.23f * SCALE);
    glRotatef(90, 1, 0, 0);
    gluCylinder(q, 0.008f * SCALE, 0.008f * SCALE, 0.18f * SCALE, 16, 1);
    glPopMatrix();
    glPushMatrix();
    glTranslatef(0.55f * SCALE, 0.35f * SCALE, 0.23f * SCALE);
    glRotatef(90, 1, 0, 0);
    gluCylinder(q, 0.008f * SCALE, 0.008f * SCALE, 0.18f * SCALE, 16, 1);
    glPopMatrix();
    gluDeleteQuadric(q);

    // Chân
    glColor3f(0.85f, 0.70f, 0.50f);
    float lx[] = {-0.9f, 0.9f, -0.9f, 0.9f};
    float lz[] = {0.15f, 0.15f, -0.15f, -0.15f};
    for (int i = 0; i < 4; i++)
    {
        glPushMatrix();
        scaledTranslate(lx[i], legH * 0.5f, lz[i]);
        scaledScale(0.06f, legH, 0.06f);
        drawSolidBox(1, 1, 1);
        glPopMatrix();
    }
    glPopMatrix();
}

// ====================== GIƯỜNG ======================
void drawBed()
{
    glPushMatrix();
    scaledTranslate(-3.5f, 0, 3.5f);
    // (tất cả tọa độ + kích thước bên trong đều nhân SCALE tự động qua hàm scaledTranslate/scaledScale)
    glColor3f(0.90f, 0.75f, 0.55f);
    glPushMatrix();
    glTranslatef(0, 0.30f * SCALE, 0);
    scaledScale(2.0f, 0.30f, 1.76f);
    drawSolidBox(1, 1, 1);
    glPopMatrix();
    glColor3f(0.85f, 0.70f, 0.50f);
    glPushMatrix();
    glTranslatef(0, 0.90f * SCALE, 0.84f * SCALE);
    scaledScale(2.0f, 1.20f, 0.08f);
    drawSolidBox(1, 1, 1);
    glPopMatrix();
    glColor3f(0.75f, 0.60f, 0.40f);
    glPushMatrix();
    glTranslatef(0, 1.10f * SCALE, 0.84f * SCALE);
    scaledScale(1.90f, 0.10f, 0.10f);
    drawSolidBox(1, 1, 1);
    glPopMatrix();
    glColor3f(0.35f, 0.35f, 0.40f);
    glPushMatrix();
    glTranslatef(0, 0.56f * SCALE, 0);
    scaledScale(1.60f, 0.26f, 1.60f);
    drawSolidBox(1, 1, 1);
    glPopMatrix();
    glColor3f(0.92f, 0.92f, 0.95f);
    glPushMatrix();
    glTranslatef(0, 0.84f * SCALE, 0);
    scaledScale(1.58f, 0.20f, 1.58f);
    drawSolidBox(1, 1, 1);
    glPopMatrix();
    glColor3f(0.98f, 0.98f, 1.00f);
    glPushMatrix();
    scaledTranslate(-0.30f, 1.04f, 0.55f);
    scaledScale(0.65f, 0.20f, 0.55f);
    drawSolidBox(1, 1, 1);
    glPopMatrix();
    glPushMatrix();
    scaledTranslate(0.30f, 1.04f, 0.55f);
    scaledScale(0.65f, 0.20f, 0.55f);
    drawSolidBox(1, 1, 1);
    glPopMatrix();
    glColor3f(0.90f, 0.75f, 0.55f);
    glPushMatrix();
    scaledTranslate(1.35f, 0.25f, 0.58f);
    scaledScale(0.60f, 0.50f, 0.45f);
    drawSolidBox(1, 1, 1);
    glPopMatrix();
    glPopMatrix();
}

// ====================== SOFA (HƯỚNG VỀ TV) ======================
void drawLongSofa()
{
    glPushMatrix();
    glRotatef(180, 0, 1, 0); // sofa quay mặt về TV

    glMaterialfv(GL_FRONT, GL_SPECULAR, FABRIC_SPEC);
    glMaterialf(GL_FRONT, GL_SHININESS, 12.0f);
    glColor3f(0.62f, 0.62f, 0.65f);

    glPushMatrix();
    glTranslatef(0, 0.48f * SCALE, 0);
    scaledScale(2.8f, 0.32f, 1.1f);
    drawSolidBox(1, 1, 1);
    glPopMatrix();
    glPushMatrix();
    glTranslatef(0, 1.1f * SCALE, -0.38f * SCALE);
    scaledScale(2.8f, 1.0f, 0.35f);
    drawSolidBox(1, 1, 1);
    glPopMatrix();
    glPushMatrix();
    scaledTranslate(-1.45f, 0.75f, 0);
    scaledScale(0.2f, 0.75f, 1.0f);
    drawSolidBox(1, 1, 1);
    glPopMatrix();
    glPushMatrix();
    scaledTranslate(1.45f, 0.75f, 0);
    scaledScale(0.2f, 0.75f, 1.0f);
    drawSolidBox(1, 1, 1);
    glPopMatrix();

    glMaterialfv(GL_FRONT, GL_SPECULAR, WOOD_SPEC);
    glMaterialf(GL_FRONT, GL_SHININESS, 35.0f);
    glColor3f(0.32f, 0.20f, 0.13f);

    float legs[4][2] = {{-1.2f, -0.4f}, {1.2f, -0.4f}, {-1.2f, 0.4f}, {1.2f, 0.4f}};
    for (int i = 0; i < 4; i++)
    {
        glPushMatrix();
        scaledTranslate(legs[i][0], 0.18f, legs[i][1]);
        scaledScale(0.12f, 0.36f, 0.12f);
        drawSolidBox(1, 1, 1);
        glPopMatrix();
    }
    glPushMatrix();
    glTranslatef(0, 0.25f * SCALE, 0);
    scaledScale(3.0f, 0.12f, 1.2f);
    drawSolidBox(1, 1, 1);
    glPopMatrix();
    glPopMatrix();
}

// ====================== BÀN ĂN + GHẾ ======================
void drawDiningTable()
{
    glPushMatrix();
    scaledTranslate(2.5f, 0, 3.2f);
    glColor3f(0.38f, 0.24f, 0.15f);
    glPushMatrix();
    glTranslatef(0, 0.78f * SCALE, 0);
    scaledScale(3.0f, 0.08f, 1.2f);
    drawSolidBox(1, 1, 1);
    glPopMatrix();
    glColor3f(0.30f, 0.18f, 0.12f);
    float leg[4][2] = {{-1.35f, 0.50f}, {1.35f, 0.50f}, {-1.35f, -0.50f}, {1.35f, -0.50f}};
    for (int i = 0; i < 4; i++)
    {
        glPushMatrix();
        scaledTranslate(leg[i][0], 0.39f, leg[i][1]);
        scaledScale(0.12f, 0.78f, 0.12f);
        drawSolidBox(1, 1, 1);
        glPopMatrix();
    }
    glPopMatrix();
}

void drawDiningChair()
{
    glPushMatrix();
    glColor3f(0.58f, 0.58f, 0.62f);
    glPushMatrix();
    glTranslatef(0, 0.78f * SCALE, 0);
    scaledScale(0.48f, 0.10f, 0.48f);
    drawSolidBox(1, 1, 1);
    glPopMatrix();
    glPushMatrix();
    glTranslatef(0, 1.25f * SCALE, -0.20f * SCALE);
    scaledScale(0.48f, 0.90f, 0.10f);
    drawSolidBox(1, 1, 1);
    glPopMatrix();
    glColor3f(0.32f, 0.20f, 0.13f);
    float f[4][2] = {{-0.18f, -0.18f}, {0.18f, -0.18f}, {-0.18f, 0.18f}, {0.18f, 0.18f}};
    for (int i = 0; i < 4; i++)
    {
        glPushMatrix();
        scaledTranslate(f[i][0], 0.38f * 0.8f, f[i][1]);
        scaledScale(0.08f, 0.76f, 0.08f);
        drawSolidBox(1, 1, 1);
        glPopMatrix();
    }
    glPopMatrix();
}

void drawDiningChairs()
{
    float tx = 2.5f * SCALE, tz = 3.2f * SCALE, offset = 0.75f * SCALE;
    auto chair = [&](float x, float z, float rot)
    {
        glPushMatrix();
        glTranslatef(x, 0, z);
        glRotatef(rot, 0, 1, 0);
        drawDiningChair();
        glPopMatrix();
    };
    chair(tx - 1.8f * SCALE, tz + offset, 180);
    chair(tx, tz + offset, 180);
    chair(tx + 1.8f * SCALE, tz + offset, 180);
    chair(tx - 1.8f * SCALE, tz - offset, 0);
    chair(tx, tz - offset, 0);
    chair(tx + 1.8f * SCALE, tz - offset, 0);
}

// ====================== HOÀN THIỆN PHÒNG ======================
void drawFullInterior()
{
    // Thảm
    glColor3f(0.98f, 0.98f, 0.96f);
    glPushMatrix();
    glTranslatef(0, 0.01f * SCALE, 0);
    glScalef(8.0f * SCALE, 0.02f * SCALE, 8.0f * SCALE);
    drawSolidBox(1, 1, 1);
    glPopMatrix();

    // Đèn chùm
    glColor3f(0.95f, 0.90f, 0.70f);
    glPushMatrix();
    glTranslatef(0, 2.48f * SCALE, 0);
    glutSolidSphere(0.25f * SCALE, 20, 20);
    glPopMatrix();
    glColor3f(0.9f, 0.9f, 1.0f);
    for (int i = 0; i < 12; i++)
    {
        glPushMatrix();
        glRotatef(i * 30, 0, 1, 0);
        glTranslatef(0.3f * SCALE, 2.2f * SCALE, 0);
        scaledScale(0.02f, 0.6f, 0.02f);
        drawSolidBox(1, 1, 1);
        glPopMatrix();
    }

    // Cửa sổ + rèm
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(0.6f, 0.8f, 1.0f, 0.35f);
    glPushMatrix();
    glTranslatef(0, 1.25f * SCALE, 4.99f * SCALE);
    glScalef(9.0f * SCALE, 2.5f * SCALE, 0.01f * SCALE);
    drawSolidBox(1, 1, 1);
    glPopMatrix();
    glDisable(GL_BLEND);
    glColor3f(0.98f, 0.98f, 0.98f);
    glPushMatrix();
    scaledTranslate(-2.5f, 2.0f, 4.95f);
    scaledScale(2.0f, 2.0f, 0.05f);
    drawSolidBox(1, 1, 1);
    glPopMatrix();
    glPushMatrix();
    scaledTranslate(2.5f, 2.0f, 4.95f);
    scaledScale(2.0f, 2.0f, 0.05f);
    drawSolidBox(1, 1, 1);
    glPopMatrix();

    // Tủ rượu
    glPushMatrix();
    scaledTranslate(4.2f, 0.9f, 2.8f);
    glColor3f(0.32f, 0.20f, 0.13f);
    scaledScale(0.8f, 1.8f, 0.6f);
    drawSolidBox(1, 1, 1);
    glPopMatrix();
    glEnable(GL_BLEND);
    glColor4f(0.7f, 0.9f, 1.0f, 0.4f);
    glPushMatrix();
    scaledTranslate(4.2f, 0.9f, 3.1f);
    scaledScale(0.76f, 1.7f, 0.01f);
    drawSolidBox(1, 1, 1);
    glPopMatrix();
    glDisable(GL_BLEND);

    // Tranh + đồng hồ + cây
    glColor3f(0.1f, 0.1f, 0.1f);
    glPushMatrix();
    glTranslatef(0, 1.8f * SCALE, -4.9f * SCALE);
    scaledScale(3.0f, 1.8f, 0.05f);
    drawSolidBox(1, 1, 1);
    glPopMatrix();
    glColor3f(0.9f, 0.8f, 0.6f);
    glPushMatrix();
    scaledTranslate(4.0f, 2.0f, 0);
    scaledScale(0.6f, 0.6f, 0.1f);
    drawSolidBox(1, 1, 1);
    glPopMatrix();
    glColor3f(0.2f, 0.15f, 0.1f);
    glPushMatrix();
    scaledTranslate(-3.8f, 0.3f, -3.5f);
    scaledScale(0.4f, 0.6f, 0.4f);
    drawSolidBox(1, 1, 1);
    glPopMatrix();
    glColor3f(0.15f, 0.45f, 0.15f);
    glPushMatrix();
    scaledTranslate(-3.8f, 1.2f, -3.5f);
    glutSolidSphere(0.6f * SCALE, 12, 12);
    glPopMatrix();
}

// ====================== PHÒNG + CỬA ======================
void drawRoom()
{
    const float S = SCALE;
    glColor3f(0.8f, 0.8f, 0.8f); // sàn
    glPushMatrix();
    glTranslatef(0, -0.01f * S, 0);
    glScalef(13 * S, 0.02f * S, 13 * S);
    glutSolidCube(1);
    glPopMatrix();

    glColor3f(0.9f, 0.9f, 0.95f); // 4 tường
    glPushMatrix();
    glTranslatef(0, 1.25f * S, -6.5f * S);
    glScalef(13.1f * S, 2.5f * S, 0.1f * S);
    glutSolidCube(1);
    glPopMatrix(); // Nam
    glPushMatrix();
    glTranslatef(0, 1.25f * S, 6.5f * S);
    glScalef(13.1f * S, 2.5f * S, 0.1f * S);
    glutSolidCube(1);
    glPopMatrix(); // Bắc
    glPushMatrix();
    glTranslatef(-6.5f * S, 1.25f * S, 0);
    glScalef(0.1f * S, 2.5f * S, 13.1f * S);
    glutSolidCube(1);
    glPopMatrix(); // Tây
    glPushMatrix();
    glTranslatef(6.5f * S, 1.25f * S, 0);
    glScalef(0.1f * S, 2.5f * S, 13.1f * S);
    glutSolidCube(1);
    glPopMatrix(); // Đông

    glColor3f(0.9f, 0.9f, 0.9f); // trần
    glPushMatrix();
    glTranslatef(0, 2.5f * S, 0);
    glScalef(13 * S, 0.1f * S, 13 * S);
    glutSolidCube(1);
    glPopMatrix();
}

void drawDoor()
{
    glColor3f(0.4f, 0.2f, 0.0f);
    glPushMatrix();
    glTranslatef(0, 1.0f * SCALE, 6.3f * SCALE); // sát tường Bắc

    if (doorOpened)
    {
        glTranslatef(0.9f * SCALE, 0, 0);
        glRotatef(110, 0, 1, 0);
        glTranslatef(-0.9f * SCALE, 0, 0);
    }

    scaledScale(1.8f, 2.0f, 0.1f);
    glutSolidCube(1);
    glPopMatrix();

    if (!doorOpened)
    {
        glColor3f(0.9f, 0.1f, 0.1f);
        glPushMatrix();
        glTranslatef(0, 1.8f * SCALE, 6.41f * SCALE);
        glScalef(0.01f, 0.01f, 0.01f);
        const char *t = "EXIT";
        for (const char *c = t; *c; c++)
            glutStrokeCharacter(GLUT_STROKE_ROMAN, *c);
        glPopMatrix();
    }
}

// ====================== KEY ======================
void drawKey()
{
    glColor3f(1.0f, 0.85f, 0.0f);
    glPushMatrix();
    glTranslatef(-1.3f * SCALE, 0, 0);
    glRotatef(90, 0, 1, 0);
    glutSolidTorus(0.15f * SCALE, 0.4f * SCALE, 20, 30);
    glPopMatrix();
    glPushMatrix();
    glTranslatef(0.3f * SCALE, 0, 0);
    scaledScale(2.4f, 0.18f, 0.18f);
    glutSolidCube(1);
    glPopMatrix();
    glPushMatrix();
    glTranslatef(1.5f * SCALE, 0, 0);
    scaledScale(0.6f, 0.45f, 0.25f);
    glutSolidCube(1);
    glPopMatrix();
    glPushMatrix();
    glTranslatef(1.75f * SCALE, 0.13f * SCALE, 0);
    scaledScale(0.3f, 0.15f, 0.2f);
    glutSolidCube(1);
    glPopMatrix();
    glPushMatrix();
    glTranslatef(1.75f * SCALE, -0.13f * SCALE, 0);
    scaledScale(0.3f, 0.15f, 0.2f);
    glutSolidCube(1);
    glPopMatrix();
}

// ====================== LIGHTING ======================
void initLighting()
{ /* giữ nguyên như cũ */
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_LIGHT1);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);
    glEnable(GL_NORMALIZE);
    GLfloat ambient[] = {0.45f, 0.45f, 0.48f, 1.0f};
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, ambient);
    GLfloat l0[] = {0, 4 * SCALE, 0, 1};
    GLfloat diff0[] = {1, 1, 0.9f, 1};
    glLightfv(GL_LIGHT0, GL_POSITION, l0);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diff0);
    GLfloat l1[] = {-3 * SCALE, 2 * SCALE, 3 * SCALE, 1};
    GLfloat diff1[] = {0.6f, 0.7f, 0.8f, 1};
    glLightfv(GL_LIGHT1, GL_POSITION, l1);
    glLightfv(GL_LIGHT1, GL_DIFFUSE, diff1);
}

// ====================== VA CHẠM ======================
bool isNear(float px, float pz, float ox, float oz, float r = 1.0f)
{
    return (px - ox) * (px - ox) + (pz - oz) * (pz - oz) < r * r;
}

void checkCollision()
{
    for (auto &k : keys)
    {
        if (!k.collected && isNear(posX, posZ, k.x * SCALE, k.z * SCALE, 0.8f * SCALE))
        {
            k.collected = true;
            collectedCount++;
        }
    }
    if (collectedCount >= 5 && isNear(posX, posZ, 0.0f, 6.3f * SCALE, 1.5f * SCALE))
    {
        doorOpened = true;
        gameWon = true;
    }
}

// ====================== DISPLAY ======================
void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    float rad = angleY * 3.14159f / 180.0f;
    lookX = sin(rad);
    lookZ = -cos(rad);
    gluLookAt(posX, 1.3f, posZ, posX + lookX, 1.3f + sin(angleP * 3.14159f / 180.0f), posZ + lookZ, 0, 1, 0);

    drawRoom();
    drawFullInterior();
    drawBed();
    drawLongSofa();
    drawTVStand();
    drawDiningTable();
    drawDiningChairs();
    drawDoor();

    for (const auto &k : keys)
        if (!k.collected)
        {
            glPushMatrix();
            glTranslatef(k.x * SCALE, k.y * SCALE, k.z * SCALE);
            glRotatef(glutGet(GLUT_ELAPSED_TIME) / 10.0f, 0, 1, 0);
            glScalef(0.25f * SCALE, 0.25f * SCALE, 0.25f * SCALE);
            drawKey();
            glPopMatrix();
        }

    // HUD (giữ nguyên)
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, 1000, 600, 0);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
    glColor3f(1, 1, 0);
    char buf[50];
    sprintf(buf, "KEY: %d/5", collectedCount);
    glRasterPos2i(20, 40);
    for (char *c = buf; *c; c++)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);
    if (gameWon)
    {
        glColor3f(0, 1, 0);
        const char *win = "YOU WIN! CUA DA MO!";
        glRasterPos2i(320, 300);
        for (const char *c = win; *c; c++)
            glutBitmapCharacter(GLUT_BITMAP_TIMES_ROMAN_24, *c);
    }
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glutSwapBuffers();
}

// ====================== INPUT ======================
void keyboard(unsigned char k, int, int)
{
    float dx = lookX * moveSpeed, dz = lookZ * moveSpeed;
    if (k == 'w')
    {
        posX += dx;
        posZ += dz;
    }
    if (k == 's')
    {
        posX -= dx;
        posZ -= dz;
    }
    if (k == 'a')
    {
        posX += dz;
        posZ -= dx;
    }
    if (k == 'd')
    {
        posX -= dz;
        posZ += dx;
    }
    if (k == 27)
        exit(0);
    posX = fmaxf(-6.2f * SCALE, fminf(6.2f * SCALE, posX));
    posZ = fmaxf(-6.2f * SCALE, fminf(6.2f * SCALE, posZ));
    checkCollision();
    glutPostRedisplay();
}

void motion(int x, int y)
{
    if (firstMouse)
    {
        firstMouse = false;
        glutWarpPointer(windowWidth / 2, windowHeight / 2);
        return;
    }
    angleY += (x - windowWidth / 2) * mouseSpeed;
    angleP -= (y - windowHeight / 2) * mouseSpeed;
    angleP = fmaxf(-89, fminf(89, angleP));
    glutWarpPointer(windowWidth / 2, windowHeight / 2);
    glutPostRedisplay();
}

void reshape(int w, int h)
{
    windowWidth = w;
    windowHeight = h;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60, (float)w / h, 0.1, 100);
    glMatrixMode(GL_MODELVIEW);
    glutWarpPointer(w / 2, h / 2);
}

// ====================== MAIN ======================
int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(1200, 700);
    glutCreateWindow("PENTHOUSE ESCAPE 3D - SUPER LUXURY 2025");

    initLighting();
    glEnable(GL_DEPTH_TEST);
    glClearColor(0.4f, 0.6f, 0.9f, 1);

    // Key positions cũng scale 30%
    keys = {
        KeyObj(-3.5f, 1.1f, 3.5f),
        KeyObj(4.0f, 1.9f, -1.5f),
        KeyObj(-1.0f, 0.7f, 0.0f),
        KeyObj(2.5f, 1.6f, 3.2f),
        KeyObj(3.8f, 0.5f, -3.8f)};

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutPassiveMotionFunc(motion);
    glutSetCursor(GLUT_CURSOR_NONE);

    cout << "=== PENTHOUSE ESCAPE 3D - PHONG CACH SANG TRONG 2025 ===\n";
    cout << "Phong da duoc mo rong 30% - Tim du 5 chiec Key vang de thoat!\n";

    glutMainLoop();
    return 0;
}