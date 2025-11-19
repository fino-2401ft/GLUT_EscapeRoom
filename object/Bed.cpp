#include <GL/freeglut.h>
#include <vector>
#include <cmath>

struct Vec3
{
    float x, y, z;
    Vec3(float a = 0, float b = 0, float c = 0) : x(a), y(b), z(c) {}
};
struct Box
{
    Vec3 pos;
    Vec3 size;
    Vec3 color;
};

std::vector<Box> bedParts;

// Thêm hộp
void addBox(float px, float py, float pz, float sx, float sy, float sz,
            float r = 1, float g = 1, float b = 1)
{
    bedParts.push_back({{px, py, pz}, {sx, sy, sz}, {r, g, b}});
}

// Vẽ hộp có Normal đúng để tính ánh sáng
void drawSolidBox(float w, float h, float d)
{
    float hw = w / 2, hh = h / 2, hd = d / 2;
    glBegin(GL_QUADS);

    // Front
    glNormal3f(0, 0, 1);
    glVertex3f(-hw, -hh, hd);
    glVertex3f(hw, -hh, hd);
    glVertex3f(hw, hh, hd);
    glVertex3f(-hw, hh, hd);
    // Back
    glNormal3f(0, 0, -1);
    glVertex3f(-hw, -hh, -hd);
    glVertex3f(-hw, hh, -hd);
    glVertex3f(hw, hh, -hd);
    glVertex3f(hw, -hh, -hd);
    // Top
    glNormal3f(0, 1, 0);
    glVertex3f(-hw, hh, -hd);
    glVertex3f(-hw, hh, hd);
    glVertex3f(hw, hh, hd);
    glVertex3f(hw, hh, -hd);
    // Bottom
    glNormal3f(0, -1, 0);
    glVertex3f(-hw, -hh, -hd);
    glVertex3f(hw, -hh, -hd);
    glVertex3f(hw, -hh, hd);
    glVertex3f(-hw, -hh, hd);
    // Right
    glNormal3f(1, 0, 0);
    glVertex3f(hw, -hh, -hd);
    glVertex3f(hw, -hh, hd);
    glVertex3f(hw, hh, hd);
    glVertex3f(hw, hh, -hd);
    // Left
    glNormal3f(-1, 0, 0);
    glVertex3f(-hw, -hh, -hd);
    glVertex3f(-hw, -hh, hd);
    glVertex3f(-hw, hh, hd);
    glVertex3f(-hw, hh, -hd);

    glEnd();
}

void drawBox(const Box &b)
{
    glColor3f(b.color.x, b.color.y, b.color.z);
    glPushMatrix();
    glTranslatef(b.pos.x, b.pos.y, b.pos.z);
    drawSolidBox(b.size.x, b.size.y, b.size.z);
    glPopMatrix();
}

// Xây dựng giường đúng kích thước thật
void buildBed()
{
    bedParts.clear();
    float s = 0.001f; // 1mm → 0.001

    float L = 2000 * s, W = 1760 * s, H = 300 * s;
    float headH = 1200 * s, headT = 80 * s;

    // Khung giường + hộc kéo (màu gỗ Veneer sáng)
    addBox(0, H / 2, 0, L, H, W, 0.90f, 0.75f, 0.55f);
    // Đầu giường
    addBox(0, H / 2 + headH / 2, W / 2 - headT / 2, L, headH, headT, 0.85f, 0.70f, 0.50f);
    // Thanh trang trí đầu giường
    addBox(0, 1100 * s, W / 2 - headT / 2, L * 0.95f, 100 * s, headT * 1.3f, 0.75f, 0.60f, 0.40f);

    // Nệm
    addBox(0, H + 130 * s, 0, 1600 * s, 260 * s, 1600 * s, 0.35f, 0.35f, 0.40f);
    addBox(0, H + 280 * s, 0, 1580 * s, 100 * s, 1580 * s, 0.92f, 0.92f, 0.95f);

    // Gối
    addBox(-300 * s, H + 400 * s, 550 * s, 650 * s, 200 * s, 550 * s, 0.98f, 0.98f, 1.00f);
    addBox(300 * s, H + 400 * s, 550 * s, 650 * s, 200 * s, 550 * s, 0.98f, 0.98f, 1.00f);

    // Tủ đầu giường
    addBox(L / 2 + 350 * s, 250 * s, W / 2 - 300 * s, 600 * s, 500 * s, 450 * s, 0.90f, 0.75f, 0.55f);
}

void initLighting()
{
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_LIGHT1);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);

    // Vật liệu gỗ Veneer đẹp
    GLfloat mat_specular[] = {0.6f, 0.6f, 0.6f, 1.0f};
    GLfloat mat_shininess[] = {30.0f};
    GLfloat mat_ambient[] = {0.3f, 0.25f, 0.2f, 1.0f};
    glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
    glMaterialfv(GL_FRONT, GL_SHININESS, mat_shininess);
    glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);

    // Ánh sáng chính (trên đầu)
    GLfloat light0_pos[] = {0.0f, 5.0f, 0.0f, 1.0f};
    GLfloat light0_diff[] = {1.0f, 1.0f, 0.9f, 1.0f};
    glLightfv(GL_LIGHT0, GL_POSITION, light0_pos);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, light0_diff);

    // Ánh sáng phụ (bên trái)
    GLfloat light1_pos[] = {-3.0f, 2.0f, 3.0f, 1.0f};
    GLfloat light1_diff[] = {0.6f, 0.7f, 0.8f, 1.0f};
    glLightfv(GL_LIGHT1, GL_POSITION, light1_pos);
    glLightfv(GL_LIGHT1, GL_DIFFUSE, light1_diff);

    glEnable(GL_NORMALIZE);
}
