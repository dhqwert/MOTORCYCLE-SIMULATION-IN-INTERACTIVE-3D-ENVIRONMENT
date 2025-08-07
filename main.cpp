#include "Definition.h"

#define STB_IMAGE_IMPLEMENTATION
#include "GL/stb_image.h"

extern void toMau(GLfloat ambient[], GLfloat diffuse[], GLfloat specular[], GLfloat shininess, GLfloat lowAmbient[]);
extern void DrawCircle(float cx, float cy, float r, int num_segments, float cphx, float cphy, float cphz);
extern void cubefill(float h, float w, float size);
extern void fulldauxe(int isShadow, unsigned int texVant, GLfloat spinb);
extern void fullThanXe(int isShadow, unsigned int texLogo, unsigned int texBienso, GLfloat spinb);
extern void drawShowroom(GLint texTuong);
extern void robot(GLfloat nachphai, GLfloat tayphai, GLfloat khuyphai, GLfloat nachtrai, GLfloat taytrai, GLfloat khuytrai, int isShadow, unsigned int texAo);
extern void robot2(GLfloat robot2_nachphai, GLfloat robot2_tayphai, GLfloat robot2_khuyphai, GLfloat robot2_nachtrai, GLfloat robot2_taytrai, GLfloat robot2_khuytrai, GLfloat robot2_legAngle, int isShadow, unsigned int texAo2);
extern void robot3(GLfloat nachphai, GLfloat tayphai, GLfloat khuyphai, GLfloat nachtrai, GLfloat taytrai, GLfloat khuytrai, int isShadow, unsigned int texAo3);
extern void drawWindmill(int isShadow);
extern void draw_ground(GLint texSan);
extern void drawTree();
// Biến di chuyển
#define PI 3.14159
#define BIKE_LENGTH 3.5f  
#define HANDLE_LIMIT 30.0f
#define INC_STEERING 3.0f
#define INC_SPEED 0.05f
GLfloat xpos, zpos, direction;

static GLfloat spin = 0.0;
static GLfloat nachphai = 110.0;
static GLfloat nachtrai = 100.0;
static GLfloat khuyphai = 55.0;
static GLfloat khuytrai = 55.0;
static GLfloat tayphai = 50.0;
static GLfloat taytrai = 75.0;

float robot2_x = -70.0;
float robot2_y = 16.0;
float robot2_z = 10.0;
float robot2_bodyY = 0.0;
float robot2_nachphai = 0.0;
float robot2_tayphai = 0.0;
float robot2_khuyphai = 0.0;
float robot2_nachtrai = 0.0;
float robot2_taytrai = 0.0;
float robot2_khuytrai = 0.0;
float robot2_legAngle = 0.0;
// Biến toàn cục
bool isRobot2Moving = false;
float robot2_angle = 0.0f;
float robot2_radius = 20.0f;
float robot2_speed = 0.02f;
float robot2_centerX = 0.0f;
float robot2_centerZ = 0.0f;
float robot2_initialX = 0.0f;
float robot2_initialZ = 0.0f;
float robot2_initialAngle = 135.0f;
float robot2_runAnimation = 0.0f;
GLfloat speed, steering;
int amthanh = 0;
bool lightOn = false;
bool rearLightOn = false;
bool isBraking = false;
bool xinhanTraiOn = false;
bool xinhanPhaiOn = false;
bool isBright = false;
bool headlightOn = true;
bool xinhanFlash = true;
int flashCounter = 0;
GLfloat headlightIntensity = 1.0f;
float windmill_rotation = 0.0;


#define MAX_RAIN 1000

struct RainDrop {
    float x, y, z;
    float speed;
};

RainDrop rain[MAX_RAIN];

const float RADIUS_WHEEL = 3.0f;
// các hàm chuyển đổi độ
GLfloat degrees(GLfloat a)
{
    return a * 180.0f / PI;
}

GLfloat radians(GLfloat a)
{
    return a * PI / 180.0f;
}

GLfloat angleSum(GLfloat a, GLfloat b)
{
    a += b;
    if (a < 0) return a + 2 * PI;
    else if (a > 2 * PI) return a - 2 * PI;
    else return a;
}
// cập nhật giá trị  khi xe di chuyển
void updateScene()
{
    GLfloat xDelta, zDelta;
    GLfloat rotation;
    GLfloat sin_steering, cos_steering;

    if (-INC_SPEED < speed && speed < INC_SPEED)
        return;

    xDelta = speed * cos(radians(direction + steering));
    zDelta = speed * sin(radians(direction + steering));
    xpos += xDelta;
    zpos -= zDelta;

    // Giới hạn showroom
    float room_min_x = -169.0f;
    float room_max_x = 169.0f;
    float room_min_z = -169.0f;
    float room_max_z = 169.0f;

    // Xử lý va chạm mềm (chạm = dừng)
    bool collided = false;

    if (xpos < room_min_x) {
        xpos = room_min_x;
        collided = true;
    }
    if (xpos > room_max_x) {
        xpos = room_max_x;
        collided = true;
    }
    if (zpos < room_min_z) {
        zpos = room_min_z;
        collided = true;
    }
    if (zpos > room_max_z) {
        zpos = room_max_z;
        collided = true;
    }

    if (collided) {
        speed = 0.0f; // Dừng lại nếu va chạm
    }

    //Cập nhật hướng quay
    sin_steering = sin(radians(steering));
    cos_steering = cos(radians(steering));

    rotation = atan2(speed * sin_steering, BIKE_LENGTH + speed * cos_steering);
    direction = degrees(angleSum(radians(direction), rotation));

    // Quay bánh xe

    spin += degrees(speed / RADIUS_WHEEL); // góc = s / r * (180 / pi)
    if (spin > 360.0f) spin -= 360.0f;
}

