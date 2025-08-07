#include "Definition.h"

#define PI 3.14159
// hàm tô màu cho chất liệu của vật thể
void toMau(GLfloat ambient[], GLfloat diffuse[], GLfloat specular[], GLfloat shininess, GLfloat lowAmbient[]) {
    glMaterialfv(GL_FRONT, GL_AMBIENT, ambient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, diffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, specular);
    glMaterialf(GL_FRONT, GL_SHININESS, shininess);
    glMaterialfv(GL_LIGHT0, GL_AMBIENT, lowAmbient);
}

// ham tai su dung
// ham ve duong tron fill mau
void DrawCircle(float cx, float cy, float r, int num_segments, float cphx, float cphy, float cphz) {
    glBegin(GL_POLYGON);
    glNormal3f(cphx, cphy, cphz);
    for (int ii = 0; ii < num_segments; ii++) {
        float theta = 2.0f * 3.1415926f * float(ii) / float(num_segments);
        float x = r * cosf(theta);
        float y = r * sinf(theta);
        glVertex2f(x + cx, y + cy);
    }
    glEnd();
}

////////////////
// ham tai su dung
// vẽ hình chữ nhật 
// h: độ rộng theo trục x
// w: chiều cao y
// size : tăng nhanh kích thước trục x
void cubefill(float h, float w, float size) {
    glBegin(GL_QUADS);
    // x
    glNormal3f(0, 0, 1.0);
    glVertex3f(-1.0 * h * size, 0.0, 1.0 * h);
    glVertex3f(1.0 * h * size, 0.0, 1.0 * h);
    glVertex3f(1.0 * h * size, 1.0 * w, 1.0 * h);
    glVertex3f(-1.0 * h * size, 1.0 * w, 1.0 * h);
    // duoi
    glNormal3f(0, 0, -1.0);
    glVertex3f(-1.0 * h * size, 0.0, -1.0 * h);
    glVertex3f(1.0 * h * size, 0.0, -1.0 * h);
    glVertex3f(1.0 * h * size, 1.0 * w, -1.0 * h);
    glVertex3f(-1.0 * h * size, 1.0 * w, -1.0 * h);
    // y
    glNormal3f(-1.0, 0.0, 0);
    glVertex3f(-1.0 * h * size, 0.0, -1.0 * h);
    glVertex3f(-1.0 * h * size, 1.0 * w, -1.0 * h);
    glVertex3f(-1.0 * h * size, 1.0 * w, 1.0 * h);
    glVertex3f(-1.0 * h * size, 0.0, 1.0 * h);
    //mat phai yz
    glNormal3f(1.0, 0.0, 0);
    glVertex3f(1.0 * h * size, 0.0, 1.0 * h);
    glVertex3f(1.0 * h * size, 0.0, -1.0 * h);
    glVertex3f(1.0 * h * size, 1.0 * w, -1.0 * h);
    glVertex3f(1.0 * h * size, 1.0 * w, 1.0 * h);
    // z
    glNormal3f(0, -1.0, 0.0);
    glVertex3f(1.0 * h * size, 0.0, 1.0 * h);
    glVertex3f(1.0 * h * size, 0.0, -1.0 * h);
    glVertex3f(-1.0 * h * size, 0.0, -1.0 * h);
    glVertex3f(-1.0 * h * size, 0.0, 1.0 * h);
    // mat tren zx
    glNormal3f(0, 1.0, 0.0);
    glVertex3f(1.0 * h * size, 1.0 * w, 1.0 * h);
    glVertex3f(1.0 * h * size, 1.0 * w, -1.0 * h);
    glVertex3f(-1.0 * h * size, 1.0 * w, -1.0 * h);
    glVertex3f(-1.0 * h * size, 1.0 * w, 1.0 * h);
    glEnd();
}

void drawShowroom(GLint texTuong) {
    // Thiết lập vật liệu chung cho tường

    GLfloat mat_ambient[] = { 0.3f, 0.3f, 0.3f, 1.0f };
    GLfloat mat_diffuse[] = { 0.6f, 0.6f, 0.6f, 1.0f };
    GLfloat mat_specular[] = { 0.3f, 0.3f, 0.3f, 1.0f };
    GLfloat shininess = 16.0f;

    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, mat_ambient);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, mat_diffuse);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, mat_specular);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, shininess);


    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texTuong);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    // --- Tường sau ---
    glBegin(GL_QUADS);
    glNormal3f(1.0f, 0.0f, 0.0f); // pháp tuyến hướng vào phòng
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-180.0f, 0, 180.0f);
    glTexCoord2f(30.0f, 0.0f); glVertex3f(-180.0f, 0, -180.0f);
    glTexCoord2f(30.0f, 30.0f); glVertex3f(-180.0f, 170.0f, -180.0f);
    glTexCoord2f(0.0f, 30.0f); glVertex3f(-180.0f, 170.0f, 180.0f);
    glEnd();
    // --- Tường trái ---
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glTexCoord2f(0.0f, 0.0f);  glVertex3f(-180.0f, 0, -180.0f);
    glTexCoord2f(30.0f, 0.0f); glVertex3f(180.0f, 0, -180.0f);
    glTexCoord2f(30.0f, 30.0f); glVertex3f(180.0f, 170.0f, -180.0f);
    glTexCoord2f(0.0f, 30.0f); glVertex3f(-180.0f, 170.0f, -180.0f);
    glEnd();
    // --- Tường phải ---
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, -1.0f);
    glTexCoord2f(0.0f, 0.0f);  glVertex3f(180.0f, 0, 180.0f);
    glTexCoord2f(30.0f, 0.0f); glVertex3f(-180.0f, 0, 180.0f);
    glTexCoord2f(30.0f, 30.0f); glVertex3f(-180.0f, 170.0f, 180.0f);
    glTexCoord2f(0.0f, 30.0f); glVertex3f(180.0f, 170.0f, 180.0f);
    glEnd();
    // --- Tường trước ---
    glBegin(GL_QUADS);
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(180.0f, 0, -180.0f);
    glTexCoord2f(30.0f, 0.0f); glVertex3f(180.0f, 0, 180.0f);
    glTexCoord2f(30.0f, 30.0f); glVertex3f(180.0f, 170.0f, 180.0f);
    glTexCoord2f(0.0f, 30.0f); glVertex3f(180.0f, 170.0f, -180.0f);
    glEnd();
    // --- Trần ---
    glBegin(GL_QUADS);
    glNormal3f(0.0f, -1.0f, 0.0f); // hướng xuống sàn
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-180.0f, 170.0f, -180.0f);
    glTexCoord2f(30.0f, 0.0f); glVertex3f(-180.0f, 170.0f, 180.0f);
    glTexCoord2f(30.0f, 30.0f); glVertex3f(180.0f, 170.0f, 180.0f);
    glTexCoord2f(0.0f, 30.0f); glVertex3f(180.0f, 170.0f, -180.0f);
    glEnd();

    glDisable(GL_TEXTURE_2D);
}

