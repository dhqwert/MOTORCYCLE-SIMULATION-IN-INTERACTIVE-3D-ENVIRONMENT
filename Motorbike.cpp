#include "Definition.h"
#include <vector>
#include <cstdlib>
#include <ctime>

extern void toMau(GLfloat ambient[], GLfloat diffuse[], GLfloat specular[], GLfloat shininess, GLfloat lowAmbient[]);
extern void DrawCircle(float cx, float cy, float r, int num_segments, float cphx, float cphy, float cphz);
extern void cubefill(float h, float w, float size);


const GLfloat M_PI = 3.14f;
GLfloat motorAngle = 0.0;



// denxe
// rev là gía trị đệ quy báo hiệu lấy đối xứng qua trục x
void denxe(int rev) {
    glBegin(GL_QUADS);
    glNormal3f(1.0, 0.0, 0);
    glVertex3f(3, 2, 1);
    glVertex3f(3, 2.5, 1);
    glVertex3f(3, 2.5, 0);
    glVertex3f(3, 2, 0);
    glEnd();
    glBegin(GL_QUADS);
    glNormal3f(-0.05, 1.0, 0);
    glVertex3f(2, 2, 2);
    glVertex3f(3, 2.5, 1);
    glVertex3f(3, 2.5, 0);
    glVertex3f(2, 2, 0);
    glEnd();
    glBegin(GL_TRIANGLES);
    glNormal3f(0.5, 0.0, 0.75);
    glVertex3f(3, 2, 1);
    glVertex3f(2, 2, 2);
    glVertex3f(3, 2.5, 1);
    glEnd();
    glBegin(GL_TRIANGLES);
    glNormal3f(0.5, 0.0, 0.75);
    glVertex3f(3, 1.5, 1);
    glVertex3f(3.5, 1, 1.5);
    glVertex3f(2, 0, 2);
    glEnd();
    glBegin(GL_QUADS);
    glNormal3f(0, 0.0, 1.0);
    glVertex3f(3.5, 1, 1.5);
    glVertex3f(2, 0, 2);
    glVertex3f(3.5, -2.25, 1.5);
    glVertex3f(4, -2, 1.5);
    glEnd();
    glBegin(GL_QUADS);
    glNormal3f(-0.05, 0.0, 1.0);
    glVertex3f(3.5, -2.25, 1.5);
    glVertex3f(2, -2, 2);
    glVertex3f(1, 0, 2);
    glVertex3f(2.0, 0, 2.0);
    glEnd();
    glBegin(GL_QUADS);
    glNormal3f(-1, 0.0, 0.0);
    glVertex3f(2, -2, 2);
    glVertex3f(1, 0, 2);
    glVertex3f(1, 0, 0);
    glVertex3f(2, -2, 0);
    glEnd();
    glBegin(GL_QUADS);
    glNormal3f(0, -1.0, 0.0);
    glVertex3f(3.5, -2.25, 1.5);
    glVertex3f(2, -2, 2);
    glVertex3f(2, -2, 0);
    glVertex3f(3.5, -2.25, 0);
    glEnd();
    glBegin(GL_QUADS);
    glNormal3f(0, -1.0, 0.0);
    glVertex3f(4, -2, 1.5);
    glVertex3f(3.5, -2.25, 1.5);
    glVertex3f(3.5, -2.25, 0);
    glVertex3f(4, -2, 0);
    glEnd();
    glBegin(GL_QUADS);
    glNormal3f(0.5, 1.0, 0.0);
    glVertex3f(3, 1.5, 1);
    glVertex3f(3.5, 1, 1.5);
    glVertex3f(3.5, 1, 0);
    glVertex3f(3, 1.5, 0);
    glEnd();

    if (rev == 1) {
        glScalef(1.0, 1.0, -1.0);
        denxe(0);
    }
}

// Hàm vẽ hình oval cho phần bầu ra của động cơ
//w: độ dài của hình oval
//h: bán kinh của tâm mỗi đường tròn
//lengz: chiều dài trục z (ống dài)
//rev: phản chiếu qua trục ox (1 or 0)
// pos xyz tọa độ ban đầu của vật thể
void bauDongCo2(float w, float h, float lengz, int rev, float posx, float posy, float posz) {
    glPushMatrix();
    GLUquadricObj* quadratic_obj;
    quadratic_obj = gluNewQuadric();

    glTranslatef(posx, posy, posz);
    gluCylinder(quadratic_obj, h, h, lengz, 32, 32);

    for (int i = 0; i < w; i++) {
        glTranslatef(0.3, 0, 0);
        gluCylinder(quadratic_obj, h, h, lengz, 32, 32);
        DrawCircle(0, 0, h, 100, 0, 0, 1.0);
    }

    glTranslatef(0, 0, lengz);
    DrawCircle(0, 0, h, 100, 0, 0, 1.0);
    for (int i = 0; i < w; i++) {
        glTranslatef(-0.3, 0, 0);
        DrawCircle(0, 0, h, 100, 0, 0, 1.0);
    }
    glPopMatrix();

    if (rev == 1) {
        glPushMatrix();
        glScalef(1.0, 1.0, -1.0);
        bauDongCo2(w, h, lengz, 0, posx, posy, posz);
        glPopMatrix();
    }
}