// texture
//unsigned int texName;
unsigned int matVanTocTex;
unsigned int denXeTex;
unsigned int logoTex;
unsigned int texBienso;
unsigned int texAo;
unsigned int texAo2;
unsigned int texAo3;
unsigned int grass;
unsigned int san;
unsigned int tuong;
GLint cubemap[6];
// giá trị báo để tắt nền và trục tọa độ
int Flag1 = 0, Flag2 = 0, FlagShadow = 0;
// hàm loadtexture sử dụng thư viện stbi
void LoadTexture(const char* filename, unsigned int& texName) {
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glGenTextures(1, &texName);
    glBindTexture(GL_TEXTURE_2D, texName);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);

    //const char* file = "matDoVantoc24.bmp";
    int width = 50, height = 50, channels = 0;
    unsigned char* image = stbi_load(filename, &width, &height, &channels, 0);
    stbi_set_flip_vertically_on_load(true);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, image);
    stbi_image_free(image);
}

// hàm loadtexture thủ công
GLuint loadimage(const char* fileName)
{
    FILE* file;
    unsigned char header[54], * data;
    unsigned int dataPos, size, width, height;
#pragma warning(disable:4996)
    file = fopen(fileName, "rb");
    if (!file) {
        perror("Error opening file");
        return 0;
    }
    fread(header, 1, 54, file);
    dataPos = *(int*)&(header[0x0A]);
    size = *(int*)&(header[0x22]);
    width = *(int*)&(header[0x12]);
    height = *(int*)&(header[0x16]);
    if (size == NULL)
        size = width * height * 3;
    if (dataPos == NULL)
        dataPos = 54;
    data = new unsigned char[size];
    fread(data, 1, size, file);
    fclose(file);
    GLuint texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_BGR_EXT, GL_UNSIGNED_BYTE, data);
    return texture;
}

// test cam
GLfloat camx = 40.0f, camy = 30.0f, camz = 60.0f;


// camera attributes
float viewerPosition[3] = { 0.0, 0.0, -20.0 };
float viewerDirection[3] = { 0.0, 0.0, 0.0 };
float viewerUp[3] = { 0.0, 1.0, 0.0 };

// rotation values for the navigation
float navigationRotation[3] = { 0.0, 0.0, 0.0 };
int mousePressedX = 0, mousePressedY = 0;
float lastXOffset = 0.0, lastYOffset = 0.0, lastZOffset = 0.0;
// mouse button states
int leftMouseButtonActive = 0, middleMouseButtonActive = 0, rightMouseButtonActive = 0;
// modifier state


//
void reset(void);
// hàm init các giá trị texture côt để tối ưu hiệu năng
void init(void) {
    reset();
    texBienso = loadimage("bienso.bmp");
    LoadTexture("robot2.bmp", texAo2);
    LoadTexture("robot3.bmp", texAo3);
    LoadTexture("robot1.bmp", texAo);
    LoadTexture("grass_1.bmp", grass);
    LoadTexture("tuong.bmp", tuong);
    LoadTexture("san.bmp", san);
    LoadTexture("matDoVantoc24.bmp", matVanTocTex);
    LoadTexture("logo.bmp", logoTex);
    for (int i = 0; i < MAX_RAIN; i++) {
        rain[i].x = (rand() % 221) - 110;
        rain[i].y = (rand() % 20) + 130.0f;
        rain[i].z = (rand() % 221) - 110;
        rain[i].speed = (rand() % 5 + 5) / 10.0f;
    }
}