////ro bot
static GLfloat time2 = 0.0;
void daurobot()
{
    glPushMatrix();
    glPushMatrix();
    glTranslatef(0, 0.4, 0);
    glScalef(0.7, 0.9, 1.1);
    glutSolidCube(3);
    glPopMatrix();
    glPushMatrix();
    glTranslatef(1.0, 0.5, -1);
    //mat
    glRotatef(90, 0, 1, 0);
    GLUquadricObj* quadratic_obj;
    quadratic_obj = gluNewQuadric();
    gluCylinder(quadratic_obj, 0.4, 0.4, 0.2, 64, 64);

    glTranslatef(0, 0, 0.2);

    toMau(qaWhite, qaWhite, qaWhite, 128.0, qaLowAmbient);
    DrawCircle(0, 0, 0.4, 32, 0, 0, 1.0);
    glTranslatef(0, 0, 0.01);
    toMau(qaBlack, qaBlack, qaWhite, 128.0, qaLowAmbient);
    DrawCircle(0, 0, 0.3, 32, 0, 0, 1.0);
    //tai
    toMau(qaGrey, qaGrey, qaGrey, 128.0, qaLowAmbient);
    glTranslatef(-2, 0, -0.2);
    gluCylinder(quadratic_obj, 0.4, 0.4, 0.2, 64, 64);
    glTranslatef(0, 0, 0.2);
    toMau(qaWhite, qaWhite, qaWhite, 128.0, qaLowAmbient);
    DrawCircle(0, 0, 0.4, 32, 0, 0, 1.0);
    glTranslatef(0, 0, 0.01);
    toMau(qaBlack, qaBlack, qaWhite, 128.0, qaLowAmbient);
    DrawCircle(0, 0, 0.3, 32, 0, 0, 1.0);
    toMau(qaGrey, qaGrey, qaGrey, 128.0, qaLowAmbient);
    glTranslatef(-1, 0, -1);
    glRotatef(90, 0, 1, 0);
    gluCylinder(quadratic_obj, 0.4, 0.4, 4, 64, 64);
    toMau(qaRed, qaRed, qaWhite, 128.0, qaLowAmbient);

    glRotatef(180, 1, 0, 0);
    DrawCircle(0, 0, 0.4, 32, 0, 0, 1.0);
    glTranslatef(0, 0, -4);
    glRotatef(180, 1, 0, 0);
    DrawCircle(0, 0, 0.4, 32, 0, 0, 1.0);
    glTranslatef(0, 0, -2);
    glRotatef(-90, 1, 0, 0);


    //mieng
    glTranslatef(-0.8, 0, -3.5);
    glutSolidSphere(0.4, 64, 64);
    glPopMatrix();
    glPopMatrix();
    //co
    glPushMatrix();
    glRotated(-90, 1, 0, 0);
    glTranslatef(0, 0, -1);
    glScalef(1, 1.5, 0.4);
    glutSolidCube(1);
    glTranslatef(0, 0, -1);
    glScalef(1, 1.2, 1);
    glutSolidCube(1);
    glPopMatrix();
    time2 = time2 + 1;
    if (time2 > 20)
    {
        time2 = 0;
    }
}
void thanrobot(GLfloat nachphai, GLfloat tayphai, GLfloat khuyphai, GLfloat nachtrai, GLfloat taytrai, GLfloat khuytrai, int isShadow, unsigned int texAo)
{
    //than 
    GLUquadricObj* quadratic_obj;
    quadratic_obj = gluNewQuadric();
    toMau(qaBlack, qaBlack, qaWhite, 128.0, qaLowAmbient);
    glRotatef(90, -1.0, 0.0, 0.0);
    glPushMatrix();
    glTranslatef(0, 0, -1.6);
    glPopMatrix();
    glTranslatef(0, 0, -7.5);
    glPushMatrix();
    glTranslatef(0, 0, 2.5);
    glScalef(0.8, 1.2, 1.75);
    toMau(qaWhite, qaWhite, qaWhite, 128.0, qaLowAmbient);
    if (isShadow == 0 && texAo != 0) {
        glEnable(GL_TEXTURE_2D);
        glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
        glBindTexture(GL_TEXTURE_2D, texAo);
    }
    else {
        toMau(qaGrey, qaWhite, qaWhite, 128.0, qaLowAmbient);
    }
    glBegin(GL_QUADS);
    // Mặt trước
    glNormal3f(0.0, 0.0, 1.0);
    glTexCoord2f(0.0, 0.0); glVertex3f(-1.8, -2, 2); // Góc dưới trái
    glTexCoord2f(1.0, 0.0); glVertex3f(1.8, -2, 2);  // Góc dưới phải
    glTexCoord2f(1.0, 1.0); glVertex3f(1.8, 2, 2);   // Góc trên phải
    glTexCoord2f(0.0, 1.0); glVertex3f(-1.8, 2, 2);  // Góc trên trái
    // Mặt sau
    glNormal3f(0.0, 0.0, -1.0);
    glTexCoord2f(0.0, 0.0); glVertex3f(-1.8, -2, -2);
    glTexCoord2f(1.0, 0.0); glVertex3f(1.8, -2, -2);
    glTexCoord2f(1.0, 1.0); glVertex3f(1.8, 2, -2);
    glTexCoord2f(0.0, 1.0); glVertex3f(-1.8, 2, -2);
    // Mặt trái
    glNormal3f(-1.0, 0.0, 0.0);
    glTexCoord2f(0.0, 0.0); glVertex3f(-1.8, -2, -2);
    glTexCoord2f(1.0, 0.0); glVertex3f(-1.8, -2, 2);
    glTexCoord2f(1.0, 1.0); glVertex3f(-1.8, 2, 2);
    glTexCoord2f(0.0, 1.0); glVertex3f(-1.8, 2, -2);
    // Mặt phải
    glNormal3f(1.0, 0.0, 0.0);
    glTexCoord2f(0.0, 0.0); glVertex3f(1.8, -2, 2);
    glTexCoord2f(1.0, 0.0); glVertex3f(1.8, -2, -2);
    glTexCoord2f(1.0, 1.0); glVertex3f(1.8, 2, -2);
    glTexCoord2f(0.0, 1.0); glVertex3f(1.8, 2, 2);
    // Mặt trên
    glNormal3f(0.0, 1.0, 0.0);
    glTexCoord2f(0.0, 0.0); glVertex3f(-1.8, 2, 2);
    glTexCoord2f(1.0, 0.0); glVertex3f(1.8, 2, 2);
    glTexCoord2f(1.0, 1.0); glVertex3f(1.8, 2, -2);
    glTexCoord2f(0.0, 1.0); glVertex3f(-1.8, 2, -2);
    // Mặt dưới
    glNormal3f(0.0, -1.0, 0.0);
    glTexCoord2f(0.0, 0.0); glVertex3f(-1.8, -2, -2);
    glTexCoord2f(1.0, 0.0); glVertex3f(1.8, -2, -2);
    glTexCoord2f(1.0, 1.0); glVertex3f(1.8, -2, 2);
    glTexCoord2f(0.0, 1.0); glVertex3f(-1.8, -2, 2);
    glEnd();
    if (isShadow == 0 && texAo != 0) {
        glDisable(GL_TEXTURE_2D);
    }
    glPopMatrix();

    //canh tay phai
    glPushMatrix();
    glTranslatef(0.5, 3, 4.5);
    //đẩy cánh tay về trước sau 
    glRotatef(-nachphai, -1.0, -1.0, -1.0);
    glRotatef(-nachphai, -1.0, 0.0, -1.0);
    glutSolidSphere(1, 64, 64);


    gluCylinder(quadratic_obj, 1, 0.8, 4, 64, 64);
    glTranslatef(0, 0, 4);
    glutSolidSphere(0.8, 64, 64);
    //nâng tay cao thấp 
    glRotatef(tayphai, -1.0, 0.0, 1.0);
    //di chuyển bản tay sang phải trái 
    glRotatef(khuyphai, 0.0, 1.0, 0.0);

    gluCylinder(quadratic_obj, 0.8, 0.6, 5, 64, 64);
    glTranslatef(0, -0.2, 5.3);
    glutSolidSphere(0.8, 64, 64);
    glTranslatef(0, -3.5, -6.8);

    glPopMatrix();
    //canh tay trai
    glPushMatrix();
    glTranslatef(0.5, -3, 4.5);
    //đẩy cánh tay về trước sau 
    glRotatef(-nachtrai, -1.0, 1.0, -0.2);
    //canh tay cao thap
    glRotatef(-nachtrai, -1.5, -1.2, 1.4);
    glutSolidSphere(1, 64, 64);

    gluCylinder(quadratic_obj, 1, 0.8, 4, 64, 64);
    glTranslatef(0, 0, 4);
    glutSolidSphere(0.8, 64, 64);
    //di chuyển bản tay sang phải trái 
    glRotatef(taytrai, 1.0, 1.0, 0.0);

    //nâng tay cao thấp 
    glRotatef(-khuytrai, 1.0, 0.0, 1.0);

    gluCylinder(quadratic_obj, 0.8, 0.6, 5, 64, 64);
    glTranslatef(0, -0.2, 5.2);
    glutSolidSphere(0.8, 64, 64);
    glTranslatef(0, -3.5, -6.8);

    glPopMatrix();

    //chan tu cho nay
    glPushMatrix();
    glScalef(0.9, 1, 0.8);

    //chan phai
    glPushMatrix();
    toMau(qaBlack, qaBlack, qaWhite, 128.0, qaLowAmbient);
    glTranslatef(0.5, 3, 0);
    glutSolidSphere(1.3, 64, 64);
    glRotatef(120, 0.0, 1.0, 0.2);
    gluCylinder(quadratic_obj, 1.3, 1.1, 4, 64, 64);
    glTranslatef(0, 0, 4);
    glutSolidSphere(1.1, 64, 64);
    glRotatef(90, 0.3, 1.0, -0.2);
    gluCylinder(quadratic_obj, 1.1, 0.8, 5, 64, 64);
    glTranslatef(-0.5, 0, 5);
    glScalef(1.5, 1, 0.5);
    glutSolidSphere(1.1, 64, 64);
    glPopMatrix();
    //chan trai
    glPushMatrix();
    toMau(qaBlack, qaBlack, qaWhite, 128.0, qaLowAmbient);
    glTranslatef(0.5, -3, 0);
    glutSolidSphere(1.3, 64, 64);
    glRotatef(120, 0.0, 1.0, -0.2);
    gluCylinder(quadratic_obj, 1.3, 1.1, 4, 64, 64);
    glTranslatef(0, 0, 4);
    glutSolidSphere(1.1, 64, 64);
    glRotatef(90, -0.3, 1.0, 0.2);
    gluCylinder(quadratic_obj, 1.1, 0.8, 5, 64, 64);
    glTranslatef(-0.5, 0, 5);
    glScalef(1.5, 1, 0.5);
    glutSolidSphere(1.1, 64, 64);
    glPopMatrix();
    //thanh de chan
    glRotatef(90, 1, 0, 0);
    glPushMatrix();
    glTranslatef(3, -7.3, -4.5);
    gluCylinder(quadratic_obj, 0.35, 0.35, 9, 64, 64);
    glTranslatef(0, 0, 9);
    DrawCircle(0, 0, 0.35, 64, 0, 0, 1.0);
    glutSolidTorus(0.2, 0.35, 32, 32);
    glTranslatef(0, 0, -9);
    DrawCircle(0, 0, 0.35, 64, 0, 0, 1.0);
    glutSolidTorus(0.2, 0.35, 32, 32);
    glPopMatrix();
    glPopMatrix();
    glPopMatrix();

}