// dau xe 
void dauxe(int isShadow, unsigned int texVant) {
    glBegin(GL_QUADS);
    glNormal3f(0.0, 0, 1.0);
    glVertex3f(0, 0, 2.0);
    glVertex3f(2, 0, 2);
    glVertex3f(2, 2, 2);
    glVertex3f(0, 2, 2);

    glNormal3f(0.15, 0.0, 1.0);
    glVertex3f(2.0, 0, 2.0);
    glVertex3f(3, 0, 1.0);
    glVertex3f(3, 2, 1);
    glVertex3f(2, 2, 2);

    glNormal3f(1.0, 0.0, 0.0);
    glVertex3f(3.0, 0, 1.0);
    glVertex3f(3, 0, -1.0);
    glVertex3f(3, 2, -1);
    glVertex3f(3, 2, 1);

    glNormal3f(0.15, 0, -1.0);
    glVertex3f(3.0, 0, -1.0);
    glVertex3f(2, 0, -2.0);
    glVertex3f(2, 2, -2);
    glVertex3f(3, 2, -1);

    glNormal3f(0.0, 0, 1.0);
    glVertex3f(0.0, 0, -2.0);
    glVertex3f(2, 0, -2.0);
    glVertex3f(2, 2, -2);
    glVertex3f(0, 2, -2);

    glNormal3f(-1.0, 0.0, 0);
    glVertex3f(0.0, 0, -2.0);
    glVertex3f(0, 2, -2.0);
    glVertex3f(0, 2, 2);
    glVertex3f(0, 0, 2);
    glEnd();
    // dán texture cho mặt đo vận tốc
    glPushMatrix();
    if (isShadow == 0) {
        glEnable(GL_TEXTURE_2D);
        glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_DECAL);
        glBindTexture(GL_TEXTURE_2D, texVant);
    }
    glBegin(GL_POLYGON);
    glNormal3f(0.0, 1.0, 0.0);
    glTexCoord2f(0.00 + 0.01, 0.0 + 0.18); glVertex3f(0, 2, -2);
    glTexCoord2f(0.00 + 0.01, 0.5 + 0.18); glVertex3f(2, 2, -2);
    glTexCoord2f(0.25 + 0.01, 0.75 + 0.18); glVertex3f(3, 2.5, -1);
    glTexCoord2f(0.75 + 0.01, 0.75 + 0.18); glVertex3f(3, 2.5, 1.0);
    glTexCoord2f(1.0 + 0.01, 0.5 + 0.18); glVertex3f(2.0, 2, 2.0);
    glTexCoord2f(1.0 + 0.01, 0.0 + 0.18); glVertex3f(0.0, 2, 2.0);
    glEnd();
    glDisable(GL_TEXTURE_2D);
    glPopMatrix();

    glBegin(GL_POLYGON);
    glNormal3f(0.0, -1.0, 0.0);
    glVertex3f(0.0, 0, 2.0);
    glVertex3f(2.0, 0, 2.0);
    glVertex3f(3, 0, 1.0);
    glVertex3f(3, 0, -1);
    glVertex3f(2, 0, -2);
    glVertex3f(0, 0, -2);
    glEnd();



    glBegin(GL_QUADS);
    glNormal3f(1.0, 0.0, 0.0);
    glTexCoord2f(0.00 + 0.11, 0.0 - 0.02); glVertex3f(3.5, 1, 1.5);
    glTexCoord2f(0.00 + 0.11, 1.0 - 0.02); glVertex3f(4, -2, 1.5);
    glTexCoord2f(0.75 + 0.11, 1.0 - 0.02); glVertex3f(4, -2, -1.5);
    glTexCoord2f(0.75 + 0.11, 0.0 - 0.02); glVertex3f(3.5, 1, -1.5);
    glEnd();

    // Xi nhan trước
    if (!isShadow) {
        // Xi nhan trước phải
        glPushMatrix();
        glTranslatef(3.0, -1.0, 2.0); // Vị trí xi nhan trước phải
        if (xinhanPhaiOn && xinhanFlash) {
            toMau(qaYellow, qaYellow, qaWhite, 128.0, qaLowAmbient);

        }
        else {
            toMau(qaGrey, qaWhite, qaWhite, 128.0, qaLowAmbient);
        }
        glutSolidSphere(0.4, 20, 20);
        glPopMatrix();

        // Xi nhan trước trái
        glPushMatrix();
        glTranslatef(3.0, -1.0, -2.0); // Vị trí xi nhan trước trái
        if (xinhanTraiOn && xinhanFlash) {
            toMau(qaWhite, qaYellow, qaWhite, 128.0, qaLowAmbient);

        }
        else {
            toMau(qaGrey, qaWhite, qaWhite, 128.0, qaLowAmbient);
        }
        glutSolidSphere(0.4, 20, 20);
        glPopMatrix();


        GLfloat zeroEmission[] = { 0.0f, 0.0f, 0.0f, 1.0f };
        glMaterialfv(GL_FRONT, GL_EMISSION, zeroEmission);
        toMau(qaWhite, qaWhite, qaWhite, 128.0f, qaLowAmbient);
    }
    // cục đèn xe 
    // Vẽ quả cầu đèn xe có hiệu ứng bật/tắt
    glPushMatrix();
    glTranslatef(3.75, -0.5, 0); // vị trí đèn phải

    if (lightOn) {
        // Đặt vật liệu có phát sáng
        GLfloat ambient[] = { 1.0f, 1.0f, 0.0f, 1.0f };
        GLfloat diffuse[] = { 1.0f, 1.0f, 0.0f, 1.0f };
        GLfloat specular[] = { 0.8f, 0.8f, 0.0f, 1.0f };
        GLfloat emission[] = { 1.0f, 1.0f, 0.3f, 1.0f };
        GLfloat shininess = 64.0f;

        glMaterialfv(GL_FRONT, GL_AMBIENT, ambient);
        glMaterialfv(GL_FRONT, GL_DIFFUSE, diffuse);
        glMaterialfv(GL_FRONT, GL_SPECULAR, specular);
        glMaterialf(GL_FRONT, GL_SHININESS, shininess);
        glMaterialfv(GL_FRONT, GL_EMISSION, emission);

        // Bật đèn chiếu GL_LIGHT1
        glEnable(GL_LIGHT1);
        GLfloat light_pos[] = { 3.75f, -0.5f, 0.0f, 1.0f };
        GLfloat spot_dir[] = { 1.0f, 0.0f, 0.0f };

        glLightfv(GL_LIGHT1, GL_POSITION, light_pos);
        glLightfv(GL_LIGHT1, GL_SPOT_DIRECTION, spot_dir);
        glLightf(GL_LIGHT1, GL_SPOT_CUTOFF, 30.0f);
        glLightf(GL_LIGHT1, GL_SPOT_EXPONENT, 20.0f);

        GLfloat light_diffuse[] = { 1.0f, 1.0f, 0.7f, 1.0f };
        GLfloat light_specular[] = { 0.5f, 0.5f, 0.3f, 1.0f };
        GLfloat light_ambient[] = { 0.1f, 0.1f, 0.0f, 1.0f };

        glLightfv(GL_LIGHT1, GL_DIFFUSE, light_diffuse);
        glLightfv(GL_LIGHT1, GL_SPECULAR, light_specular);
        glLightfv(GL_LIGHT1, GL_AMBIENT, light_ambient);
    }
    else {
        glDisable(GL_LIGHT1);

        // Không phát sáng
        toMau(qaGrey, qaWhite, qaWhite, 128.0, qaLowAmbient);
    }

    glutSolidSphere(1.0, 20, 20);
    glPopMatrix();
    GLfloat zeroEmission[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glMaterialfv(GL_FRONT, GL_EMISSION, zeroEmission);

    toMau(qaWhite, qaWhite, qaWhite, 128.0f, qaLowAmbient);

    glPushMatrix();
    denxe(1);
    glRotatef(10, 0.0, 0.0, 1.0);
    glTranslatef(0, -1.15, 0);
    glTranslatef(0, 1.15, 0);
    glRotatef(-10, 0.0, 0.0, 1.0);
    glPopMatrix();



}

// tay ga
void tayga() {
    glPushMatrix();
    GLUquadricObj* quadratic_obj;
    quadratic_obj = gluNewQuadric();
    //glRotatef(-90, 1.0, 0.0, 0.0);
    gluCylinder(quadratic_obj, 0.5, 0.5, 4, 32, 32);

    glutSolidTorus(0.2, 0.35, 32, 32);

    glTranslatef(0, 0, 3.9);
    glutSolidTorus(0.2, 0.35, 32, 32);
    glTranslatef(0, 0, 0.15);
    DrawCircle(0, 0, 0.4, 32, 0, 0, 1.0);
    glPopMatrix();
}
// phanh
void phanh() {
    glBegin(GL_QUADS);
    glNormal3f(0, 0, 1.0);
    glVertex3f(2, 1, 5);
    glVertex3f(2.2, 1, 5);
    glVertex3f(2, 1, 2);
    glVertex3f(1.8, 1, 2);

    glNormal3f(0, 1.0, 0.0);
    glVertex3f(2.2, 1, 5);
    glVertex3f(2, 1, 2);
    glVertex3f(2, 1.2, 2);
    glVertex3f(2.2, 1.2, 5);

    glNormal3f(0, 0, 1.0);
    glVertex3f(2.2, 1.2, 5);
    glVertex3f(2, 1.2, 2);
    glVertex3f(1.8, 1.2, 2);
    glVertex3f(2, 1.2, 5);

    glNormal3f(1.0, 0, 0.0);
    glVertex3f(2, 1.2, 5);
    glVertex3f(1.8, 1.2, 2);
    glVertex3f(1.8, 1, 2);
    glVertex3f(2, 1, 5);

    glNormal3f(1.0, 0, 0.0);
    glVertex3f(2.2, 1, 5);
    glVertex3f(2.2, 1.2, 5);
    glVertex3f(2, 1.2, 5);
    glVertex3f(2, 1, 5);
    glEnd();

    glTranslatef(2.1, 1.1, 5);
    glutSolidSphere(0.2, 20, 20);
}

//dua banh xe
void duabanhxe() {
    glBegin(GL_QUADS);
    glNormal3f(0, 0, 1.0);
    glVertex3f(0.05, -3, 0.05);
    glVertex3f(0.05, -3, -0.05);
    glVertex3f(-0.05, -3, -0.05);
    glVertex3f(-0.05, -3, 0.05);

    glNormal3f(0, 1.0, 0.0);
    glVertex3f(0.05, -3, 0.05);
    glVertex3f(0.05, -3, -0.05);
    glVertex3f(0.05, 3, -0.05);
    glVertex3f(0.05, 3, 0.05);

    glNormal3f(1.0, 0.0, 0.0);
    glVertex3f(0.05, -3, -0.05);
    glVertex3f(-0.05, -3, -0.05);
    glVertex3f(-0.05, 3, -0.05);
    glVertex3f(0.05, 3, -0.05);

    glNormal3f(0, 1.0, 0.0);
    glVertex3f(-0.05, -3, -0.05);
    glVertex3f(-0.05, -3, 0.05);
    glVertex3f(-0.05, 3, 0.05);
    glVertex3f(-0.05, 3, -0.05);

    glNormal3f(1.0, 0.0, 0.0);
    glVertex3f(-0.05, -3, 0.05);
    glVertex3f(0.05, -3, 0.05);
    glVertex3f(0.05, 3, 0.05);
    glVertex3f(-0.05, 3, 0.05);

    glNormal3f(0.0, 0.0, 1.0);
    glVertex3f(0.05, 3, 0.05);
    glVertex3f(0.05, 3, -0.05);
    glVertex3f(-0.05, 3, -0.05);
    glVertex3f(-0.05, 3, 0.05);
    glEnd();
}

