// long_sofa_3seats.cpp
// Compile Windows: g++ long_sofa.cpp -o sofa -lfreeglut -lopengl32 -lglu32
// Compile Linux:   g++ long_sofa.cpp -o sofa -lglut -lGL -lGLU

#include <GL/freeglut.h>

static void box(float w, float h, float d)
{
    float hw = w * 0.5f, hh = h * 0.5f, hd = d * 0.5f;
    glBegin(GL_QUADS);
    glNormal3f(0, 0, 1);  glVertex3f(-hw, -hh, hd); glVertex3f(hw, -hh, hd); glVertex3f(hw, hh, hd); glVertex3f(-hw, hh, hd);
    glNormal3f(0, 0, -1); glVertex3f(-hw, -hh, -hd); glVertex3f(-hw, hh, -hd); glVertex3f(hw, hh, -hd); glVertex3f(hw, -hh, -hd);
    glNormal3f(0, 1, 0);  glVertex3f(-hw, hh, -hd); glVertex3f(-hw, hh, hd); glVertex3f(hw, hh, hd); glVertex3f(hw, hh, -hd);
    glNormal3f(0, -1, 0); glVertex3f(-hw, -hh, -hd); glVertex3f(hw, -hh, -hd); glVertex3f(hw, -hh, hd); glVertex3f(-hw, -hh, hd);
    glNormal3f(1, 0, 0);  glVertex3f(hw, -hh, -hd); glVertex3f(hw, -hh, hd); glVertex3f(hw, hh, hd); glVertex3f(hw, hh, -hd);
    glNormal3f(-1, 0, 0); glVertex3f(-hw, -hh, -hd); glVertex3f(-hw, -hh, hd); glVertex3f(-hw, hh, hd); glVertex3f(-hw, hh, -hd);
    glEnd();
}

void drawLongSofa()
{
    // ================= ĐỆM + VẢI XÁM ẤM =================
    glColor3f(0.62f, 0.62f, 0.65f);
    GLfloat fabric[] = { 0.3f,0.3f,0.3f,1.0f };
    glMaterialfv(GL_FRONT, GL_SPECULAR, fabric);
    glMaterialf(GL_FRONT, GL_SHININESS, 12.0f);

    // Đệm ngồi dài (dày, hơi phồng)
    glPushMatrix();
    glTranslatef(0.0f, 0.48f, 0.0f);
    glScalef(2.8f, 0.32f, 1.1f);
    box(1, 1, 1);
    glPopMatrix();

    // Tựa lưng cong nhẹ về sau
    glPushMatrix();
    glTranslatef(0.0f, 1.1f, -0.38f);
    glScalef(2.8f, 1.0f, 0.35f);
    box(1, 1, 1);
    glPopMatrix();

    // Tay vịn trái + phải (thấp, dày)
    glPushMatrix();
    glTranslatef(-1.45f, 0.75f, 0.0f);
    glScalef(0.2f, 0.75f, 1.0f);
    box(1, 1, 1);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(1.45f, 0.75f, 0.0f);
    glScalef(0.2f, 0.75f, 1.0f);
    box(1, 1, 1);
    glPopMatrix();

    // ================= KHUNG + CHÂN GỖ ÓC CHÓ =================
    glColor3f(0.32f, 0.20f, 0.13f);  // gỗ óc chó đậm
    GLfloat wood[] = { 0.6f,0.5f,0.4f,1.0f };
    glMaterialfv(GL_FRONT, GL_SPECULAR, wood);
    glMaterialf(GL_FRONT, GL_SHININESS, 35.0f);

    // 4 chân gỗ (vuông, chắc chắn)
    float legPos[4][2] = { {-1.2f, -0.4f}, {1.2f, -0.4f}, {-1.2f, 0.4f}, {1.2f, 0.4f} };
    for (int i = 0; i < 4; i++) {
        glPushMatrix();
        glTranslatef(legPos[i][0], 0.18f, legPos[i][1]);
        glScalef(0.12f, 0.36f, 0.12f);
        box(1, 1, 1);
        glPopMatrix();
    }

    // Thanh gỗ ngang dưới đệm (tăng độ chắc chắn & đẹp)
    glPushMatrix();
    glTranslatef(0.0f, 0.25f, 0.0f);
    glScalef(3.0f, 0.12f, 1.2f);
    box(1, 1, 1);
    glPopMatrix();
}