void thanrobot2(GLfloat nachphai, GLfloat tayphai, GLfloat khuyphai, GLfloat nachtrai, GLfloat taytrai, GLfloat khuytrai, GLfloat legAngle, int isShadow, unsigned int texAo2) {
    glPushAttrib(GL_LIGHTING_BIT | GL_TEXTURE_BIT);
    if (isShadow) {
        toMau(qaBlack, qaBlack, qaBlack, 0.0, qaBlack);
        glColor3f(0.0, 0.0, 0.0);
        glDisable(GL_LIGHTING);
    }

    GLUquadricObj* quadObj = gluNewQuadric();
    gluQuadricNormals(quadObj, GLU_SMOOTH);
    gluQuadricTexture(quadObj, GL_TRUE);
    glRotatef(90, -1.0f, 0.0f, 0.0f);
    glTranslatef(0, 0, -7.5f);

    glPushMatrix();
    if (!isShadow) {
        toMau(qaWhite, qaWhite, qaWhite, 128.0, qaLowAmbient);
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, texAo2);
        glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
        glColor3f(1, 1, 1);
    }
    glTranslatef(0, 0, 2.5f);
    glScalef(0.8f, 1.2f, 1.75f);
    gluSphere(quadObj, 2.4, 16, 16);
    if (!isShadow) {
        glDisable(GL_TEXTURE_2D);
    }
    glPopMatrix();

    // Cánh tay phải
    glPushMatrix();
    if (!isShadow) {
        toMau(qaWhite, qaWhite, qaWhite, 128.0, qaLowAmbient);
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, texAo2);
    }
    glTranslatef(0.5, 3, 4.5);
    glRotatef(-nachphai, -1.0, -1.0, -1.0);
    glRotatef(-nachphai, -1.0, 0.0, -1.0);
    glutSolidSphere(1, 16, 16);
    gluCylinder(quadObj, 1, 0.8, 4, 16, 16);
    glTranslatef(0, 0, 4);
    glutSolidSphere(0.8, 16, 16);
    glRotatef(tayphai, -1.0, 0.0, 1.0);
    glRotatef(khuyphai, 0.0, 1.0, 0.0);
    gluCylinder(quadObj, 0.8, 0.6, 5, 16, 16);
    glTranslatef(0, -0.2, 5.3);
    glutSolidSphere(0.8, 16, 16);
    glTranslatef(0, -3.5, -6.8);
    if (!isShadow) {
        glDisable(GL_TEXTURE_2D);
    }
    glPopMatrix();

    // Cánh tay trái
    glPushMatrix();
    if (!isShadow) {
        toMau(qaWhite, qaWhite, qaWhite, 128.0, qaLowAmbient);
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, texAo2);
    }
    glTranslatef(0.5, -3, 4.5);
    glRotatef(-nachtrai, -1.0, 1.0, -0.2);
    glRotatef(-nachtrai, -1.5, -1.2, 1.4);
    glutSolidSphere(1, 16, 16);
    gluCylinder(quadObj, 1, 0.8, 4, 16, 16);
    glTranslatef(0, 0, 4);
    glutSolidSphere(0.8, 16, 16);
    glRotatef(taytrai, 1.0, 1.0, 0.0);
    glRotatef(-khuytrai, 1.0, 0.0, 1.0);
    gluCylinder(quadObj, 0.8, 0.6, 5, 16, 16);
    glTranslatef(0, -0.2, 5.2);
    glutSolidSphere(0.8, 16, 16);
    glTranslatef(0, -3.5, -6.8);
    if (!isShadow) {
        glDisable(GL_TEXTURE_2D);
    }
    glPopMatrix();

    // Chân
    glPushMatrix();
    glScalef(0.9, 1, 0.8);
    glPushMatrix();
    if (!isShadow) {
        toMau(qaWhite, qaWhite, qaWhite, 128.0, qaLowAmbient);
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, texAo2);
    }
    glTranslatef(0.5, 2, 0);
    if (isRobot2Moving && !isShadow) {
        glRotatef(sinf(robot2_runAnimation) * 45.0f, 0.0, 1.0, 0.0);
    }
    else {
        glRotatef(legAngle, 0.0, 1.0, 0.0);
    }
    glutSolidSphere(1.3, 16, 16);
    glRotatef(170, 0.0, 1.0, 0.1);
    gluCylinder(quadObj, 1.3, 1.1, 4, 16, 16);
    glTranslatef(0, 0, 4);
    glRotatef(25, 0.0, 1.0, 0.1);
    glutSolidSphere(1.1, 16, 16);
    gluCylinder(quadObj, 1.1, 0.8, 5, 16, 16);
    glTranslatef(-0.5, 0, 5);
    glScalef(1.5, 1, 0.5);
    glutSolidSphere(1.1, 16, 16);
    if (!isShadow) {
        glDisable(GL_TEXTURE_2D);
    }
    glPopMatrix();

    // Chân trái
    glPushMatrix();
    if (!isShadow) {
        toMau(qaWhite, qaWhite, qaWhite, 128.0, qaLowAmbient);
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, texAo2);
    }
    glTranslatef(0.5, -2, 0);
    if (isRobot2Moving && !isShadow) {
        glRotatef(-sinf(robot2_runAnimation) * 45.0f, 0.0, 1.0, 0.0);
    }
    else {
        glRotatef(-legAngle, 0.0, 1.0, 0.0);
    }
    glutSolidSphere(1.3, 16, 16);
    glRotatef(170, 0.0, 1.0, -0.1);
    gluCylinder(quadObj, 1.3, 1.1, 4, 16, 16);
    glTranslatef(0, 0, 4);
    glRotatef(25, 0.0, 1.0, 0.1);
    glutSolidSphere(1.1, 16, 16);
    gluCylinder(quadObj, 1.1, 0.8, 5, 16, 16);
    glTranslatef(-0.5, 0, 5);
    glScalef(1.5, 1, 0.5);
    glutSolidSphere(1.1, 16, 16);
    if (!isShadow) {
        glDisable(GL_TEXTURE_2D);
    }
    glPopMatrix();

    gluDeleteQuadric(quadObj);
    glPopMatrix();

    glPopAttrib();
}