//truc banh xe
void trucbanhxe() {
    GLUquadricObj* quadratic_obj;
    quadratic_obj = gluNewQuadric();
    glRotatef(90, 1.0, 0.0, 0.0);
    gluCylinder(quadratic_obj, 0.5, 0.5, 2, 32, 32);
}
// banhxe 
void DrawRims()
{
    glTranslatef(3.0, -8.0, 0);
    glutSolidTorus(1, 3, 16, 64);

    for (int i = 0; i < 10; i++) {
        glRotatef(20, 0, 0, 1.0);
        duabanhxe();
    }
}
// giam soc truoc
void giamsoctruoc(int gocxoay) {
    GLUquadricObj* quadratic_obj;
    quadratic_obj = gluNewQuadric();

    glTranslatef(1.0, 0.0, 1.5);
    glRotatef(gocxoay, 0.0, 0.0, 1.0);
    glRotatef(90, 1.0, 0.0, 0.0);

    toMau(qaBlack, qaBlack, qaWhite, 128.0, qaLowAmbient);
    gluCylinder(quadratic_obj, 0.5, 0.5, 5, 32, 32);
    toMau(qaGrey, qaGrey, qaWhite, 128.0, qaLowAmbient);
    gluCylinder(quadratic_obj, 0.3, 0.3, 8, 32, 32);
    //
    glTranslatef(0.0, 0.0, 8.0);
    glutSolidSphere(0.5, 20, 20);
    //
    trucbanhxe();
}

// truc giua chinh dau xe
void TrucChinhDauXe() {
    GLUquadricObj* quadratic_obj;
    quadratic_obj = gluNewQuadric();

    glTranslatef(1.0, 0.0, 0);
    glRotatef(90, 1.0, 0.0, 0.0);
    gluCylinder(quadratic_obj, 0.4, 0.4, 3, 32, 32);

    glTranslatef(0.0, 0, 1.0);
    gluCylinder(quadratic_obj, 0.5, 0.5, 1, 32, 32);

    glutSolidSphere(0.5, 20, 20);
    glTranslatef(0.0, 0, 1.05);
    glutSolidSphere(0.5, 20, 20);
    glTranslatef(0.0, 0, 1.05);
    glutSolidSphere(0.4, 20, 20);
}

//chắn bùn ở bánh xe trước
void chanBunTruoc(int rev) {
    glBegin(GL_QUADS);
    glNormal3f(-1.0, 0.05, 0.0);
    glVertex3f(-1, -6, 1.25);
    glVertex3f(0, -4.75, 1.25);
    glVertex3f(0, -4.75, 0);
    glVertex3f(-1, -6, 0);
    glEnd();

    glBegin(GL_QUADS);
    glNormal3f(-1.0, 0.05, 0.0);
    glVertex3f(0, -4.75, 1.25);
    glVertex3f(2, -3.5, 1.25);
    glVertex3f(2, -3.5, 0);
    glVertex3f(0, -4.75, 0);
    glEnd();

    glBegin(GL_QUADS);
    glNormal3f(1.0, 0.05, 0.0);
    glVertex3f(2, -3.5, 1.25);
    glVertex3f(5, -4, 1.25);
    glVertex3f(5.75, -4, 0);
    glVertex3f(2, -3.5, 0);
    glEnd();

    glBegin(GL_POLYGON);
    glNormal3f(0.0, 0, 1.0);
    glVertex3f(5, -4, 1.25);
    glVertex3f(2, -3.5, 1.25);
    glVertex3f(0, -4.75, 1.25);
    glVertex3f(-1, -6, 1.25);
    //
    glVertex3f(2.5, -5.75, 1.25);
    //
    glVertex3f(3, -8, 1.25);
    glEnd();

    if (rev == 1) {
        glScalef(1.0, 1.0, -1.0);
        chanBunTruoc(0);
    }
}
// final dau xe
void fulldauxe(int isShadow, unsigned int texVant, GLfloat spinb) {
    // dau xe + tay ga
    glPushMatrix();
    toMau(qaBlue, qaWhite, qaWhite, 128.0, qaLowAmbient);
    dauxe(isShadow, texVant);
    glTranslatef(0, 0, 2);
    glTranslatef(1.0, 1.0, 0.0);
    // tay ga
    toMau(qaBlack, qaBlack, qaWhite, 128.0, qaLowAmbient);
    tayga();
    glTranslatef(0, 0, -4);
    glRotatef(-180, 1.0, 0.0, 0.0);
    tayga();
    toMau(qaBlack, qaBlack, qaWhite, 128.0, qaLowAmbient);
    glPopMatrix();

    // phanh phải
    glPushMatrix();
    toMau(qaGrey, qaGrey, qaWhite, 128.0, qaLowAmbient);
    phanh();
    glPopMatrix();
    // phanh trai
    glPushMatrix();
    toMau(qaGrey, qaGrey, qaWhite, 128.0, qaLowAmbient);
    glScalef(1.0, 1.0, -1.0);
    phanh();
    glPopMatrix();
    //giam soc truoc
    // ben phai
    glPushMatrix();
    giamsoctruoc(15);
    glPopMatrix();
    // ben trai
    glPushMatrix();
    glScalef(1.0, 1.0, -1.0);
    giamsoctruoc(15);
    glPopMatrix();

    //banh xe
    // to lai mau cho banh xe
    toMau(qaBlack, qaBlack, qaWhite, 128.0, qaLowAmbient);
    glPushMatrix();
    glTranslatef(3.0, -8.0, 0);
    glRotatef(-spinb, 0, 0, 1);
    glTranslatef(-3.0, 8.0, 0);
    DrawRims();
    glPopMatrix();

    // chan bun
    glPushMatrix();
    toMau(qaWhite, qaWhite, qaWhite, 128.0, qaLowAmbient);
    // update
    chanBunTruoc(1);
    glPopMatrix();

    glPushMatrix();
    toMau(qaGrey, qaGrey, qaWhite, 128.0, qaLowAmbient);
    TrucChinhDauXe();
    glPopMatrix();
}
//////////////////
/// than xe
// bien the tu dua banh xe
void TanNhietDongCoXe(float h) {
    glBegin(GL_QUADS);
    glNormal3f(0, 1.0, 0.0);
    glVertex3f(0.05, 0, 0.05);
    glVertex3f(0.05, 0, -0.05);
    glVertex3f(-0.05, 0, -0.05);
    glVertex3f(-0.05, 0, 0.05);

    glNormal3f(1.0, 0.0, 0.0);
    glVertex3f(0.05, 0, 0.05);
    glVertex3f(0.05, 0, -0.05);
    glVertex3f(0.05, h, -0.05);
    glVertex3f(0.05, h, 0.05);

    glNormal3f(-1.0, 0.0, 0.0);
    glVertex3f(0.05, 0, -0.05);
    glVertex3f(-0.05, 0, -0.05);
    glVertex3f(-0.05, h, -0.05);
    glVertex3f(0.05, h, -0.05);

    glNormal3f(1.0, 0.0, 0.0);
    glVertex3f(-0.05, 0, -0.05);
    glVertex3f(-0.05, 0, 0.05);
    glVertex3f(-0.05, h, 0.05);
    glVertex3f(-0.05, h, -0.05);

    glNormal3f(0.0, 0.0, 1.0);
    glVertex3f(-0.05, 0, 0.05);
    glVertex3f(0.05, 0, 0.05);
    glVertex3f(0.05, h, 0.05);
    glVertex3f(-0.05, h, 0.05);

    glNormal3f(0.0, 0.0, -1.0);
    glVertex3f(0.05, h, 0.05);
    glVertex3f(0.05, h, -0.05);
    glVertex3f(-0.05, h, -0.05);
    glVertex3f(-0.05, h, 0.05);
    glEnd();
}