GLfloat lightPosition[4] = { 10,10,10,0 };
// hàm thiết lập độ sáng và màu của nguồn sáng (light0)
void lighting() {
    glClearColor(0.2, 0.2, 0.2, 1.0);
    GLfloat light_directional[] = { 1.0, 1.0, 1.0, 1.0 };
    GLfloat light_diffuse[] = { 0.8, 0.8, 0.8, 1.0 };
    GLfloat light_ambient[] = { 0.2, 0.2, 0.2, 1.0 };
    GLfloat light_positional[] = { 10.0, 10.0, 10.0, 1.0 };

    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, light_ambient);
    glLightfv(GL_LIGHT0, GL_POSITION, light_positional);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, light_diffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, light_directional);

    glEnable(GL_LIGHT0);
    glEnable(GL_DEPTH_TEST);
    if (lightOn) glEnable(GL_LIGHT1); else glDisable(GL_LIGHT1); // Đèn pha
    if (xinhanPhaiOn) {
        glEnable(GL_LIGHT2);
        glEnable(GL_LIGHT4);
    }
    else {
        glDisable(GL_LIGHT2);
        glDisable(GL_LIGHT4);
    }
    if (xinhanTraiOn) {
        glEnable(GL_LIGHT3);
        glEnable(GL_LIGHT5);
    }
    else {
        glDisable(GL_LIGHT3);
        glDisable(GL_LIGHT5);
    }
    glEnable(GL_LIGHTING);
    glEnable(GL_NORMALIZE);
}

// hàm vẽ trục tọa độ
void DrawCoordinate()
{
    glDisable(GL_LIGHTING);
    glBegin(GL_LINES);
    glColor3f(1.0, 0.0, 0.0); // red x
    glVertex3f(-20.0, 0.0, 0.0);
    glVertex3f(20.0, 0.0, 0.0);
    glEnd();

    glBegin(GL_LINES);
    glColor3f(0.0, 1.0, 0.0); // green y
    glVertex3f(0.0, -20.0, 0.0);
    glVertex3f(0.0, 20.0, 0.0);
    glEnd();

    glBegin(GL_LINES);
    glColor3f(0.0, 0.0, 1.0); // blue z
    glVertex3f(0.0, 0.0, -20.0);
    glVertex3f(0.0, 0.0, 20.0);
    glEnd();

    glEnable(GL_LIGHTING);
}
// viet chu len man hinh ở trong rendersence2
void writeText(float x, float y, float z, char* string)
{

    glDisable(GL_TEXTURE_2D);
    glDisable(GL_LIGHTING);
    glColor3f(1, 1, 1);

    glRasterPos3f(x, y, z);
    while (*string)
        glutBitmapCharacter(GLUT_BITMAP_TIMES_ROMAN_24, *string++);
    glEnable(GL_LIGHTING);
}
// cung la ham viet chu nhung cho man hinh bat dau và màn hinh operation
void bitmap_output(float x, float y, float z, const char* string1)
{
    glRasterPos3f(x, y, z);
    while (*string1)
        glutBitmapCharacter(GLUT_BITMAP_TIMES_ROMAN_24, *string1++);
}
//
void suongmu() {
    //Color of the fog : grey fog
    float fogColor[] = { 0.5f, 0.5f, 0.5f, 1.0f };
    glFogfv(GL_FOG_COLOR, fogColor);
    /*
     * Select the fog mode
     *     GL_EXP, GL_EXP2 or GL_LINEAR
     */
    glFogi(GL_FOG_MODE, GL_EXP);

    glFogf(GL_FOG_DENSITY, 0.006f);

    glHint(GL_FOG_HINT, GL_DONT_CARE);

    //enable the fog mode
    glEnable(GL_FOG);

    //Clearing color equal to the fog color
    glClearColor(fogColor[0], fogColor[1], fogColor[2], 0.0f);
}