void daurobot2(int isShadow, unsigned int texAo2) {
    glPushAttrib(GL_LIGHTING_BIT | GL_TEXTURE_BIT);
    if (isShadow) {
        toMau(qaBlack, qaBlack, qaBlack, 0.0, qaBlack);
        glColor3f(0.0, 0.0, 0.0);
        glDisable(GL_LIGHTING);
    }

    GLUquadricObj* quadObj = gluNewQuadric();
    gluQuadricNormals(quadObj, GLU_SMOOTH);
    gluQuadricTexture(quadObj, GL_TRUE);

    glPushMatrix();
    glTranslatef(0, 0.4, 0);
    if (!isShadow) {
        toMau(qaWhite, qaWhite, qaWhite, 128.0, qaLowAmbient);
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, texAo2);
        glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
        glColor3f(1, 1, 1);
    }
    gluSphere(quadObj, 1.8, 16, 16); // Giảm số đoạn để tối ưu
    if (!isShadow) {
        glDisable(GL_TEXTURE_2D);
    }

    GLUquadricObj* quadratic_obj = gluNewQuadric();
    glPushMatrix();
    glTranslatef(1.0, 0.5, -1);
    glRotatef(90, 0, 1, 0);
    if (!isShadow) {
        toMau(qaWhite, qaWhite, qaWhite, 128.0, qaLowAmbient);
    }
    gluCylinder(quadratic_obj, 0.4, 0.4, 0.2, 16, 16);
    glTranslatef(0, 0, 0.2);
    if (!isShadow) {
        toMau(qaWhite, qaWhite, qaWhite, 128.0, qaLowAmbient);
    }
    DrawCircle(0.5, 0, 0.5, 16, 0, 0, 1.0);
    glTranslatef(0, 0, 0.01);
    if (!isShadow) {
        toMau(qaBlack, qaBlack, qaWhite, 128.0, qaLowAmbient);
    }
    DrawCircle(0.5, 0, 0.4, 16, 0, 0, 1.0);
    // Tai
    if (!isShadow) {
        toMau(qaGrey, qaGrey, qaGrey, 128.0, qaLowAmbient);
    }
    glTranslatef(-2, 0, -0.2);
    gluCylinder(quadratic_obj, 0.4, 0.4, 0.2, 16, 16);
    glTranslatef(0, 0, 0.2);
    if (!isShadow) {
        toMau(qaWhite, qaWhite, qaWhite, 128.0, qaLowAmbient);
    }
    DrawCircle(-0.5, 0, 0.5, 16, 0, 0, 1.0);
    glTranslatef(0, 0, 0.01);
    if (!isShadow) {
        toMau(qaBlack, qaBlack, qaWhite, 128.0, qaLowAmbient);
    }
    DrawCircle(-0.5, 0, 0.4, 16, 0, 0, 1.0);
    if (!isShadow) {
        toMau(qaGrey, qaGrey, qaGrey, 128.0, qaLowAmbient);
    }
    glTranslatef(-1, 0, -1);
    glRotatef(90, 0, 1, 0);
    gluCylinder(quadratic_obj, 0.4, 0.4, 4, 16, 16);
    if (!isShadow) {
        toMau(qaRed, qaRed, qaWhite, 128.0, qaLowAmbient);
    }
    glRotatef(180, 1, 0, 0);
    DrawCircle(0, 0, 0.4, 16, 0, 0, 1.0);
    glTranslatef(0, 0, -4);
    glRotatef(180, 1, 0, 0);
    DrawCircle(0, 0, 0.4, 16, 0, 0, 1.0);
    glTranslatef(0, 0, -2);
    glRotatef(-90, 1, 0, 0);
    gluCylinder(quadratic_obj, 0.4, 0.1, 2.5, 16, 16);
    glTranslatef(0, 0, 2.5);
    glutSolidSphere(0.4, 16, 16);
    if (!isShadow) {
        toMau(qaGrey, qaGrey, qaWhite, 128.0, qaLowAmbient);
    }
    glTranslatef(-0.8, 0, -3.5);
    glutSolidSphere(0.4, 16, 16);
    glPopMatrix();
    gluDeleteQuadric(quadratic_obj);
    gluDeleteQuadric(quadObj);
    glPopMatrix();

    glPopAttrib();
}