// truc chinh than xe
void trucChinhThanXe() {
    GLUquadricObj* quadratic_obj;
    quadratic_obj = gluNewQuadric();

    glTranslatef(5.0, 0.0, 0);
    glRotatef(-90, 0.0, 1.0, 0.0);
    gluCylinder(quadratic_obj, 0.4, 0.4, 18, 32, 32);

    glRotatef(30, 1.0, 0.0, 0.0);
    gluCylinder(quadratic_obj, 0.4, 0.4, 15, 32, 32);

    glTranslatef(0, 0, 10.0);
    glRotatef(-75, 1.0, 0, 0);
    glRotatef(-30, 1.0, 0.0, 0.0);
    gluCylinder(quadratic_obj, 0.4, 0.4, 5, 32, 32);


    glTranslatef(0, -5.0, 0);
    glTranslatef(0, 0, -1);
    glutSolidSphere(0.7, 20, 20);
    gluCylinder(quadratic_obj, 0.4, 0.4, 8, 32, 32);
    glTranslatef(-2.0, 0.0, 0.0);
    glRotatef(90, 0.0, 1.0, 0.0);
    gluCylinder(quadratic_obj, 0.4, 0.4, 4, 32, 32);
}
// khop noi ban sau voi than xe
void updateKhopNoiBanhSau(int rev) {
    glBegin(GL_TRIANGLES);
    glNormal3f(0.0, 0.0, 1.0);
    glVertex3f(-12, -2, 1.5);
    glVertex3f(-13, -5, 1.5);
    glVertex3f(-7.5, -5, 2);
    glEnd();

    glBegin(GL_TRIANGLES);
    glNormal3f(0.0, 0.0, 1.0);
    glVertex3f(-12, -2, 1.5);
    glVertex3f(-13, -3, 1.5);
    glVertex3f(-15, -2, 1.5);
    glEnd();

    glBegin(GL_QUADS);
    glNormal3f(0.05, 1.0, 0.0);
    glVertex3f(-7.5, -5, 2);
    glVertex3f(-12, -2, 1.5);
    glVertex3f(-12, -2, 0);
    glVertex3f(-7.5, -5, 0);
    glEnd();

    glBegin(GL_QUADS);
    glNormal3f(0.0, 1.0, 0.0);
    glVertex3f(-12, -2, 1.5);
    glVertex3f(-15, -2, 1.5);
    glVertex3f(-15, -2, 0);
    glVertex3f(-12, -2, 0);
    glEnd();

    if (rev == 1) {
        glScalef(1.0, 1.0, -1.0);
        updateKhopNoiBanhSau(0);
    }
}
// hàm vẽ phần nối giữa thân xe và bánh sau
void khopNoiBanhsau() {

    glBegin(GL_QUADS);
    glNormal3f(0.0, 0.0, 1.0);
    glVertex3f(-8, -6.3, 2.0);
    glVertex3f(-7, -8.3, 2.0);
    glVertex3f(-14, -8.3, 2.0);
    glVertex3f(-15, -6.3, 2.0);

    glNormal3f(0.0, 0.0, -1.0);
    glVertex3f(-8, -6.3, 1.5);
    glVertex3f(-7, -8.3, 1.5);
    glVertex3f(-14, -8.3, 1.5);
    glVertex3f(-15, -6.3, 1.5);

    glNormal3f(1.0, 0.0, 0);
    glVertex3f(-8, -6.3, 2);
    glVertex3f(-8, -6.3, 1.5);
    glVertex3f(-7, -8.3, 1.5);
    glVertex3f(-7, -8.3, 2);

    glNormal3f(-1.0, 0.0, 0);
    glVertex3f(-15, -6.3, 2);
    glVertex3f(-15, -6.3, 1.5);
    glVertex3f(-14, -8.3, 1.5);
    glVertex3f(-14, -8.3, 2);

    glNormal3f(0, 1.0, 0.0);
    glVertex3f(-8, -6.3, 2);
    glVertex3f(-8, -6.3, 1.5);
    glVertex3f(-15, -6.3, 1.5);
    glVertex3f(-15, -6.3, 2);

    glNormal3f(0, -1.0, 0.0);
    glVertex3f(-7, -8.3, 2);
    glVertex3f(-7, -8.3, 1.5);
    glVertex3f(-14, -8.3, 1.5);
    glVertex3f(-14, -8.3, 2);
    glEnd();
}

// yen xe 
// ham ve do nhap nho cua yen
void yenNhapNho() {
    glPushMatrix();
    GLUquadricObj* quadratic_obj;
    quadratic_obj = gluNewQuadric();
    glTranslatef(-1.5, 0.0, 0);
    glTranslatef(0, 1.5, 0);
    gluCylinder(quadratic_obj, 1, 1, 2, 32, 32);
    glTranslatef(0, 0.0, 2);
    DrawCircle(0, 0, 1, 100, 0, 0, 1.0);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(-0.5, 0.0, 0);
    glTranslatef(0, 1.0, 0);
    gluCylinder(quadratic_obj, 1, 1, 2, 32, 32);
    glTranslatef(0, 0.0, 2);
    DrawCircle(0, 0, 1, 100, 0, 0, 1.0);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.5, 0.0, 0);
    glTranslatef(0, 1.0, 0);
    gluCylinder(quadratic_obj, 0.5, 0.5, 2, 32, 32);
    glTranslatef(0, 0.0, 2);
    DrawCircle(0, 0, 0.5, 100, 0, 0, 1.0);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(1.2, 0.0, 0);
    glTranslatef(0, 0.7, 0);
    gluCylinder(quadratic_obj, 0.5, 0.5, 2.0, 32, 32);
    glTranslatef(0, 0.0, 2);
    DrawCircle(0, 0, 0.5, 100, 0, 0, 1.0);
    glPopMatrix();
}
// yen xe full
void yenXe() {
    glBegin(GL_POLYGON);
    glNormal3f(0, 0, 1.0);
    glVertex3f(-5, 2.25, 2.0);
    glVertex3f(-2.5, 2.5, 2.0);
    glVertex3f(-1.5, 2.5, 2.0);
    glVertex3f(0.0, 1, 2.0);
    glVertex3f(0, 0, 2.0);
    glVertex3f(-5, 0, 2.0);
    glEnd();

    glBegin(GL_POLYGON);
    glNormal3f(0, 0, -1.0);
    glVertex3f(-5, 0, -2.0);
    glVertex3f(0, 0, -2.0);
    glVertex3f(0.0, 1, -2.0);
    glVertex3f(-1.5, 2.5, -2.0);
    glVertex3f(-2.5, 2.5, -2.0);
    glVertex3f(-5, 2.25, -2.0);
    glEnd();

    glBegin(GL_QUADS);
    glNormal3f(-1.0, 0, 0.0);
    glVertex3f(-5, 2.25, 2.0);
    glVertex3f(-5, 2.25, -2.0);
    glVertex3f(-5, 0, -2.0);
    glVertex3f(-5, 0, 2.0);

    glNormal3f(-0.02, 1.0, 0.0);
    glVertex3f(-5, 2.25, 2.0);
    glVertex3f(-5, 2.25, -2.0);
    glVertex3f(-2.5, 2.5, -2.0);
    glVertex3f(-2.5, 2.5, 2.0);

    glNormal3f(0.0, 1.0, 0.0);
    glVertex3f(-2.5, 2.5, -2.0);
    glVertex3f(-2.5, 2.5, 2.0);
    glVertex3f(-1.5, 2.5, 2.0);
    glVertex3f(-1.5, 2.5, -2.0);

    glNormal3f(0.0, -1.0, 0.0);
    glVertex3f(-5, 0, 2.0);
    glVertex3f(0, 0, 2.0);
    glVertex3f(0, 0, -2.0);
    glVertex3f(-5, 0, -2.0);

    glNormal3f(0.5, 0.0, 0.0);
    glVertex3f(-1.5, 2.5, 2.0);
    glVertex3f(0, 1, 2.0);
    glVertex3f(0, 1, -2.0);
    glVertex3f(-1.5, 2.5, -2.0);

    glNormal3f(1.0, 0.0, 0.0);
    glVertex3f(0, 1, 2.0);
    glVertex3f(0, 0, 2.0);
    glVertex3f(0, 0, -2.0);
    glVertex3f(0, 1, -2.0);
    glEnd();

    glBegin(GL_QUADS);
    glNormal3f(0.0, -1.0, 0);
    glVertex3f(0, 0, 2.0);
    glVertex3f(2, 0, 2);
    glVertex3f(2, 0, -2);
    glVertex3f(0, 0, -2.0);

    glNormal3f(0.0, 1.0, 0);
    glVertex3f(0, 1, 2.0);
    glVertex3f(2, 1, 2);
    glVertex3f(2, 1, -2);
    glVertex3f(0, 1, -2.0);

    glNormal3f(0.0, 0.0, -1.0);
    glVertex3f(0, 0, -2.0);
    glVertex3f(2, 0, -2);
    glVertex3f(2, 1, -2);
    glVertex3f(0, 1, -2.0);

    glNormal3f(0.0, 0.0, 1.0);
    glVertex3f(0, 0, 2.0);
    glVertex3f(2, 0, 2);
    glVertex3f(2, 1, 2);
    glVertex3f(0, 1, 2.0);
    glEnd();

    glBegin(GL_QUADS);
    glNormal3f(0.0, -1.0, 0);
    glVertex3f(2, 0, 2.0);
    glVertex3f(3, 0, 1.5);
    glVertex3f(3, 0, -1.5);
    glVertex3f(2, 0, -2.0);

    glNormal3f(0.0, 1.0, 0);
    glVertex3f(2, 1, 2.0);
    glVertex3f(3, 1, 1.5);
    glVertex3f(3, 1, -1.5);
    glVertex3f(2, 1, -2.0);

    glNormal3f(0.0, 0.0, -1.0);
    glVertex3f(2, 0, -2.0);
    glVertex3f(3, 0, -1.5);
    glVertex3f(3, 1, -1.5);
    glVertex3f(2, 1, -2.0);

    glNormal3f(0.0, 0.0, 1.0);
    glVertex3f(2, 0, 2.0);
    glVertex3f(3, 0, 1.5);
    glVertex3f(3, 1, 1.5);
    glVertex3f(2, 1, 2.0);
    glEnd();

    glBegin(GL_QUADS);
    glNormal3f(0.0, -1.0, 0);
    glVertex3f(3, 0, 1.5);
    glVertex3f(4.5, 0, 1.0);
    glVertex3f(4.5, 0, -1.0);
    glVertex3f(3, 0, -1.5);

    glNormal3f(0.0, 1.0, 0);
    glVertex3f(3, 1, 1.5);
    glVertex3f(4.5, 1, 1.0);
    glVertex3f(4.5, 1, -1.0);
    glVertex3f(3, 1, -1.5);

    glNormal3f(0.0, 0.0, -1.0);
    glVertex3f(3, 0, -1.5);
    glVertex3f(4.5, 0, -1.0);
    glVertex3f(4.5, 1, -1.0);
    glVertex3f(3, 1, -1.5);

    glNormal3f(0.0, 0.0, 1.0);
    glVertex3f(3, 0, 1.5);
    glVertex3f(4.5, 0, 1.0);
    glVertex3f(4.5, 1, 1.0);
    glVertex3f(3, 1, 1.5);

    glNormal3f(1.0, 0.0, 0.0);
    glVertex3f(4.5, 0, 1.0);
    glVertex3f(4.5, 0, -1.0);
    glVertex3f(4.5, 1, -1.0);
    glVertex3f(4.5, 1, 1.0);
    glEnd();

    yenNhapNho();

    glPushMatrix();
    glScalef(1.0, 1.0, -1.0);
    yenNhapNho();
    glPopMatrix();
}
// Dong co phan 1
void dongCo() {
    glPushMatrix();
    cubefill(2, 2.5, 1);
    glTranslatef(1.5, 0.25, 0);
    cubefill(1, 2, 1);

    //tannhiet
    toMau(qaGrey, qaGrey, qaWhite, 128.0, qaLowAmbient);
    glTranslatef(1.0, 1, -0.75);
    glRotatef(90, 1.0, 0, 0);
    TanNhietDongCoXe(1.5);
    glTranslatef(0.0, 0.0, 0.5);
    TanNhietDongCoXe(1.5);
    glTranslatef(0.0, 0.0, -1.0);
    TanNhietDongCoXe(1.5);
    glPopMatrix();
    toMau(qaBlack, qaBlack, qaWhite, 128.0, qaLowAmbient);

    glPushMatrix();
    glTranslatef(0, 1, 0);
    glutSolidSphere(2, 20, 64);
    glPopMatrix();

    glPushMatrix();
    GLUquadricObj* quadratic_obj;
    quadratic_obj = gluNewQuadric();
    glRotatef(-90, 0, 1.0, 0);
    gluCylinder(quadratic_obj, 1, 1, 5, 32, 32);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0, 1, 0);
    glutSolidSphere(2, 20, 64);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0, 0, 0.75);
    glRotatef(-90, 1.0, 0.0, 0);
    gluCylinder(quadratic_obj, 0.5, 0.5, 4, 32, 32);
    glTranslatef(0, 0, 4.0);
    glutSolidSphere(0.5, 20, 64);
    glRotatef(-90, 0.0, 1.0, 0);
    gluCylinder(quadratic_obj, 0.5, 0.5, 2, 32, 32);
    glTranslatef(-1.5, 0.0, 0.0);
    glRotatef(90, 0.0, 1.0, 0);
    glutSolidTorus(0.3, 0.7, 20, 20);
    glPopMatrix();

    glPushMatrix();
    glScalef(1.0, 1.0, -1.0);
    glTranslatef(0, 0, 0.75);
    glRotatef(-90, 1.0, 0.0, 0);
    gluCylinder(quadratic_obj, 0.5, 0.5, 4, 32, 32);
    glTranslatef(0, 0, 4.0);
    glutSolidSphere(0.5, 20, 64);
    glRotatef(-90, 0.0, 1.0, 0);
    gluCylinder(quadratic_obj, 0.5, 0.5, 2, 32, 32);
    glTranslatef(-1.5, 0.0, 0.0);
    glRotatef(90, 0.0, 1.0, 0);
    glutSolidTorus(0.3, 0.7, 20, 20);
    glPopMatrix();
}

