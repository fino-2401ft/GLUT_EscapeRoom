// wardrobe_2doors_walnut_fixed.cpp
// Tủ quần áo 2 cánh gỗ óc chó - ĐÃ SỬA HOÀN TOÀN LỖI
// Compile: g++ wardrobe_2doors_walnut_fixed.cpp -o tu -lfreeglut -lopengl32 -lglu32   (Windows)
//          g++ wardrobe_2doors_walnut_fixed.cpp -o tu -lglut -lGL -lGLU               (Linux/Mac)

#include <GL/freeglut.h>

// Vẽ khối hộp có normal chuẩn
static void solidBox(float w, float h, float d)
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

// Tay nắm âm (lõm vào cửa)
void drawRecessedHandle(float xPos, float yBase)
{
    glColor3f(0.12f, 0.12f, 0.12f);
    glPushMatrix();
    glTranslatef(xPos, yBase, 0.61f);
    glScalef(0.08f, 0.35f, 0.04f);
    solidBox(1.0f, 1.0f, 1.0f);
    glPopMatrix();
}

void drawWardrobe()
{
    const float W = 2.4f;   // rộng
    const float H = 2.4f;   // cao
    const float D = 0.6f;   // sâu
    const float baseH = 0.12f;

    // MÀU GỖ ÓC CHÓ + BÓNG GỖ
    glColor3f(0.35f, 0.22f, 0.15f);
    GLfloat woodSpec[] = { 0.4f, 0.3f, 0.2f, 1.0f };
    glMaterialfv(GL_FRONT, GL_SPECULAR, woodSpec);
    glMaterialf(GL_FRONT, GL_SHININESS, 20.0f);

    // Thân tủ + đế
    glPushMatrix();
    glTranslatef(0.0f, H * 0.5f + baseH * 0.5f, 0.0f);
    glScalef(W, H + baseH, D);
    solidBox(1.0f, 1.0f, 1.0f);
    glPopMatrix();

    // 2 cánh cửa
    float doorW = (W * 0.5f) - 0.01f;
    float doorX1 = -W * 0.25f;
    float doorX2 = W * 0.25f;

    // Cánh trái
    glPushMatrix();
    glTranslatef(doorX1, H * 0.5f + baseH, D * 0.5f + 0.01f);
    glScalef(doorW, H, 0.06f);
    solidBox(1.0f, 1.0f, 1.0f);
    glPopMatrix();
    drawRecessedHandle(doorX1, H * 0.5f + baseH);

    // Cánh phải
    glPushMatrix();
    glTranslatef(doorX2, H * 0.5f + baseH, D * 0.5f + 0.01f);
    glScalef(doorW, H, 0.06f);
    solidBox(1.0f, 1.0f, 1.0f);
    glPopMatrix();
    drawRecessedHandle(doorX2, H * 0.5f + baseH);
}