void robot(GLfloat nachphai, GLfloat tayphai, GLfloat khuyphai, GLfloat nachtrai, GLfloat taytrai, GLfloat khuytrai, int isShadow, unsigned int texAo)
{
    glPushMatrix();
    daurobot();
    glPopMatrix();

    glPushMatrix();
    thanrobot(nachphai, tayphai, khuyphai, nachtrai, taytrai, khuytrai, isShadow, texAo);
    glPopMatrix();
}

void robot2(GLfloat robot2_nachphai, GLfloat robot2_tayphai, GLfloat robot2_khuyphai, GLfloat robot2_nachtrai, GLfloat robot2_taytrai, GLfloat robot2_khuytrai, GLfloat robot2_legAngle, int isShadow, unsigned int texAo2) {
    glPushAttrib(GL_LIGHTING_BIT | GL_TEXTURE_BIT);
    glPushMatrix();
    if (isRobot2Moving) {
        glRotatef(robot2_angle * 180.0f / PI - 180.0f, 0, 1, 0);
    }
    else {
        glRotatef(robot2_initialAngle, 0, 1, 0);
    }
    glTranslatef(robot2_x, robot2_y + robot2_bodyY, robot2_z);
    daurobot2(isShadow, texAo2);
    thanrobot2(robot2_nachphai, robot2_tayphai, robot2_khuyphai, robot2_nachtrai, robot2_taytrai, robot2_khuytrai, robot2_legAngle, isShadow, texAo2);
    glPopMatrix();
    glPopAttrib();
}