enum {
    X, Y, Z, W
};
enum {
    A, B, C, D
};
/* Create a matrix that will project the desired shadow. */
void
shadowMatrix(GLfloat shadowMat[4][4],
    GLfloat groundplane[4],
    GLfloat lightpos[4])
{
    GLfloat dot;

    /* Find dot product between light position vector and ground plane normal. */
    dot = groundplane[X] * lightpos[X] +
        groundplane[Y] * lightpos[Y] +
        groundplane[Z] * lightpos[Z] +
        groundplane[W] * lightpos[W];

    shadowMat[0][0] = dot - lightpos[X] * groundplane[X];
    shadowMat[1][0] = 0.f - lightpos[X] * groundplane[Y];
    shadowMat[2][0] = 0.f - lightpos[X] * groundplane[Z];
    shadowMat[3][0] = 0.f - lightpos[X] * groundplane[W];

    shadowMat[X][1] = 0.f - lightpos[Y] * groundplane[X];
    shadowMat[1][1] = dot - lightpos[Y] * groundplane[Y];
    shadowMat[2][1] = 0.f - lightpos[Y] * groundplane[Z];
    shadowMat[3][1] = 0.f - lightpos[Y] * groundplane[W];

    shadowMat[X][2] = 0.f - lightpos[Z] * groundplane[X];
    shadowMat[1][2] = 0.f - lightpos[Z] * groundplane[Y];
    shadowMat[2][2] = dot - lightpos[Z] * groundplane[Z];
    shadowMat[3][2] = 0.f - lightpos[Z] * groundplane[W];

    shadowMat[X][3] = 0.f - lightpos[W] * groundplane[X];
    shadowMat[1][3] = 0.f - lightpos[W] * groundplane[Y];
    shadowMat[2][3] = 0.f - lightpos[W] * groundplane[Z];
    shadowMat[3][3] = dot - lightpos[W] * groundplane[W];

}
/* Find the plane equation given 3 points. */
void
findPlane(GLfloat plane[4],
    GLfloat v0[3], GLfloat v1[3], GLfloat v2[3])
{
    GLfloat vec0[3], vec1[3];

    /* Need 2 vectors to find cross product. */
    vec0[X] = v1[X] - v0[X];
    vec0[Y] = v1[Y] - v0[Y];
    vec0[Z] = v1[Z] - v0[Z];

    vec1[X] = v2[X] - v0[X];
    vec1[Y] = v2[Y] - v0[Y];
    vec1[Z] = v2[Z] - v0[Z];

    /* find cross product to get A, B, and C of plane equation */
    plane[A] = vec0[Y] * vec1[Z] - vec0[Z] * vec1[Y];
    plane[B] = -(vec0[X] * vec1[Z] - vec0[Z] * vec1[X]);
    plane[C] = vec0[X] * vec1[Y] - vec0[Y] * vec1[X];

    plane[D] = -(plane[A] * v0[X] + plane[B] * v0[Y] + plane[C] * v0[Z]);

}
static GLfloat floorVertices[4][3] = {
  { -180.0, 0.0, 180.0 },
  { 180.0, 0.0, 180.0 },
  { 180.0, 0.0, -180.0 },
  { -180.0, 0.0, -180.0 },
};

static GLfloat floorPlane[4];
static GLfloat floorShadow[4][4];


void draw_moto(int flagShadow) {
    FlagShadow = flagShadow;

    glPushMatrix();
    glTranslatef(0, 10.5, 0); // nâng xe lên cao
    glTranslatef(xpos, 0.0f, zpos);        // di chuyển xe
    glRotatef(direction, 0.0f, 1.0f, 0.0f); // quay thân xe

    // ==== ĐÈN PHA (đặt theo đầu xe) ====
    glPushMatrix();
    glTranslatef(4.0, 1.5, 0); // vị trí đầu xe
    glRotatef((GLfloat)steering, 0.0, 1.0, 0.0); // xoay đầu xe

    if (lightOn) {
        glEnable(GL_LIGHT1);

        // Thiết lập thuộc tính ánh sáng
        GLfloat light_diffuse[] = { 1.0f, 1.0f, 0.8f, 1.0f };
        GLfloat light_specular[] = { 1.0f, 1.0f, 0.8f, 1.0f };
        GLfloat light_ambient[] = { 0.1f, 0.1f, 0.1f, 1.0f };

        glLightfv(GL_LIGHT1, GL_DIFFUSE, light_diffuse);
        glLightfv(GL_LIGHT1, GL_SPECULAR, light_specular);
        glLightfv(GL_LIGHT1, GL_AMBIENT, light_ambient);

        // Đèn đặt ngay vị trí đầu xe sau khi transform
        GLfloat position[] = { 0.0f, 0.0f, 0.0f, 1.0f };
        GLfloat direction[] = { 1.0f, 0.0f, 0.0f }; // chiếu dọc trục X của đầu xe

        glLightfv(GL_LIGHT1, GL_POSITION, position);
        glLightfv(GL_LIGHT1, GL_SPOT_DIRECTION, direction);

        glLightf(GL_LIGHT1, GL_SPOT_CUTOFF, 30.0f);
        glLightf(GL_LIGHT1, GL_SPOT_EXPONENT, 5.0f);
    }
    else {
        glDisable(GL_LIGHT1);
    }

    if (xinhanTraiOn) {
        glEnable(GL_LIGHT1);

        // Thiết lập thuộc tính ánh sáng
        GLfloat light_diffuse[] = { 1.0f, 1.0f, 0.8f, 1.0f };
        GLfloat light_specular[] = { 1.0f, 1.0f, 0.8f, 1.0f };
        GLfloat light_ambient[] = { 0.1f, 0.1f, 0.1f, 1.0f };

        glLightfv(GL_LIGHT1, GL_DIFFUSE, light_diffuse);
        glLightfv(GL_LIGHT1, GL_SPECULAR, light_specular);
        glLightfv(GL_LIGHT1, GL_AMBIENT, light_ambient);
    }
    else {
        glDisable(GL_LIGHT1);
    }

    if (xinhanPhaiOn) {
        glEnable(GL_LIGHT1);

        // Thiết lập thuộc tính ánh sáng
        GLfloat light_diffuse[] = { 1.0f, 1.0f, 0.8f, 1.0f };
        GLfloat light_specular[] = { 1.0f, 1.0f, 0.8f, 1.0f };
        GLfloat light_ambient[] = { 0.1f, 0.1f, 0.1f, 1.0f };

        glLightfv(GL_LIGHT1, GL_DIFFUSE, light_diffuse);
        glLightfv(GL_LIGHT1, GL_SPECULAR, light_specular);
        glLightfv(GL_LIGHT1, GL_AMBIENT, light_ambient);
    }
    else {
        glDisable(GL_LIGHT1);
    }

    // Vẽ đầu xe (đèn pha)
    fulldauxe(FlagShadow, matVanTocTex, spin);
    glPopMatrix();

    // ==== Vẽ thân xe ====
    glPushMatrix();
    fullThanXe(FlagShadow, logoTex, texBienso, spin);
    glPopMatrix();

    // ==== Vẽ 2 robot trên xe ====
    glPushMatrix();
    glTranslatef(-3, 8.5, 0);
    robot(nachphai, tayphai, khuyphai, nachtrai, taytrai, khuytrai, FlagShadow, texAo);

    glTranslatef(-9, 10, 0);
    toMau(qaGrey, qaGrey, qaWhite, 128.0, qaLowAmbient);
    robot3(nachphai, 50, khuyphai, nachtrai, 75, khuytrai, FlagShadow, texAo3);
    glPopMatrix();

    // Vẽ robot cổ vũ
    glPushMatrix();
    robot2(robot2_nachphai, robot2_tayphai, robot2_khuyphai, robot2_nachtrai, robot2_taytrai, robot2_khuytrai, robot2_legAngle, FlagShadow, texAo2);
    glPopMatrix();

    glPushMatrix();
    drawWindmill(FlagShadow);
    glPopMatrix();

    glColor3f(0.7f, 0.7f, 1.0f);
    glBegin(GL_LINES);
    for (int i = 0; i < MAX_RAIN; i++) {
        glVertex3f(rain[i].x, rain[i].y, rain[i].z);
        glVertex3f(rain[i].x, rain[i].y - 0.5f, rain[i].z);
    }
    glEnd();

    glPopMatrix(); // kết thúc hệ trục xe
}