// dong co phan 2
void dongco2() {
    glBegin(GL_QUADS);
    glNormal3f(0.0, -1.0, 0);
    glVertex3f(0, 0, 2.0);
    glVertex3f(2, 0, 1.5);
    glVertex3f(2, 0, -1.5);
    glVertex3f(0, 0, -2.0);

    glNormal3f(0.0, 1.0, 0);
    glVertex3f(0, 3, 2.0);
    glVertex3f(2, 3, 1.5);
    glVertex3f(2, 3, -1.5);
    glVertex3f(0, 3, -2.0);

    glNormal3f(0.0, 0.0, -1.0);
    glVertex3f(0, 0, -2.0);
    glVertex3f(2, 0, -1.5);
    glVertex3f(2, 3, -1.5);
    glVertex3f(0, 3, -2.0);

    glNormal3f(0.0, 0.0, 1.0);
    glVertex3f(0, 0, 2.0);
    glVertex3f(2, 0, 1.5);
    glVertex3f(2, 3, 1.5);
    glVertex3f(0, 3, 2.0);

    glNormal3f(1.0, 0.0, 0.0);
    glVertex3f(2, 0, 1.5);
    glVertex3f(2, 0, -1.5);
    glVertex3f(2, 3, -1.5);
    glVertex3f(2, 3, 1.5);

    glNormal3f(-1.0, 0.0, 0.0);
    glVertex3f(0, 0, 2.0);
    glVertex3f(0, 0, -2.0);
    glVertex3f(0, 3, -2.0);
    glVertex3f(0, 3, 2.0);
    glEnd();

    glPushMatrix();
    glTranslatef(2.0, 0, 0);
    cubefill(2, 1, 1);
    glPopMatrix();
    glPushMatrix();
    glTranslatef(-2.0, 0.15, 0);
    cubefill(2.15, 3.80, 1);
    glPopMatrix();
    // phan bau ra cua dong co
    glPushMatrix();
    bauDongCo2(2, 1.50, 2.15, 1, -3, 1.75, 0);
    glPopMatrix();
}
// vẽ phần đuôi xe
void duoiXe(int rev, int isShadow, unsigned int texBienso) {
    // Đặt vật liệu mặc định ngay đầu hàm để đảm bảo khung có màu đỏ
    toMau(qaBlue, qaWhite, qaWhite, 128.0f, qaLowAmbient);

    // Vẽ khung đuôi xe và chắn bùn
    glBegin(GL_QUADS);
    glNormal3f(0, 0.15, 1.0);
    glVertex3f(-5.25, -2.0, 2.15);
    glVertex3f(-6.0, -3.25, 2.5);
    glVertex3f(-7.5, -3.5, 2.5);
    glVertex3f(-8.0, -2.5, 2.15);
    glEnd();

    glBegin(GL_TRIANGLES);
    glNormal3f(0.0, -0.25, 1.0);
    glVertex3f(-8.0, -2.5, 2.15);
    glVertex3f(-5.25, -2.0, 2.15);
    glVertex3f(-8.0, -1.5, 2.5);
    glEnd();

    glBegin(GL_TRIANGLES);
    glNormal3f(-.25, 0.0, 1.0);
    glVertex3f(-8.0, -2.5, 2.15);
    glVertex3f(-8.0, -1.5, 2.5);
    glVertex3f(-16.0, 2.5, 2.15);
    glEnd();

    glBegin(GL_TRIANGLES);
    glNormal3f(0.05, 0, 1.0);
    glVertex3f(-8.0, -1.5, 2.5);
    glVertex3f(-11.5, 2.5, 2.15);
    glVertex3f(-5.25, -2.0, 2.15);
    glEnd();

    glBegin(GL_TRIANGLES);
    glNormal3f(-.15, 0.0, 1.0);
    glVertex3f(-8.0, -1.5, 2.5);
    glVertex3f(-16.0, 2.5, 2.15);
    glVertex3f(-11.5, 2.5, 2.15);
    glEnd();

    glBegin(GL_QUADS);
    glNormal3f(0.0, 1.0, 0.0);
    glVertex3f(-16.0, 2.5, 2.15);
    glVertex3f(-11.5, 2.5, 2.15);
    glVertex3f(-11.5, 2.5, 0);
    glVertex3f(-16.0, 2.5, 0);
    glEnd();

    //
    glBegin(GL_QUADS);
    glNormal3f(-1.0, -0.25, 0.0);
    glVertex3f(-16.0, 2.5, 2.15);
    glVertex3f(-8.0, -2.5, 2.15);
    glVertex3f(-8.0, -2.5, 0);
    glVertex3f(-16.0, 2.5, 0);
    glEnd();

    if (!isShadow) {
        // Đặt vật liệu mặc định
        toMau(qaWhite, qaWhite, qaWhite, 128.0, qaLowAmbient);
        glPushMatrix();
        if (rearLightOn) {
            GLfloat qaRedBright[] = { 1.0, 0.0, 0.0, 1.0 };
            GLfloat qaEmission[] = { 1.0, 0.0, 0.0, 1.0 };
            GLfloat qaSpecularBright[] = { 1.0, 0.2, 0.2, 1.0 };
            glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, qaRedBright);
            glMaterialfv(GL_FRONT, GL_SPECULAR, qaWhite);
            glMaterialf(GL_FRONT, GL_SHININESS, 128.0);
            glMaterialfv(GL_FRONT, GL_EMISSION, qaEmission);
            toMau(qaRed, qaRed, qaWhite, 128.0, qaLowAmbient);
        }
        else {
            toMau(qaRed, qaGrey, qaWhite, 128.0, qaLowAmbient); // Xám khi tắt
        }
        glBegin(GL_QUADS);
        glNormal3f(-1.0, -0.25, 0.0);
        glVertex3f(-17, 1.6, 1.0);
        glVertex3f(-17, 1.0, 1.0);
        glVertex3f(-17, 1.0, -0.3);
        glVertex3f(-17, 1.6, -0.3);
        glEnd();
        glPopMatrix();
        // Đặt lại vật liệu
        toMau(qaWhite, qaWhite, qaWhite, 128.0, qaLowAmbient);
    }
    // Tắt ánh sáng phát ra
    GLfloat qaNoEmission[] = { 0.0, 0.0, 0.0, 1.0 };
    glMaterialfv(GL_FRONT, GL_EMISSION, qaNoEmission);


    glBegin(GL_TRIANGLES);
    glNormal3f(0.0, -0.25, 1.0);
    glVertex3f(-17, 1.6, 1.0);
    glVertex3f(-15, 1.0, 1.0);
    glVertex3f(-17, 1.0, 1.0);
    glEnd();

    glBegin(GL_QUADS);
    glNormal3f(1.0, 0.05, 0.0);
    glVertex3f(-17, 1.6, 1.0);
    glVertex3f(-15, 1.0, 1.0);
    glVertex3f(-15, 1.0, -0.3);
    glVertex3f(-17, 1.6, -0.3);
    glEnd();

    glBegin(GL_QUADS);
    glNormal3f(1.0, 0.05, 0.0);
    glVertex3f(-11.5, 2.5, 2.15);
    glVertex3f(-5.25, -2.0, 2.15);
    glVertex3f(-5.25, -2.0, 0);
    glVertex3f(-11.5, 2.5, 0);
    glEnd();

    glBegin(GL_QUADS);
    glNormal3f(0.0, -1.0, 0.0);
    glVertex3f(-6.0, -3.25, 2.5);
    glVertex3f(-7.5, -3.5, 2.5);
    glVertex3f(-7.5, -3.5, 0);
    glVertex3f(-6.0, -3.25, 0);
    glEnd();

    glBegin(GL_QUADS);
    glNormal3f(0.05, -1.0, 0.0);
    glVertex3f(-5.25, -2.0, 2.15);
    glVertex3f(-6.0, -3.25, 2.5);
    glVertex3f(-6.0, -3.25, 0);
    glVertex3f(-5.25, -2.0, 0);
    glEnd();

    glBegin(GL_QUADS);
    glNormal3f(-0.05, -1.0, 0.0);
    glVertex3f(-7.5, -3.5, 2.5);
    glVertex3f(-8.0, -2.5, 2.15);
    glVertex3f(-8.0, -2.5, 0);
    glVertex3f(-7.5, -3.5, 0);
    glEnd();

    // duoi chan bun sau
    glBegin(GL_QUADS);
    glNormal3f(0.0, 0.0, 1.0);
    glVertex3f(-17, 1.0, 2.15);
    glVertex3f(-13.0, 1.0, 2.15);
    glVertex3f(-13.0, 0.75, 2.15);
    glVertex3f(-17, 0.75, 2.15);
    glEnd();

    glBegin(GL_TRIANGLES);
    glNormal3f(-.15, 0.0, 1.0);
    glVertex3f(-17, 0.75, 2.15);
    glVertex3f(-18.0, -2, 2.15);
    glVertex3f(-16.25, 0.75, 2.15);
    glEnd();

    glBegin(GL_QUADS);
    glNormal3f(0.0, 1.0, 0.0);
    glVertex3f(-17, 1.0, 2.15);
    glVertex3f(-13.0, 1.0, 2.15);
    glVertex3f(-13.0, 1.0, 0);
    glVertex3f(-17, 1.0, 0);

    glNormal3f(0.0, -1.0, 0.0);
    glVertex3f(-13.0, 0.75, 2.15);
    glVertex3f(-17, 0.75, 2.15);
    glVertex3f(-17, 0.75, 0);
    glVertex3f(-13.0, 0.75, 0);
    glEnd();

    glBegin(GL_QUADS);
    glNormal3f(-1.0, -0.25, 0.0);
    glVertex3f(-17, 1.0, 2.15);
    glVertex3f(-17, 0.75, 2.15);
    glVertex3f(-17, 0.75, 0);
    glVertex3f(-17, 1.0, 0);
    glEnd();

    // noi chen bien so
    if (rev == 0 && isShadow == 0) {
        // Đặt lại vật liệu trước khi vẽ biển số
        toMau(qaWhite, qaWhite, qaWhite, 128.0f, qaLowAmbient);
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, texBienso);
        glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
        glBegin(GL_QUADS);
        glNormal3f(-1.0, 0.05, 0.0);
        glTexCoord2f(0.0, 1.0); glVertex3f(-17, 0.75, 2.15);
        glTexCoord2f(0.0, 0.0); glVertex3f(-18.0, -2, 2.15);
        glTexCoord2f(1.0, 0.0); glVertex3f(-18.0, -2, -2.15);
        glTexCoord2f(1.0, 1.0); glVertex3f(-17, 0.75, -2.15);
        glEnd();
        glDisable(GL_TEXTURE_2D);
    }
    glBegin(GL_QUADS);
    glNormal3f(1.0, -0.15, 0.0);
    glVertex3f(-18.0, -2, 2.15);
    glVertex3f(-16.25, 0.75, 2.15);
    glVertex3f(-16.25, 0.75, 0);
    glVertex3f(-18.0, -2, 0);
    glEnd();

    // Xi nhan
    if (!isShadow) {
        // Đặt vật liệu mặc định trước khi vẽ xi nhan
        toMau(qaWhite, qaWhite, qaWhite, 128.0f, qaLowAmbient);
        // Xi nhan phải
        glPushMatrix();
        glTranslatef(-13.0, 0.0, 2.85);
        if (xinhanPhaiOn && xinhanFlash) {
            toMau(qaYellow, qaYellow, qaWhite, 128.0, qaLowAmbient);
        }
        else {
            toMau(qaGrey, qaWhite, qaWhite, 128.0, qaLowAmbient);
        }
        glutSolidSphere(0.5, 40, 40);
        glPopMatrix();
        // Xi nhan trái
        glPushMatrix();
        glTranslatef(-13.0, 0.0, -2.85);
        if (xinhanTraiOn && xinhanFlash) {
            toMau(qaYellow, qaYellow, qaWhite, 128.0, qaLowAmbient);
        }
        else {
            // Màu xám khi xi nhan trái tắt
            toMau(qaGrey, qaWhite, qaWhite, 128.0, qaLowAmbient);
        }
        glutSolidSphere(0.5, 40, 40);
        glPopMatrix();
        // Đặt lại vật liệu sau xi nhan
        toMau(qaWhite, qaWhite, qaWhite, 128.0f, qaLowAmbient);
    }
    // Khung xi nhan
    toMau(qaWhite, qaWhite, qaWhite, 128.0f, qaLowAmbient);
    bauDongCo2(0, 0.6, 2.65, 0, -13, 0, 0);
    // Đặt lại thuộc tính phát sáng
    GLfloat zeroEmission[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glMaterialfv(GL_FRONT, GL_EMISSION, zeroEmission);
    // Phản chiếu nếu cần
    if (rev == 1) {
        glScalef(1.0, 1.0, -1.0);
        duoiXe(0, isShadow, texBienso);
    }
}