//robot3
void daurobot3(int isShadow) {
    glPushAttrib(GL_LIGHTING_BIT | GL_TEXTURE_BIT);
    if (isShadow) {
        toMau(qaBlack, qaBlack, qaBlack, 0.0, qaBlack);
        glColor3f(0.0, 0.0, 0.0);
        glDisable(GL_LIGHTING);
    }

    glPushMatrix();
    glRotatef(90, 0, 1, 0);
    glTranslatef(0, 0.4, 0);
    if (!isShadow) {
        toMau(qaWhite, qaWhite, qaWhite, 128.0, qaLowAmbient);
    }
    glutSolidSphere(1.5, 16, 16);

    glPushMatrix();
    glTranslatef(-0.6, 0.4, 1.3);
    if (!isShadow) {
        toMau(qaWhite, qaWhite, qaWhite, 128.0, qaLowAmbient);
    }
    glutSolidSphere(0.3, 16, 16);
    glTranslatef(0, 0, 0.2);
    if (!isShadow) {
        toMau(qaBlack, qaBlack, qaBlack, 128.0, qaLowAmbient);
    }
    glutSolidSphere(0.15, 16, 16);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.6, 0.4, 1.3);
    if (!isShadow) {
        toMau(qaWhite, qaWhite, qaWhite, 128.0, qaLowAmbient);
    }
    glutSolidSphere(0.3, 16, 16);
    glTranslatef(0, 0, 0.2);
    if (!isShadow) {
        toMau(qaBlack, qaBlack, qaBlack, 128.0, qaLowAmbient);
    }
    glutSolidSphere(0.15, 16, 16);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0, -0.1, 1.4);
    if (!isShadow) {
        toMau(qaRed, qaRed, qaWhite, 128.0, qaLowAmbient);
    }
    glutSolidCone(0.15, 0.5, 16, 16);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0, -0.6, 1.2);
    glScalef(0.4, 0.2, 0.1);
    if (!isShadow) {
        toMau(qaBlack, qaBlack, qaBlack, 128.0, qaLowAmbient);
    }
    glutSolidSphere(1.0, 16, 16);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(-1.6, 0, 0);
    glRotatef(90, 0, 1, 0);
    GLUquadric* quad = gluNewQuadric();
    gluCylinder(quad, 0.2, 0.2, 0.4, 16, 16);
    gluDeleteQuadric(quad);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(1.6, 0, 0);
    glRotatef(-90, 0, 1, 0);
    quad = gluNewQuadric();
    gluCylinder(quad, 0.2, 0.2, 0.4, 16, 16);
    gluDeleteQuadric(quad);
    glPopMatrix();

    glPopMatrix();

    glPushMatrix();
    glRotated(-90, 1, 0, 0);
    glTranslatef(0, 0, -1);
    glScalef(1, 1.5, 0.4);
    if (!isShadow) {
        toMau(qaWhite, qaWhite, qaWhite, 128.0, qaLowAmbient);
    }
    glutSolidCube(1);
    glTranslatef(0, 0, -1);
    glScalef(1, 1.2, 1);
    glutSolidCube(1);
    glPopMatrix();

    glPopAttrib();
}

