#ifndef _DEFINITIONS_H 
#define _DEFINITIONS_H
#include <windows.h>

#include <GL/glut.h>

#include <GL/gl.h>
#include <GL/glu.h>

#include <GL/freeglut.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#include<iostream>
using namespace std;

// gia tri cac mau
static GLfloat qaBlack[] = { 0,0,0,1.0 };
static GLfloat qaGreen[] = { 0,1.0,0,1.0 };
static GLfloat qaRed[] = { 1.0,0,0,1.0 };
static GLfloat qaBlue[] = { 0,0,1.0,1.0 };
static GLfloat qaBrown[] = { 0.55f, 0.27f, 0.07f, 1.0f };
static GLfloat qaYellow[] = { 1.0,1.0,0,1.0 };
static GLfloat qaFullAmbient[] = { 1.0,1.0,1.0,1.0 };
static GLfloat qaGrey[] = { 0.3,0.3,0.3,1.0 };
static GLfloat qaWhite[] = { 1.0,1.0,1.0,1.0 };
static GLfloat qaLowAmbient[] = { 0.1,0.1,0.1,1.0 };
static GLfloat qaTeal[] = { 0.0, 0.5, 0.5, 1.0 };

extern float speed;
// Biến cho robot thứ hai
extern float robot2_x, robot2_y, robot2_z;
extern float robot2_bodyY;
extern float robot2_nachphai, robot2_tayphai, robot2_khuyphai;
extern float robot2_nachtrai, robot2_taytrai, robot2_khuytrai;
extern float robot2_legAngle;
extern bool isRobot2Moving;
extern float robot2_angle;
extern float robot2_radius;
extern float robot2_speed;
extern float robot2_centerX;
extern float robot2_centerZ;
extern float robot2_initialX;
extern float robot2_initialZ;
extern float robot2_initialAngle;
extern float robot2_runAnimation;

extern float headlightIntensity;
extern bool lightOn;
extern bool rearLightOn;
extern bool xinhanTraiOn;
extern bool xinhanPhaiOn;
static float xinhanTimer = 0.0f;
extern bool xinhanFlash;
extern bool isBraking;

extern float windmill_rotation;

#endif