// ve lai binh xang va ve them vo xe
void fixBinhXang(float loi, int rev, int isShadow, unsigned int texLogo) {
    glBegin(GL_POLYGON);
    glVertex3f(3.5, -0.5, loi);
    glVertex3f(3.85, -1.75, loi);
    glVertex3f(3.0, -2.25, loi);
    glVertex3f(-0.5, -1.5, loi);
    glVertex3f(-0.85, -0.25, loi);
    glVertex3f(0.25, 0.25, loi);
    glEnd();
    //
    glPushMatrix();
    if (isShadow == 0) {
        glEnable(GL_TEXTURE_2D);
        glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_DECAL);
        glBindTexture(GL_TEXTURE_2D, texLogo);
    }
    glTranslatef(1.5, -1, 3);
    glRotatef(180, 0, 0, 1.0);
    glTranslatef(-1.5, 1, -3);
    glBegin(GL_QUADS);
    glNormal3f(1.0, -0.15, 0.0);
    glTexCoord2f(0.00, 0.0); glVertex3f(1, -0.75, loi + 0.001);
    glTexCoord2f(0.00, 1.0); glVertex3f(1, -1.75, loi + 0.001);
    glTexCoord2f(1.0, 1.0); glVertex3f(2, -1.75, loi + 0.001);
    glTexCoord2f(1, 0.0); glVertex3f(2, -0.75, loi + 0.001);
    glEnd();
    glDisable(GL_TEXTURE_2D);
    glPopMatrix();
    glBegin(GL_QUADS);
    // ben tren nguoc chieu
    glVertex3f(4, 0, 2.0);
    glVertex3f(4.75, -2, 2.0);
    glVertex3f(3.85, -1.75, loi);
    glVertex3f(3.5, -0.5, loi);

    glNormal3f(0.0, 1.0, 0);
    glVertex3f(4, 0, 2.0);
    glVertex3f(0.0, 1.0, 2.0);
    glVertex3f(0.25, 0.25, loi);
    glVertex3f(3.5, -0.5, loi);

    glVertex3f(0.0, 1.0, 2.0);
    glVertex3f(-3.5, -0.5, 2.0);
    glVertex3f(-0.85, -0.25, loi);
    glVertex3f(0.25, 0.25, loi);
    // ben duoi
    glNormal3f(0.0, -1.0, 0);
    glVertex3f(4.75, -2, 2.0);
    glVertex3f(3.0, -3, 2.0);
    glVertex3f(3.0, -2.25, loi);
    glVertex3f(3.85, -1.75, loi);

    glVertex3f(3.0, -3, 2.0);
    glVertex3f(-1.0, -2, 2.0);
    glVertex3f(-0.5, -1.5, loi);
    glVertex3f(3.0, -2.25, loi);

    glVertex3f(-3.5, -0.5, 2.0);
    glVertex3f(-1.0, -2, 2.0);
    glVertex3f(-0.5, -1.5, loi);
    glVertex3f(-0.85, -0.25, loi);
    glEnd();

    glBegin(GL_QUADS);
    glNormal3f(1.0, 0, 0.0);
    glVertex3f(4, 0, 2.0);
    glVertex3f(4.75, -2, 2.0);
    glVertex3f(4.75, -2, 0.0);
    glVertex3f(4, 0, 0.0);

    glNormal3f(0.0, 1.0, 0.0);
    glVertex3f(4, 0, 2.0);
    glVertex3f(0.0, 1.0, 2.0);
    glVertex3f(0.0, 1.0, 0.0);
    glVertex3f(4, 0, 0.0);

    //glNormal3f(0.0, 1.25, 0);
    glVertex3f(0.0, 1.0, 2.0);
    glVertex3f(-3.5, -0.5, 2.0);
    glVertex3f(-3.5, -0.5, 0.0);
    glVertex3f(0.0, 1.0, 0.0);

    glNormal3f(0.0, -1.0, 0);
    glVertex3f(4.75, -2, 2.0);
    glVertex3f(3.0, -3, 2.0);
    glVertex3f(3.0, -3, 0.0);
    glVertex3f(4.75, -2, 0.0);

    glVertex3f(3.0, -3, 2.0);
    glVertex3f(-1.0, -2, 2.0);
    glVertex3f(-1.0, -2, 0.0);
    glVertex3f(3.0, -3, 0.0);

    glVertex3f(-3.5, -0.5, 2.0);
    glVertex3f(-4.0, 0.0, 2.0);
    glVertex3f(-4.0, 0.0, 0.0);
    glVertex3f(-3.5, -0.5, 0.0);

    glVertex3f(-8.0, 0, 2.0);
    glVertex3f(-4.0, -3.5, 2.0);
    glVertex3f(-4.0, -3.5, 0.0);
    glVertex3f(-8.0, 0, 0.0);

    glVertex3f(-4.0, -3.5, 2.0);
    glVertex3f(-1.0, -2, 2.0);
    glVertex3f(-1.0, -2, 0.0);
    glVertex3f(-4.0, -3.5, 0.0);
    glEnd();
    // ve phan sau
    glBegin(GL_TRIANGLES);
    glNormal3f(0, 0, 1.0);
    glVertex3f(-3.5, -0.5, 2.0);
    glVertex3f(-1.0, -2, 2.0);
    glVertex3f(-4.0, -3, loi);
    glEnd();

    glBegin(GL_TRIANGLES);
    glNormal3f(0, -1.0, 0.0);
    glVertex3f(-4.0, -3, loi);
    glVertex3f(-4.0, -3.5, 2.0);
    glVertex3f(-1.0, -2, 2.0);
    glEnd();

    glBegin(GL_TRIANGLES);
    glNormal3f(1.0, 0.0, 0.0);
    glVertex3f(-4.0, -3, loi);
    glVertex3f(-3.5, -0.5, 2.0);
    glVertex3f(-4.0, 0.0, 2.0);
    glEnd();

    glBegin(GL_TRIANGLES);
    glNormal3f(0.0, 0.0, 1.0);
    glVertex3f(-8.0, 0, 2.0);
    glVertex3f(-4.0, -3, loi);
    glVertex3f(-4.0, 0.0, 2.0);
    glEnd();

    glBegin(GL_TRIANGLES);
    glNormal3f(-1.0, 0.0, 0.0);
    glVertex3f(-8.0, 0, 2.0);
    glVertex3f(-4.0, -3.5, 2.0);
    glVertex3f(-4.0, -3, loi);
    glEnd();

    glBegin(GL_POLYGON);
    glNormal3f(-0.05, 0.0, 1.0);
    glVertex3f(-8.0, 0, 2.0);
    glVertex3f(-4.0, 0.0, 2.0);
    glVertex3f(-4.0, -3, loi);
    glVertex3f(-4.0, -3.5, 2.0);
    glEnd();

    glBegin(GL_TRIANGLES);
    glNormal3f(0.0, 0, 0.75);
    glVertex3f(-3.5, -0.5, 2.0);
    glVertex3f(0, 2.25, 1.0);
    glVertex3f(0.0, 1.0, 2.0);
    glEnd();

    glBegin(GL_QUADS);
    glNormal3f(0.0, 0, 1.0);
    glVertex3f(0.0, 1.0, 2.0);
    glVertex3f(0, 2.25, 1.0);
    glVertex3f(2, 2.0, 1.0);
    glVertex3f(4.0, 0.0, 2.0);

    glNormal3f(1.0, 0, 0.0);
    glVertex3f(4.0, 0.0, 2.0);
    glVertex3f(2, 2.0, 1.0);
    glVertex3f(2, 2.0, 0);
    glVertex3f(4.0, 0.0, 0);

    glVertex3f(2, 2.0, 1.0);
    glVertex3f(0, 2.25, 1.0);
    glVertex3f(0, 2.25, 0.0);
    glVertex3f(2, 2.0, 0.0);

    glVertex3f(-3.5, -0.5, 2.0);
    glVertex3f(0, 2.25, 1.0);
    glVertex3f(0, 2.25, 0.0);
    glVertex3f(-3.5, -0.5, 0.0);
    glEnd();

    // lay doi xung qua truc x
    if (rev == 1) {
        glScalef(1.0, 1.0, -1.0);
        fixBinhXang(loi, 0, isShadow, texLogo);
    }
}
// nắp bình xăng
void napBinhXang() {
    toMau(qaGrey, qaGrey, qaWhite, 128.0, qaLowAmbient);
    glTranslatef(0.85, 0, 0);
    glRotatef(-5, 0.0, 0, 1.0);
    glRotatef(-90, 1.0, 0, 0);
    bauDongCo2(0, 0.7, 2.20, 0, 0, 0, 0);
    bauDongCo2(0, 0.5, 2.22, 0, 0, 0, 0);
}