void thanrobot3(GLfloat nachphai, GLfloat tayphai, GLfloat khuyphai, GLfloat nachtrai, GLfloat taytrai, GLfloat khuytrai, int isShadow, unsigned int texAo3) {
    glPushAttrib(GL_LIGHTING_BIT | GL_TEXTURE_BIT);
    if (isShadow) {
        toMau(qaBlack, qaBlack, qaBlack, 0.0, qaBlack);
        glColor3f(0.0, 0.0, 0.0);
        glDisable(GL_LIGHTING);
    }

    GLUquadricObj* quadratic_obj = gluNewQuadric();
    gluQuadricNormals(quadratic_obj, GLU_SMOOTH);
    gluQuadricTexture(quadratic_obj, GL_TRUE);
    glRotatef(90, -1.0, 0.0, 0.0);
    glTranslatef(0, 0, -7.5);

    GLUquadric* quad = gluNewQuadric();
    glPushMatrix();
    glTranslatef(0, 0, -1.0);
    glRotatef(-90, 0, 0, 1);
    glScalef(1.0, 0.8, 1.7);
    if (!isShadow) {
        toMau(qaTeal, qaTeal, qaWhite, 128.0, qaLowAmbient);
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, texAo3);
    }
    gluDisk(quad, 0.0, 2.5, 16, 1);
    gluCylinder(quad, 2.5, 2.5, 4.0, 16, 10);
    glTranslatef(0.0, 0.0, 4.0);
    gluDisk(quad, 0.0, 2.5, 16, 1);
    if (!isShadow) {
        glDisable(GL_TEXTURE_2D);
    }
    glPopMatrix();

    glPushMatrix();
    if (!isShadow) {
        toMau(qaWhite, qaWhite, qaWhite, 128.0, qaLowAmbient);
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, texAo3);
    }
    glTranslatef(0.5, 3, 4.5);
    glRotatef(-110, -1.0, -1.0, -1.0);
    glRotatef(-110, -1.0, 0.0, -1.0);
    glutSolidSphere(1, 16, 16);
    gluCylinder(quadratic_obj, 1, 0.8, 4, 16, 16);
    glTranslatef(0, 0, 4);
    glutSolidSphere(0.8, 16, 16);
    glRotatef(50, -3.0, 0.0, -0.0);
    gluCylinder(quadratic_obj, 0.8, 0.6, 5, 16, 16);
    glTranslatef(0, -0.2, 5.3);
    glutSolidSphere(0.8, 16, 16);
    glTranslatef(0, -3.5, -6.8);
    if (!isShadow) {
        glDisable(GL_TEXTURE_2D);
    }
    glPopMatrix();

    glPushMatrix();
    if (!isShadow) {
        toMau(qaWhite, qaWhite, qaWhite, 128.0, qaLowAmbient);
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, texAo3);
    }
    glTranslatef(0.5, -3, 4.5);
    glRotatef(-100, -1.0, 1.0, -0.2);
    glRotatef(-100, -1.5, -1.2, 1.4);
    glutSolidSphere(1, 16, 16);
    gluCylinder(quadratic_obj, 1, 0.8, 4, 16, 16);
    glTranslatef(0, 0, 4);
    glutSolidSphere(0.8, 16, 16);
    glRotatef(75, 1.0, 1.5, 0.0);
    gluCylinder(quadratic_obj, 0.8, 0.6, 5, 16, 16);
    glTranslatef(0, -0.2, 5.2);
    glutSolidSphere(0.8, 16, 16);
    glTranslatef(0, -3.5, -6.8);
    if (!isShadow) {
        glDisable(GL_TEXTURE_2D);
    }
    glPopMatrix();

    glPushMatrix();
    glScalef(0.9, 1, 0.8);
    glPushMatrix();
    if (!isShadow) {
        toMau(qaBrown, qaBlack, qaWhite, 128.0, qaLowAmbient);
    }
    glTranslatef(0.5, 3, 0);
    glutSolidSphere(1.3, 16, 16);
    glRotatef(120, 0.0, 1.0, 0.2);
    gluCylinder(quadratic_obj, 1.3, 1.1, 4, 16, 16);
    glTranslatef(0, 0, 4);
    glutSolidSphere(1.1, 16, 16);
    glRotatef(90, 0.3, 1.0, -0.2);
    gluCylinder(quadratic_obj, 1.1, 0.8, 5, 16, 16);
    glTranslatef(-0.5, 0, 5);
    glScalef(1.5, 1, 0.5);
    glutSolidSphere(1.1, 16, 16);
    glPopMatrix();

    glPushMatrix();
    if (!isShadow) {
        toMau(qaBrown, qaBlack, qaWhite, 128.0, qaLowAmbient);
    }
    glTranslatef(0.5, -3, 0);
    glutSolidSphere(1.3, 16, 16);
    glRotatef(120, 0.0, 1.0, -0.2);
    gluCylinder(quadratic_obj, 1.3, 1.1, 4, 16, 16);
    glTranslatef(0, 0, 4);
    glutSolidSphere(1.1, 16, 16);
    glRotatef(90, -0.3, 1.0, 0.2);
    gluCylinder(quadratic_obj, 1.1, 0.8, 5, 16, 16);
    glTranslatef(-0.5, 0, 5);
    glScalef(1.5, 1, 0.5);
    glutSolidSphere(1.1, 16, 16);
    glPopMatrix();

    glRotatef(90, 1, 0, 0);
    glPushMatrix();
    if (!isShadow) {
        toMau(qaGrey, qaGrey, qaWhite, 128.0, qaLowAmbient);
    }
    glTranslatef(3, -7.3, -4.5);
    gluCylinder(quadratic_obj, 0.35, 0.35, 9, 16, 16);
    glTranslatef(0, 0, 9);
    DrawCircle(0, 0, 0.35, 16, 0, 0, 1.0);
    glutSolidTorus(0.2, 0.35, 16, 16);
    glTranslatef(0, 0, -9);
    DrawCircle(0, 0, 0.35, 16, 0, 0, 1.0);
    glutSolidTorus(0.2, 0.35, 16, 16);
    glPopMatrix();

    glPopMatrix();

    gluDeleteQuadric(quad);
    gluDeleteQuadric(quadratic_obj);
    glPopAttrib();
}

void robot3(GLfloat nachphai, GLfloat tayphai, GLfloat khuyphai, GLfloat nachtrai, GLfloat taytrai, GLfloat khuytrai, int isShadow, unsigned int texAo3) {
    glPushAttrib(GL_LIGHTING_BIT | GL_TEXTURE_BIT);
    glPushMatrix();
    daurobot3(isShadow);
    glPopMatrix();

    glPushMatrix();
    thanrobot3(nachphai, tayphai, khuyphai, nachtrai, taytrai, khuytrai, isShadow, texAo3);
    glPopMatrix();
    glPopAttrib();
}