void DrawShadow() {
    shadowMatrix(floorShadow, floorPlane, lightPosition);

    //glEnable(GL_BLEND);
    glEnable(GL_COLOR_MATERIAL);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_POLYGON_OFFSET_FILL);
    glDisable(GL_LIGHTING);  /* Force the 50% black. */
    glColor4f(0.0, 0.0, 0.0, 0.5);

    glPushMatrix();
    /* Project the shadow. */
    glMultMatrixf((GLfloat*)floorShadow);
    glPushMatrix();
    draw_moto(1);
    glPopMatrix();

    glPopMatrix();
    glDisable(GL_COLOR_MATERIAL);
    //glDisable(GL_BLEND);
    glEnable(GL_LIGHTING);
}

void DrawFlection() {
    // test 
    glEnable(GL_COLOR_MATERIAL);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_STENCIL_TEST);
    glColorMask(0, 0, 0, 0);
    glDisable(GL_DEPTH_TEST);
    glStencilFunc(GL_ALWAYS, 1, 1);

    glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);

    glEnable(GL_CULL_FACE);
    glCullFace(GL_FRONT);
    draw_ground(grass);
    glColorMask(1, 1, 1, 1);
    glEnable(GL_DEPTH_TEST);

    glStencilFunc(GL_EQUAL, 1, 1);
    glStencilOp(GL_KEEP, GL_KEEP, GL_KEEP);

    glPushMatrix();
    glScalef(1, -1, 1);
    draw_moto(0);
    glPopMatrix();

    glDisable(GL_STENCIL_TEST);


    glEnable(GL_BLEND);
    glColor4f(1, 1, 1, 0.7f);
    draw_ground(grass);
    glDisable(GL_BLEND);
    glDisable(GL_CULL_FACE);
    glDisable(GL_COLOR_MATERIAL);

}
// hàm hiển thị xe máy
void rendenScene2() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
    glEnable(GL_NORMALIZE);
    glEnable(GL_AUTO_NORMAL);

    for (int i = 0; i < 2; i++) {
        if (i == 0) {
            glShadeModel(GL_FLAT);
        }
        else {
            glShadeModel(GL_SMOOTH);
        }
    }
    lighting();
    glEnable(GL_DEPTH_TEST);
    // camera hover
    glTranslatef(viewerPosition[0], viewerPosition[1], viewerPosition[2]);
    glRotatef(navigationRotation[0], 1.0f, 0.0f, 0.0f);
    glRotatef(navigationRotation[1], 0.0f, 1.0f, 0.0f);

    // cây
    glPushMatrix(); glTranslatef(-120, 0, 120); drawTree(); glPopMatrix();
    glPushMatrix(); glTranslatef(120, 0, 120); drawTree(); glPopMatrix();
    glPushMatrix(); glTranslatef(0, 0, 120); drawTree(); glPopMatrix();
    glPushMatrix(); glTranslatef(0, 0, -120); drawTree(); glPopMatrix();
    glPushMatrix(); glTranslatef(-120, 0, 0); drawTree(); glPopMatrix();
    glPushMatrix(); glTranslatef(120, 0, 0); drawTree(); glPopMatrix();
    glPushMatrix(); glTranslatef(-120, 0, -120); drawTree(); glPopMatrix();
    glPushMatrix(); glTranslatef(120, 0, -120); drawTree(); glPopMatrix();

    // ve xe
    glPushMatrix();
    draw_moto(0);
    glPopMatrix();
    // ve bong
    DrawShadow();
    // phan chieu
    DrawFlection();
    // ve truc toa do va ve showroom
    if (Flag1 == 0) {
        glPushMatrix();
        drawShowroom(tuong);
        glPopMatrix();
        if (Flag2 == 1) {
            DrawCoordinate();
        }
    }
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(camx, camy, camz, camx, 1.0, 0.0, 0.0, 1.0, 1.0);
    glutSwapBuffers();
}