// Cấu trúc để lưu thông tin mỗi hạt khói
struct SmokeParticle {
    GLfloat x, y, z;
    GLfloat vx, vy, vz;
    GLfloat life;
    GLfloat size;
};

// Vector để lưu các hạt khói
std::vector<SmokeParticle> smokeParticles;
GLfloat lastUpdateTime = 0.0f;

// Hàm khởi tạo hạt khói với tham số dịch chuyển và chỉ định pô (phải/trái)
void initSmokeParticle(SmokeParticle& particle, GLfloat offsetX, GLfloat offsetY, GLfloat offsetZ, bool isRightExhaust) {
    // Vị trí ban đầu tại đầu pô, cộng thêm offset
    particle.x = -15.75 + offsetX;
    particle.y = -5.25 + offsetY;
    particle.z = isRightExhaust ? 2.0 + offsetZ : -2.0 + offsetZ;
    // Vận tốc ngẫu nhiên hướng ra ngoài từ pô
    particle.vx = -0.1 - (rand() % 100) / 500.0;
    particle.vy = (rand() % 100) / 500.0 - 0.1;
    particle.vz = (rand() % 100) / 500.0 - 0.1;
    particle.life = 3.0 + (rand() % 50) / 100.0;
    particle.size = 0.3 + (rand() % 50) / 250.0;
}