//cối xay gió
void drawWindmill(int isShadow) {
    glPushAttrib(GL_LIGHTING_BIT | GL_TEXTURE_BIT);
    if (isShadow) {
        toMau(qaBlack, qaBlack, qaBlack, 0.0, qaBlack);
        glColor3f(0.0, 0.0, 0.0);
        glDisable(GL_LIGHTING);
    }

    GLUquadricObj* quadratic_obj = gluNewQuadric();
    glPushMatrix();
    glTranslatef(70.0, 0.0, -70.0);

    // Thân nhà
    if (!isShadow) {
        toMau(qaGrey, qaGrey, qaWhite, 128.0, qaLowAmbient);
    }
    glPushMatrix();
    glTranslatef(0, 37.0, 0);
    glScalef(40.0, 74.0, 40.0);
    glutSolidCube(1);
    glPopMatrix();

    // Cửa
    if (!isShadow) {
        toMau(qaBlack, qaBlack, qaWhite, 128.0, qaLowAmbient);
    }
    glPushMatrix();
    glTranslatef(0, 10.0, 20.5);
    glScalef(10.0, 20.0, 0.1);
    glutSolidCube(1);
    glPopMatrix();

    // Mái nhà
    if (!isShadow) {
        toMau(qaRed, qaRed, qaWhite, 128.0, qaLowAmbient);
    }
    glPushMatrix();
    glTranslatef(0, 74.0, 0);
    glRotatef(-90, 1, 0, 0);
    glutSolidCone(35.0, 22.5, 16, 16);
    glPopMatrix();

    // Cánh quạt
    if (!isShadow) {
        toMau(qaWhite, qaWhite, qaWhite, 128.0, qaLowAmbient);
    }
    glPushMatrix();
    glTranslatef(0, 48.0, 21.0);
    glRotatef(windmill_rotation, 0, 0, 1);
    glPushMatrix();
    glTranslatef(0, 0, 0.1);
    glScalef(50.0, 7.5, 1.5);
    glutSolidCube(1);
    glPopMatrix();
    glPushMatrix();
    glRotatef(90, 0, 0, 1);
    glTranslatef(0, 0, 0.1);
    glScalef(50.0, 7.5, 1.5);
    glutSolidCube(1);
    glPopMatrix();
    glPushMatrix();
    glRotatef(180, 0, 0, 1);
    glTranslatef(0, 0, 0.1);
    glScalef(50.0, 7.5, 1.5);
    glutSolidCube(1);
    glPopMatrix();
    glPushMatrix();
    glRotatef(270, 0, 0, 1);
    glTranslatef(0, 0, 0.1);
    glScalef(50.0, 7.5, 1.5);
    glutSolidCube(1);
    glPopMatrix();
    glPopMatrix();

    gluDeleteQuadric(quadratic_obj);
    glPopMatrix();

    glPopAttrib();
}

//Cây
void drawTree() {
    glPushMatrix();
    glScalef(40.0f, 40.0f, 40.0f);

    // === 1) Thân cây ===
    static GLfloat ambTree[] = { 0.3f, 0.15f, 0.05f, 1.0f };
    static GLfloat diffTree[] = { 0.6f, 0.30f, 0.10f, 1.0f };
    static GLfloat specTree[] = { 0.2f, 0.10f, 0.05f, 1.0f };
    static GLfloat lowAmbTree[] = { 0.1f, 0.10f, 0.10f, 1.0f };
    toMau(ambTree, diffTree, specTree, 32.0f, lowAmbTree);

    GLUquadric* quad = gluNewQuadric();
    glPushMatrix();
    glRotatef(-90, 1, 0, 0);
    gluCylinder(quad, 0.2, 0.2, 2, 16, 4);
    glPopMatrix();

    // === 2) Tán lá cấp 1 ===
    static GLfloat ambLeaf1[] = { 0.0f, 0.4f, 0.0f, 1.0f };
    static GLfloat diffLeaf1[] = { 0.0f, 0.6f, 0.0f, 1.0f };
    static GLfloat specLeaf1[] = { 0.3f, 0.30f, 0.30f,1.0f };
    static GLfloat lowAmbLeaf1[] = { 0.05f,0.05f,0.05f,1.0f };
    toMau(ambLeaf1, diffLeaf1, specLeaf1, 64.0f, lowAmbLeaf1);

    glPushMatrix();
    glTranslatef(0, 2, 0);
    glRotatef(-90, 1, 0, 0);
    glutSolidCone(0.8, 1.5, 16, 8);
    glPopMatrix();

    // === 3) Tán lá cấp 2 ===
    glPushMatrix();
    glTranslatef(0, 1.6f, 0);
    glRotatef(-90, 1, 0, 0);
    glutSolidCone(0.6, 1.2, 16, 8);
    glPopMatrix();

    gluDeleteQuadric(quad);

    glPopMatrix(); //
}

////
// hàm vẽ mặt sàn
void draw_ground(GLint texSan)
{
    GLfloat floor_ambient[] = { 0.1f, 0.1f, 0.1f, 1.0f };
    GLfloat floor_diffuse[] = { 0.4f, 0.4f, 0.4f, 1.0f };
    GLfloat floor_specular[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    GLfloat shininess = 100.0f;

    glMaterialfv(GL_FRONT, GL_AMBIENT, floor_ambient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, floor_diffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, floor_specular);
    glMaterialf(GL_FRONT, GL_SHININESS, shininess);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texSan);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glNormal3f(0.0f, 1.0f, 0.0f);

    glBegin(GL_QUADS);
    // mapping ảnh lên không gian 2 chiều
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-180.0f, 0.01f, 180.0f);
    glTexCoord2f(100.0f, 0.0f); glVertex3f(-180.0f, 0.01f, -180.0f);
    glTexCoord2f(100.0f, 100.0f); glVertex3f(180.0f, 0.01f, -180.0f);
    glTexCoord2f(0.0f, 100.0f); glVertex3f(180.0f, 0.01f, 180.0f);
    glEnd();

    glDisable(GL_TEXTURE_2D);
    glTranslatef(0.0, -2, 0.0);
    glTranslatef(0.0, 2, 0.0);
}