// hàm hoạt động khi kích thước màn hình thay đổi
void reShape(int w, int h)
{
    glViewport(0, 0, (GLsizei)w, (GLsizei)h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0, (GLfloat)w / (GLfloat)h, 0.1, 800.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(camx, camy, camz, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);
}

// xu li motion chuot
void mouseMotionFunc(int x, int y) {

    float xOffset = 0.0, yOffset = 0.0, zOffset = 0.0;
    // rotatation
    if (leftMouseButtonActive) {

        navigationRotation[0] -= ((mousePressedY - y) * 180.0f) / 200.0f;
        navigationRotation[1] -= ((mousePressedX - x) * 180.0f) / 200.0f;

        mousePressedY = y;
        mousePressedX = x;

    }
    // panning
    else if (middleMouseButtonActive) {

        xOffset = (mousePressedX + x);
        if (!lastXOffset == 0.0) {
            viewerPosition[0] -= (xOffset - lastXOffset) / 8.0;
            viewerDirection[0] -= (xOffset - lastXOffset) / 8.0;
        }
        lastXOffset = xOffset;

        yOffset = (mousePressedY + y);
        if (!lastYOffset == 0.0) {
            viewerPosition[1] += (yOffset - lastYOffset) / 8.0;
            viewerDirection[1] += (yOffset - lastYOffset) / 8.0;
        }
        lastYOffset = yOffset;

    }
    // depth movement
    else if (rightMouseButtonActive) {
        zOffset = (mousePressedX + x);
        if (!lastZOffset == 0.0) {
            viewerPosition[2] -= (zOffset - lastZOffset) / 5.0;
            viewerDirection[2] -= (zOffset - lastZOffset) / 5.0;
        }
        lastZOffset = zOffset;
    }
    // }
}
/* các thao tác xử lý chuột */
void mouse(int button, int state, int x, int y)
{
    // get the mouse buttons
    if (button == GLUT_LEFT_BUTTON)
        if (state == GLUT_DOWN) {
            leftMouseButtonActive += 1;
        }
        else
            leftMouseButtonActive -= 1;
    else if (button == GLUT_MIDDLE_BUTTON)
        if (state == GLUT_DOWN) {
            middleMouseButtonActive += 1;
            lastXOffset = 0.0;
            lastYOffset = 0.0;
        }
        else
            middleMouseButtonActive -= 1;
    else if (button == GLUT_RIGHT_BUTTON)
        if (state == GLUT_DOWN) {
            rightMouseButtonActive += 1;
            lastZOffset = 0.0;
        }
        else
            rightMouseButtonActive -= 1;
    // if (altActive) {
    mousePressedX = x;
    mousePressedY = y;
    // }

}


void timer(int value) {
    // Cập nhật nhấp nháy mỗi 0.5 giây (giả sử 60 khung hình/giây)
    flashCounter++;
    if (flashCounter >= 30) { // 30 khung hình ~ 0.5 giây
        xinhanFlash = !xinhanFlash; // Đổi trạng thái nhấp nháy
        flashCounter = 0;
    }
    glutPostRedisplay();
    glutTimerFunc(8, timer, 0);
}

// hàm hoạt động khi không có hoạt động nào xảy ra
void idleFunc(void) {
    updateScene();
    static float danceTimer = 0.0;
    danceTimer += 0.016;

    // Tần số nhảy múa phụ thuộc vào tốc độ xe
    float danceSpeed = 10.0 + 2.0 * speed;
    float armDanceSpeed = 10.0 + 3.0 * speed;

    //robot Nhún nhảy thân
    robot2_bodyY = 0.7 * sin(danceTimer * danceSpeed);
    robot2_nachphai = 20.0 * sin(danceTimer * armDanceSpeed);
    robot2_tayphai = 20.0 * cos(danceTimer * armDanceSpeed);
    robot2_khuyphai = 20.0 * sin(danceTimer * armDanceSpeed);
    robot2_nachtrai = -20.0 * sin(danceTimer * armDanceSpeed);
    robot2_taytrai = -20.0 * cos(danceTimer * armDanceSpeed);
    robot2_khuytrai = -20.0 * sin(danceTimer * armDanceSpeed);
    robot2_legAngle = 15.0 * sin(danceTimer * danceSpeed);

    //cối xay gió quay
    windmill_rotation += (40.0 + 20.0 * speed) * 0.016; // Tốc độ quay phụ thuộc speed
    if (windmill_rotation > 360.0) windmill_rotation -= 360.0;

    for (int i = 0; i < MAX_RAIN; i++) {
        rain[i].y -= rain[i].speed;
        if (rain[i].y < 0.0f) {
            rain[i].x = (rand() % 221) - 110;
            rain[i].y = (rand() % 20) + 130.0f;
            rain[i].z = (rand() % 221) - 110;
            rain[i].speed = (rand() % 5 + 5) / 10.0f;
        }
    }

    if (isRobot2Moving) {
        robot2_angle += robot2_speed;
        if (robot2_angle > 2.0f * PI) {
            robot2_angle -= 2.0f * PI;
        }
        robot2_runAnimation += robot2_speed * 6.0f;
        if (robot2_runAnimation > 2.0f * PI) {
            robot2_runAnimation -= 2.0f * PI;
        }
        robot2_x = robot2_centerX + robot2_radius * cosf(robot2_angle);
        robot2_z = robot2_centerZ + robot2_radius * sinf(robot2_angle);
    }

    glutPostRedisplay();
}
// hàm sử dụng các phím mũi tên để di chuyển cam
void special(int key, int x, int y) // FUNCTION FOR CAM ZOOMING
{
    switch (key)
    {
    case GLUT_KEY_UP:
        camz -= 0.1f;
        break;
    case GLUT_KEY_DOWN:
        camz += 0.1f;
        break;
    case GLUT_KEY_LEFT:
        camx -= 0.1f;
        break;
    case GLUT_KEY_RIGHT:
        camx += 0.1f;
        break;
    }
    glutPostRedisplay();
}
// hàm reset xe về điểm ban đầu
void reset() {
    speed = steering = 0.0f;
    camx = 10.0, camy = 0.0, camz = 15.0;
    xpos = zpos = 0.0f;
    direction = 0.0f;
    PlaySound(NULL, 0, 0);
    amthanh = 0;
}
// man hinh bat dau
void welcome_window() // WELCOME WINDOW
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glClearColor(0, 0, 0, 0);
    glColor3f(1.0, 1.0, 1.0);
    bitmap_output(-3.75, 2, 0.50, "Bai Tap Lon Do Hoa May Tinh");
    bitmap_output(-3.75, 1.2, 0.50, "De Tai: Mo Phong Xe May Trong Moi Truong 3D Tuong Tac");

    bitmap_output(-3.75, -1.5, 0.50, "PLEASE PRESS M TO START");
    glutSwapBuffers();
    glFlush();
}
// man hinh gioi thieu cac mode su dung
void operations_window()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glClearColor(0, 0, 0, 0);
    glColor3f(1.0, 1.0, 1.0);
    bitmap_output(-7.5, 6, 0.50, "FUNCTIONS TO CONTROL THE MOTORBIKE");
    bitmap_output(-7.5, 4, 0.50, "1. RESET THE CAMERA - PRESS 'R' OR 'r'");
    bitmap_output(-7.5, 3, 0.50, "2. INCREASE BIKE SPEED - PRESS 'W' OR 'w'");
    bitmap_output(-7.5, 2, 0.50, "3. DECREASE BIKE SPEED - PRESS 'S' OR 's'");
    bitmap_output(-7.5, 1, 0.50, "4. TURN RIGHT - PRESS 'D' OR 'd'");
    bitmap_output(-7.5, 0, 0.50, "5. TURN LEFT - PRESS 'A' OR 'a'");
    bitmap_output(-7.5, -1, 0.50, "6. ZOOM IN - PRESS 'UP ARROW'");
    bitmap_output(-7.5, -2, 0.50, "7. ZOOM OUT - PRESS 'DOWN ARROW'");
    bitmap_output(-7.5, -3, 0.50, "8. MOVE CAMERA LEFT - PRESS 'LEFT ARROW'");
    bitmap_output(-7.5, -4, 0.50, "9. MOVE CAMERA RIGHT - PRESS 'RIGHT ARROW'");
    bitmap_output(-7.5, -5, 0.50, "10. USE LEFT MOUSE BUTTON TO CHANGE VIEW COORDINATES");
    bitmap_output(-7.5, -6, 0.50, "11. USE RIGHT MOUSE BUTTON TO ZOOM IN/OUT THE VIEW");
    bitmap_output(-7.5, -7, 0.50, "PLEASE PRESS C TO CONTINUE");
    glutSwapBuffers();
}
// key event
void key(unsigned char key, int x, int y) {
    switch (key) {
    case 27:
        exit(0);
        break;
    case 'G':
    case 'g':
        if (Flag1 == 0) Flag1 = 1;
        else Flag1 = 0;
        break;
    case 'V':
    case 'v':
        if (Flag2 == 0) Flag2 = 1;
        else Flag2 = 0;
        break;
    case 'R':
    case 'r':
        reset();
        break;
    case 'W':
    case 'w':
        //key up
        speed += INC_SPEED;
        break;
    case 'S':
    case 's':
        // key down
        speed -= INC_SPEED;
        isBraking = true;
        rearLightOn = true;
        break;
    case 'F':
    case 'f':
        if (speed > 0)
            speed -= INC_SPEED * 2; // hãm mạnh về 0
        else if (speed < 0)
            speed += INC_SPEED * 2;

        if (fabs(speed) < 0.05f)
            speed = 0.0f; // làm tròn về 0
        break;
    case 'A':
    case 'a':
        if (steering < HANDLE_LIMIT)
            steering += INC_STEERING;
        nachphai += 2;
        if (nachphai >= 130)
            nachphai = 130;
        tayphai += 2;
        if (tayphai >= 70)
            tayphai = 70;
        khuyphai += 3;
        if (khuyphai >= 85)
            khuyphai = 85;

        nachtrai += 2;
        if (nachtrai >= 120)
            nachtrai = 120;
        taytrai -= 3;
        if (taytrai <= 45)
            taytrai = 45;
        khuytrai += 1;
        if (khuytrai >= 60)
            khuytrai = 60;

        break;
    case 'D':
    case 'd':
        if (steering > -HANDLE_LIMIT)
            steering -= INC_STEERING;

        nachphai -= 2;
        if (nachphai <= 90)
            nachphai = 90;
        khuyphai -= 3;
        if (khuyphai <= 25)
            khuyphai = 25;
        tayphai -= 2;
        if (tayphai <= 30)
            tayphai = 30;

        nachtrai -= 2;
        if (nachtrai <= 80)
            nachtrai = 80;
        taytrai += 3;
        if (taytrai >= 105)
            taytrai = 105;
        khuytrai -= 1;
        if (khuytrai <= 40)
            khuytrai = 40;
        break;
    case 'M':
    case 'm':
        glutDisplayFunc(operations_window);
        break;
    case 'C':
    case 'c':
        glutDisplayFunc(rendenScene2);
        break;
    case 'l': case 'L':
        lightOn = !lightOn;
        if (!isBraking) {
            rearLightOn = lightOn;
        }
        break;
    case 'Z':
    case 'z':
        xinhanTraiOn = !xinhanTraiOn;
        xinhanPhaiOn = false;
        break;
    case 'X':
    case 'x':
        xinhanPhaiOn = !xinhanPhaiOn;
        xinhanTraiOn = false;
        break;
    case 'q':
    case 'Q':
        isRobot2Moving = !isRobot2Moving; // Bật/tắt chuyển động
        if (isRobot2Moving) {
            // Lưu vị trí và góc ban đầu
            robot2_initialX = robot2_x;
            robot2_initialZ = robot2_z;
            robot2_centerX = robot2_x;
            robot2_centerZ = robot2_z;
            robot2_angle = 0.0f;
            robot2_runAnimation = 0.0f;
        }
        else {
            // Trở về vị trí ban đầu
            robot2_x = robot2_initialX;
            robot2_z = robot2_initialZ;
            robot2_angle = 0.0f;
            robot2_runAnimation = 0.0f;
            robot2_legAngle = 0.0f;
        }
        break;
    }
    glutPostRedisplay();
}

void keyboardUpFunc(unsigned char key, int x, int y) {
    switch (key) {
    case 's':
    case 'S':
        isBraking = false;
        rearLightOn = lightOn;
        break;
    }
    glutPostRedisplay();
}

int main(int argc, char* argv[]) {
    glutInit(&argc, argv);
    GLfloat ambient[] = { 0.1f, 0.1f, 0.1f, 1.0f };
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, ambient);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(1366, 768);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Opengl Study");
    init();
    glutReshapeFunc(reShape);
    glutDisplayFunc(welcome_window);
    glutSpecialFunc(special);
    glutMouseFunc(mouse);
    glutMotionFunc(mouseMotionFunc);
    glutIdleFunc(idleFunc);
    glutKeyboardFunc(key);
    glutKeyboardUpFunc(keyboardUpFunc);
    glutSetCursor(GLUT_CURSOR_CROSSHAIR);
    glutTimerFunc(0, timer, 0);


    findPlane(floorPlane, floorVertices[1], floorVertices[2], floorVertices[3]);
    glutMainLoop();
    return 0;
}