// Hàm vẽ và cập nhật khói
void drawSmoke(GLfloat currentTime) {
    if (speed <= 0.03 && speed >= -0.03) {
        smokeParticles.clear();
        return;
    }

    glEnable(GL_BLEND); // Bật hỗ trợ độ trong suốt
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // Cập nhật thời gian
    if (lastUpdateTime == 0.0f) lastUpdateTime = currentTime;
    GLfloat deltaTime = currentTime - lastUpdateTime;
    lastUpdateTime = currentTime;

    // Thêm hạt khói mới cho cả hai pô
    if (rand() % 100 < 20 * deltaTime * 60) {
        // Khói cho pô bên phải
        SmokeParticle particleRight;
        initSmokeParticle(particleRight, 0.0, -0.5, 0.0, true);
        smokeParticles.push_back(particleRight);

        // Khói cho pô bên trái
        SmokeParticle particleLeft;
        initSmokeParticle(particleLeft, 0.0, -0.5, 0.0, false);
        smokeParticles.push_back(particleLeft);
    }

    // Cập nhật và vẽ các hạt khói
    std::vector<SmokeParticle> activeParticles;
    for (auto& particle : smokeParticles) {
        particle.x += particle.vx * deltaTime;
        particle.y += particle.vy * deltaTime;
        particle.z += particle.vz * deltaTime;
        particle.life -= deltaTime;

        if (particle.life > 0) {
            glPushMatrix();
            // Màu xám với độ trong suốt
            GLfloat alpha = particle.life / 2.5;
            GLfloat smokeAmbient[] = { 0.5f, 0.5f, 0.5f, alpha };
            GLfloat smokeDiffuse[] = { 0.5f, 0.5f, 0.5f, alpha };
            GLfloat smokeSpecular[] = { 0.2f, 0.2f, 0.2f, alpha };
            GLfloat smokeShininess = 10.0f;
            GLfloat smokeLowAmbient[] = { 0.1f, 0.1f, 0.1f, alpha };
            toMau(smokeAmbient, smokeDiffuse, smokeSpecular, smokeShininess, smokeLowAmbient);

            glTranslatef(particle.x, particle.y, particle.z);
            glutSolidSphere(particle.size, 10, 10); // Hình cầu nhỏ
            glPopMatrix();

            activeParticles.push_back(particle);
        }
    }
    smokeParticles = activeParticles;
    glDisable(GL_BLEND);
}

// bô xe máy
void boXe(int rev) {
    glPushMatrix();
    glTranslatef(-8.25, -7.25, 2);
    glutSolidSphere(0.4, 32, 32);

    GLUquadricObj* quadratic_obj;
    quadratic_obj = gluNewQuadric();
    glRotatef(10, 0.0, 0.0, 1.0);
    glRotatef(-90, 1.0, 0.0, 0.0);
    gluCylinder(quadratic_obj, 0.4, 0.4, 1.5, 32, 32);
    glTranslatef(0, 0, 1.5);
    glutSolidSphere(0.4, 32, 32);
    glRotatef(-80, 0.0, 1.0, 0.0);
    gluCylinder(quadratic_obj, 0.4, 0.6, 6.5, 32, 32);
    gluCylinder(quadratic_obj, 0.3, 0.375, 6.75, 32, 32);

    glTranslatef(0, 0, 6.5);
    DrawCircle(0, 0, 0.6, 32, -1.0, 0, 0);
    glPopMatrix();

    if (rev == 1) {
        glScalef(1.0, 1.0, -1.0);
        boXe(0);
    }
}

// final than xe
void fullThanXe(int isShadow, unsigned int texLogo, unsigned int texBienso, GLfloat spinb) {
    glPushMatrix();
    toMau(qaGrey, qaGrey, qaWhite, 128.0, qaLowAmbient);
    trucChinhThanXe();
    glPopMatrix();
    //khớp nối chứa ngông xich
    glPushMatrix();
    toMau(qaGrey, qaGrey, qaWhite, 128.0, qaLowAmbient);
    glTranslatef(0, 1.75, 0);
    khopNoiBanhsau();
    glPopMatrix();
    glPushMatrix();
    toMau(qaGrey, qaGrey, qaWhite, 128.0, qaLowAmbient);
    glTranslatef(0, 1.75, 0);
    glScalef(1.0, 1.0, -1.0);
    khopNoiBanhsau();
    glPopMatrix();
    //chan bun sau
    glPushMatrix();
    toMau(qaWhite, qaWhite, qaWhite, 128.0, qaLowAmbient);
    updateKhopNoiBanhSau(1);
    glPopMatrix();
    // vẫn là động cơ
    glPushMatrix();
    toMau(qaGrey, qaGrey, qaWhite, 128.0, qaLowAmbient);
    glTranslatef(-2, -6.5, 0);
    bauDongCo2(0, 1.50, 2.5, 1, -3, 1.75, 0);
    bauDongCo2(0, 1.0, 2.75, 1, -3, 1.75, 0);
    glRotatef(10, 0, 0, 1.0);
    bauDongCo2(7, 1.50, 2.25, 1, -4.5, 2.25, 0);
    glPopMatrix();
    // giam soc sau
    glPushMatrix();
    toMau(qaBlack, qaBlack, qaWhite, 128.0, qaLowAmbient);
    glTranslatef(0, 1.5, 0);
    glTranslatef(-12.2, -0.2, 0);
    giamsoctruoc(-20);
    glPopMatrix();
    // giam soc sau
    glPushMatrix();
    toMau(qaBlack, qaBlack, qaWhite, 128.0, qaLowAmbient);
    glTranslatef(0, 1.5, 0);
    glTranslatef(-12.2, -0.2, 0);
    glScalef(1.0, 1.0, -1.0);
    giamsoctruoc(-20);
    glPopMatrix();
    //banh xe
    toMau(qaBlack, qaBlack, qaWhite, 128.0, qaLowAmbient);
    glPushMatrix();
    glTranslatef(-17, 1.5, 0);
    glTranslatef(3.0, -8.0, 0);
    glRotatef(-spinb, 0, 0, 1);
    glTranslatef(-3.0, 8.0, 0);
    DrawRims();
    glPopMatrix();
    // fix binh xang remake
    glPushMatrix();
    toMau(qaBlue, qaWhite, qaWhite, 128.0, qaLowAmbient);
    fixBinhXang(3, 1, isShadow, texLogo);
    napBinhXang();
    glPopMatrix();
    // yen xe
    glPushMatrix();
    toMau(qaBlack, qaBlack, qaWhite, 128.0, qaLowAmbient);
    glTranslatef(-6.25, 0.0, 0);
    yenXe();
    glPopMatrix();
    // dong co phan 1
    glPushMatrix();
    toMau(qaBlack, qaBlack, qaWhite, 128.0, qaLowAmbient);
    glTranslatef(-1.0, -6.0, 0);
    dongCo();
    bauDongCo2(10, 1.0, 2.25, 1, -2.25, 1.25, 0);
    glPopMatrix();
    // dong co phan 2
    glPushMatrix();
    toMau(qaGrey, qaGrey, qaWhite, 128.0, qaLowAmbient);
    glTranslatef(-5.5, -4.0, 0);
    dongco2();
    glPopMatrix();
    // bô xe
    glPushMatrix();
    toMau(qaGrey, qaGrey, qaWhite, 128.0, qaLowAmbient);
    boXe(1);
    glPopMatrix();
    // Thêm khói xe
    glPushMatrix();
    drawSmoke(glutGet(GLUT_ELAPSED_TIME) / 1000.0f);
    glPopMatrix();
    // đuôi xe
    glPushMatrix();
    toMau(qaGrey, qaGrey, qaWhite, 128.0, qaLowAmbient);
    duoiXe(1, isShadow, texBienso);
    glPopMatrix();
}