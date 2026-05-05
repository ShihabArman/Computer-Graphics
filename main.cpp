#include <windows.h>
#include <GL/glut.h>
#include <math.h>
#include <stdlib.h> // for randomness of rain, star


// starting points
float trainX = -120;
float cloudX = 0;
float birdX = -90;
float carX = 90; //orange
float car2X = -70; //blue
float car3X = 30; //green
float busX = 120;
float jeepX = -110;
float rainY = 50;
float boatX = -90;
float windmillAngle = 0;

//speed for each
float trainSpeed = 0.6;
float cloudSpeed = 0.05;
float birdSpeed = 0.3;
float carSpeed = 0.3; //orange
float car2Speed = 0.4; //blue
float car3Speed = 0.25; //green
float busSpeed = 0.20;
float jeepSpeed = 0.30;
float boatSpeed = 0.2;

bool nightMode = false;
bool rainMode = false;

void drawCircle(float cx, float cy, float r)
{
    glBegin(GL_POLYGON);
    for (int i = 0; i < 360; i++)
    {
        float angle = i * 3.1416 / 180;
        float x = cx + r * cos(angle);
        float y = cy + r * sin(angle);
        glVertex2f(x, y);
    }
    glEnd();
}

void drawRectangle(float x1, float y1, float x2, float y2)
{
    glBegin(GL_QUADS);
    glVertex2f(x1, y1);
    glVertex2f(x2, y1);
    glVertex2f(x2, y2);
    glVertex2f(x1, y2);
    glEnd();
}

void drawTriangle(float x1, float y1, float x2, float y2, float x3, float y3)
{
    glBegin(GL_TRIANGLES);
    glVertex2f(x1, y1);
    glVertex2f(x2, y2);
    glVertex2f(x3, y3);
    glEnd();
}

// background
void drawSky()
{
    if (nightMode == true)
        glColor3f(0.03, 0.05, 0.15);
    else
        glColor3f(0.45, 0.80, 1.00);

    drawRectangle(-100, -10, 100, 60);
}

void drawSunMoon()
{
    if (nightMode == true)
    {
        glColor3f(0.95, 0.95, 0.95);
        drawCircle(72, 43, 4.5);
    }
    else
    {
        glColor3f(1.0, 0.85, 0.0);
        drawCircle(72, 43, 5.5);
    }
}

void drawMountains()
{
    // back mountains
    glColor3f(0.45, 0.55, 0.60);
    drawTriangle(-100, -10, -65, 35, -30, -10);
    drawTriangle(-50, -10, -10, 39, 30, -10);
    drawTriangle(10, -10, 52, 36, 95, -10);

    // snow caps
    glColor3f(0.95, 0.95, 0.95);
    drawTriangle(-72, 26, -65, 35, -58, 26);
    drawTriangle(-18, 29, -10, 39, -2, 29);
    drawTriangle(44, 27, 52, 36, 60, 27);

    // front hills
    glColor3f(0.20, 0.45, 0.20);
    drawTriangle(-100, -10, -65, 18, -25, -10);
    drawTriangle(-35, -10, 12, 21, 56, -10);
    drawTriangle(30, -10, 68, 19, 100, -10);
}

void drawGround()
{
    if (nightMode == true)
        glColor3f(0.05, 0.20, 0.08);
    else
        glColor3f(0.18, 0.60, 0.18);

    drawRectangle(-100, -60, 100, -10);
}

// cloud
void drawCloud(float x, float y)
{
    glColor3f(1.0, 1.0, 1.0);
    drawCircle(x, y, 2.8);
    drawCircle(x + 3, y + 0.8, 3.5);
    drawCircle(x + 7, y, 2.8);
    drawRectangle(x - 0.5, y - 2.5, x + 7.5, y + 1);
}

void drawAllClouds()
{
    glPushMatrix();
    glTranslatef(cloudX, 0, 0);

    // simple moving clouds
    drawCloud(-90, 43);
    drawCloud(-72, 50);
    drawCloud(-62, 48.5);
    drawCloud(-45, 42);
    drawCloud(-30, 44.5);
    drawCloud(4, 50);
    drawCloud(22, 45);
    drawCloud(36, 42);
    drawCloud(54, 50);
    drawCloud(68, 47);
    drawCloud(96, 44);

    glPopMatrix();
}

void drawPineTree(float x, float y)
{
    glColor3f(0.35, 0.16, 0.05);
    drawRectangle(x - 1, y - 7, x + 1, y);

    glColor3f(0.02, 0.35, 0.10);
    drawTriangle(x - 5.5, y - 1, x, y + 9, x + 5.5, y - 1);
    drawTriangle(x - 4.5, y + 3.5, x, y + 12, x + 4.5, y + 3.5);
    drawTriangle(x - 3.5, y + 7.5, x, y + 14.5, x + 3.5, y + 7.5);
}


void drawRiverBehindStation()
{
    if (nightMode == true)
        glColor3f(0.02, 0.10, 0.20);
    else
        glColor3f(0.18, 0.58, 0.85);

    drawRectangle(-100, -9.5, 100, -15);

    // river banks
    glColor3f(0.10, 0.35, 0.10);
    drawRectangle(-100, -9.5, 100, -8.5);
    drawRectangle(-100, -15.5, 100, -14.5);
}

void drawBoat()
{
    glPushMatrix();
    glTranslatef(boatX, 0, 0);

    glColor3f(0.35, 0.15, 0.05);
    drawTriangle(-6, -11.2, -3, -13.8, 5.5, -13.8);
    drawTriangle(5.5, -13.8, 8.5, -11.2, -6, -11.2);

    glColor3f(0.95, 0.95, 0.95);
    drawTriangle(-0.5, -11.2, -0.5, -6.2, 5, -11.2);

    glColor3f(0.05, 0.05, 0.05);
    drawRectangle(-0.8, -11.2, -0.3, -5.8);

    glPopMatrix();
}

void drawFence()
{
    glColor3f(0.55, 0.30, 0.10);
    //vertical bars
    drawRectangle(-100, -14.5, -98.8, -7.5);
    drawRectangle(-92,-14.5, -90.8, -7.5);
    drawRectangle(-84, -14.5, -82.8, -7.5);
    drawRectangle(-76, -14.5, -74.8, -7.5);
    drawRectangle(-68, -14.5, -66.8, -7.5);
    drawRectangle(-60, -14.5, -58.8, -7.5);
    drawRectangle(-52, -14.5, -50.8, -7.5);
    drawRectangle(-44, -14.5, -42.8, -7.5);
    drawRectangle(-36, -14.5, -34.8, -7.5);
    drawRectangle(-28, -14.5, -26.8, -7.5);
    drawRectangle(-20, -14.5, -18.8, -7.5);
    drawRectangle(-12, -14.5, -10.8, -7.5);
    drawRectangle(-4, -14.5, -2.8, -7.5);
    drawRectangle(4, -14.5, 5.2, -7.5);
    drawRectangle(12, -14.5, 13.2, -7.5);
    drawRectangle(20, -14.5, 21.2, -7.5);
    drawRectangle(28, -14.5, 29.2, -7.5);
    drawRectangle(36, -14.5, 37.2, -7.5);
    drawRectangle(44, -14.5, 45.2, -7.5);
    drawRectangle(52, -14.5, 53.2, -7.5);
    drawRectangle(60, -14.5, 61.2, -7.5);
    drawRectangle(68, -14.5, 69.2, -7.5);
    drawRectangle(76, -14.5, 77.2, -7.5);
    drawRectangle(84, -14.5, 85.2, -7.5);
    drawRectangle(92, -14.5, 93.2, -7.5);

    // horizontal bars
    drawRectangle(-100, -11, 100, -10);
    drawRectangle(-100, -13.5, 100, -12.5);
}

void drawLampPost(float x)
{
    glColor3f(0.05, 0.05, 0.05);
    drawRectangle(x - 0.6, -24.5, x + 0.6, -8);

    if (nightMode == true)
    {
        glColor3f(1.0, 0.85, 0.25);
        drawCircle(x, -5.5, 2.2);
        glColor3f(1.0, 0.90, 0.35);
        drawTriangle(x - 5.5, -24.5, x, -5.5, x + 5.5, -24.5);
    }
    else
    {
        glColor3f(0.90, 0.90, 0.75);
        drawCircle(x, -5.5, 1.8);
    }
}

void drawSignal()
{
    glColor3f(0.05, 0.05, 0.05);
    drawRectangle(42, -25, 43.5, -7);
    drawRectangle(38.5, -8, 47, 4);

    glColor3f(0.15, 0.15, 0.15);
    drawCircle(42.8, 1.2, 1.8);
    drawCircle(42.8, -3, 1.8);

    glColor3f(1.0, 0.0, 0.0);
    drawCircle(42.8, 1.2, 1.2);
    glColor3f(0.0, 1.0, 0.0);
    drawCircle(42.8, -3, 1.2);
}

void drawPlatformDetails()
{
    glColor3f(0.45, 0.45, 0.45);
    drawRectangle(-100, -25, 100, -21);

    glColor3f(0.75, 0.75, 0.75);
    drawRectangle(-100, -21.5, 100, -20.5);

    drawLampPost(-65);
    drawLampPost(65);
    drawSignal();
}

void drawWindmill()
{
    glColor3f(0.45, 0.45, 0.45);
    drawTriangle(-91, -10, -87.5, -10, -89.2, 12);

    glPushMatrix();
    glTranslatef(-89.2, 12, 0);
    glRotatef(windmillAngle, 0, 0, 1);

    glColor3f(0.95, 0.95, 0.95);
    drawTriangle(0, 0, 1.2, 9, -1.2, 9);
    drawTriangle(0, 0, 9, -1.2, 9, 1.2);
    drawTriangle(0, 0, -1.2, -9, 1.2, -9);
    drawTriangle(0, 0, -9, 1.2, -9, -1.2);

    glPopMatrix();

    glColor3f(0.10, 0.10, 0.10);
    drawCircle(-89.2, 12, 1.2);
}


void drawTrees()
{
    drawPineTree(-85, -15);
    drawPineTree(-72, -16);
    drawPineTree(-56, -14.5);
    drawPineTree(62, -15);
    drawPineTree(76, -15.5);
    drawPineTree(90, -16);
}

void drawStation()
{
    // main station building
    glColor3f(0.78, 0.55, 0.32);
    drawRectangle(-28.5, -15.5, 28.5, 8.5);

    // side rooms
    glColor3f(0.68, 0.43, 0.23);
    drawRectangle(-39, -15.5, -28.5, 3.5);
    drawRectangle(28.5, -15.5, 39, 3.5);

// wall brick lines
    glColor3f(0.55, 0.32, 0.18);

    drawRectangle(-28.5, -12.5, 28.5, -12.1);
    drawRectangle(-39, -12.5, -28.5, -12.1);
    drawRectangle(28.5, -12.5, 39, -12.1);

    drawRectangle(-28.5, -9.0, 28.5, -8.6);
    drawRectangle(-39, -9.0, -28.5, -8.6);
    drawRectangle(28.5, -9.0, 39, -8.6);

    drawRectangle(-28.5, -5.5, 28.5, -5.1);
    drawRectangle(-39, -5.5, -28.5, -5.1);
    drawRectangle(28.5, -5.5, 39, -5.1);

    drawRectangle(-28.5, -2.0, 28.5, -1.6);
    drawRectangle(-39, -2.0, -28.5, -1.6);
    drawRectangle(28.5, -2.0, 39, -1.6);

    drawRectangle(-28.5, 1.5, 28.5, 1.9);
    drawRectangle(-39, 1.5, -28.5, 1.9);
    drawRectangle(28.5, 1.5, 39, 1.9);

    drawRectangle(-28.5, 5.0, 28.5, 5.4);
    drawRectangle(-39, 5.0, -28.5, 5.4);
    drawRectangle(28.5, 5.0, 39, 5.4);

    // big roof
    glColor3f(0.38, 0.04, 0.04);
    drawTriangle(-45, 6.5, 0, 20.5, 45, 6.5);
    drawRectangle(-43, 4.5, 43, 7.5);

    // roof border
    glColor3f(0.18, 0.02, 0.02);
    drawRectangle(-44, 3.8, 44, 5);

    // small top room
    glColor3f(0.70, 0.45, 0.25);
    drawRectangle(-9.5, 8.5, 9.5, 15.5);
    glColor3f(0.38, 0.04, 0.04);
    drawTriangle(-12, 15.5, 0, 21.5, 12, 15.5);

    // door
    glColor3f(0.22, 0.10, 0.04);
    drawRectangle(-5.5, -15.5, 5.5, 1.5);
    glColor3f(0.95, 0.80, 0.15);
    drawCircle(3.5, -7, 0.5);

    // windows
    if (nightMode == true)
        glColor3f(1.0, 0.85, 0.25);
    else
        glColor3f(0.65, 0.90, 1.0);

    // main windows
    drawRectangle(-23, -4, -13.5, 3.5);
    drawRectangle(13.5, -4, 23, 3.5);

    // side windows, left one fixed to match the right side properly
    drawRectangle(-36.5, -4, -31, 2.5);
    drawRectangle(31, -4, 36.5, 2.5);

    // pillars
    glColor3f(0.55, 0.35, 0.20);
    drawRectangle(-30, -15.5, -28, 6);
    drawRectangle(28, -15.5, 30, 6);
    drawRectangle(-7, -15.5, -5, 6);
    drawRectangle(5, -15.5, 7, 6);

    // sign board
    glColor3f(0.03, 0.03, 0.03);
    drawRectangle(-15, 9.2, 15, 13.8);

    glColor3f(1.0, 1.0, 1.0);
    glRasterPos2f(-10.5, 10.5); //used to write text
    char text[] = "HILL STATION";
    for (int i = 0; text[i] != '\0'; i++)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, text[i]);
}

void drawRailTrack()
{
    // stones under rail
    glColor3f(0.25, 0.25, 0.25);
    drawRectangle(-100, -34, 100, -25);

    // rails
    glColor3f(0.05, 0.05, 0.05);
    drawRectangle(-100, -27.5, 100, -26.5);
    drawRectangle(-100, -32.5, 100, -31.5);

    // sleepers
    glColor3f(0.35, 0.20, 0.08);

    drawRectangle(-100, -34, -95.5, -25);
    drawRectangle(-91, -34, -86.5, -25);
    drawRectangle(-82, -34, -77.5, -25);
    drawRectangle(-73, -34, -68.5, -25);
    drawRectangle(-64, -34, -59.5, -25);
    drawRectangle(-55, -34, -50.5, -25);
    drawRectangle(-46, -34, -41.5, -25);
    drawRectangle(-37, -34, -32.5, -25);
    drawRectangle(-28, -34, -23.5, -25);
    drawRectangle(-19, -34, -14.5, -25);
    drawRectangle(-10, -34, -5.5,  -25);
    drawRectangle(-1, -34, 3.5,   -25);
    drawRectangle(8, -34, 12.5, -25);
    drawRectangle(17, -34, 21.5, -25);
    drawRectangle(26, -34, 30.5, -25);
    drawRectangle(35, -34, 39.5, -25);
    drawRectangle(44, -34, 48.5, -25);
    drawRectangle(53, -34, 57.5, -25);
    drawRectangle(62, -34, 66.5, -25);
    drawRectangle(71, -34, 75.5, -25);
    drawRectangle(80, -34, 84.5, -25);
    drawRectangle(89, -34, 93.5, -25);
    drawRectangle(98, -34, 102.5, -25);
}

void drawTrain()
{
    glPushMatrix();
    glTranslatef(trainX, 0, 0);

    // engine body
    glColor3f(0.85, 0.05, 0.05);
    drawRectangle(-17, -23.5, 12, -12.5);

    // engine front
    glColor3f(0.60, 0.02, 0.02);
    drawRectangle(12, -22, 19, -14.5);

    // chimney
    glColor3f(0.05, 0.05, 0.05);
    drawRectangle(7, -12.5, 10.5, -7);

    // passenger coach
    glColor3f(0.05, 0.25, 0.75);
    drawRectangle(-48, -23.5, -19, -12.5);

    // windows
    if (nightMode == true)
        glColor3f(1.0, 0.90, 0.20);
    else
        glColor3f(0.75, 0.92, 1.0);

    drawRectangle(-44, -17.5, -38, -13.5);
    drawRectangle(-35, -17.5, -29, -13.5);
    drawRectangle(-26, -17.5, -21, -13.5);
    drawRectangle(-12, -17.5, -6, -13.5);
    drawRectangle(-3, -17.5, 3, -13.5);

    // wheels
    glColor3f(0.02, 0.02, 0.02);
    drawCircle(-42, -24, 2.5);
    drawCircle(-26, -24, 2.5);
    drawCircle(-10, -24, 2.5);
    drawCircle(8, -24, 2.5);
    drawCircle(15.5, -24, 2.2);

    // head light at night
    if (nightMode == true)
    {
        glColor3f(1.0, 1.0, 0.3);
        drawTriangle(19, -17, 31, -12.5, 31, -21.5);
    }

    glPopMatrix();
}

void drawCar()
{
    glPushMatrix();
    glTranslatef(carX, 0, 0); // right to left vehicle on lower road track

    // orange car, smaller than the bus
    glColor3f(0.95, 0.45, 0.05);
    drawRectangle(-6.5, -47.5, 6.5, -43.5);
    drawRectangle(-3.5, -43.5, 3.5, -40.5);

    glColor3f(0.70, 0.90, 1.0);
    drawRectangle(-2.8, -43, -0.3, -41);
    drawRectangle(0.8, -43, 3, -41);

    glColor3f(0.02, 0.02, 0.02);
    drawCircle(-3.8, -47.8, 1.6);
    drawCircle(3.8, -47.8, 1.6);

    glColor3f(0.55, 0.55, 0.55);
    drawCircle(-3.8, -47.8, 0.7);
    drawCircle(3.8, -47.8, 0.7);

    glColor3f(1.0, 1.0, 0.2);
    drawRectangle(6.3, -45.8, 7.5, -44.8);

    glPopMatrix();
}

void drawRoad()
{
    glColor3f(0.12, 0.12, 0.12);
    drawRectangle(-100, -52, 100, -39);

    glColor3f(1.0, 1.0, 1.0);

    drawRectangle(-95, -46, -86, -45);
    drawRectangle(-77, -46, -68, -45);
    drawRectangle(-59, -46, -50, -45);
    drawRectangle(-41, -46, -32, -45);
    drawRectangle(-23, -46, -14, -45);
    drawRectangle(-5,  -46,  4,  -45);
    drawRectangle(13,  -46, 22,  -45);
    drawRectangle(31,  -46, 40,  -45);
    drawRectangle(49,  -46, 58,  -45);
    drawRectangle(67,  -46, 76,  -45);
    drawRectangle(85,  -46, 94,  -45);
}

void drawBird(float x, float y)
{
    glColor3f(0.0, 0.0, 0.0);

}

void drawBirds()
{
    glPushMatrix();
    glTranslatef(birdX, 0, 0);
    drawBird(-30, 32);
    drawBird(-24, 35);
    drawBird(-18, 31.5);
    glPopMatrix();
}

void drawRain()
{
    if (rainMode == false)
        return;

    glColor3f(0.65, 0.80, 1.0);
    glBegin(GL_LINES);
    for (float x = -100; x <= 100; x = x + 5.5)
    {
        for (int y = -50; y <= 55; y = y + 12)
        {
            glVertex2f(x, y + rainY);
            glVertex2f(x - 1.8, y - 4.5 + rainY);
        }
    }
    glEnd();
}

void drawText()
{
    glColor3f(1.0, 1.0, 1.0);
    glRasterPos2f(-98, 54);
    char text[] = "Mountain Railway Station | N: Night | R: Rain | T: Stop Rain | F/S: Train Speed | ESC";
    for (int i = 0; text[i] != '\0'; i++)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, text[i]);
}

// road vehicles
void drawSmallCarBody(float x1, float y1, float x2, float y2)
{
    drawRectangle(x1, y1, x2, y2);
}

void drawSmallCarWindow(float x1, float y1, float x2, float y2)
{
    drawRectangle(x1, y1, x2, y2);
}

void drawSmallCarWheel(float x, float y)
{
    glColor3f(0.02, 0.02, 0.02);
    drawCircle(x, y, 1.4);
    glColor3f(0.55, 0.55, 0.55);
    drawCircle(x, y, 0.6);
}

void drawBlueCar()
{
    glPushMatrix();
    glTranslatef(car2X, 3.5, 0); // left to right vehicle on upper road track

    glColor3f(0.05, 0.25, 0.95);
    drawSmallCarBody(-6.8, -47.5, 6.8, -43.5);
    drawSmallCarBody(-3.5, -43.5, 3.2, -40.5);

    glColor3f(0.70, 0.92, 1.00);
    drawSmallCarWindow(-2.8, -43, -0.5, -41);
    drawSmallCarWindow(0.6, -43, 2.7, -41);

    drawSmallCarWheel(-3.8, -47.8);
    drawSmallCarWheel(3.8, -47.8);

    glColor3f(1.0, 1.0, 0.2);
    drawRectangle(6.6, -45.8, 7.8, -44.8);

    glPopMatrix();
}

void drawGreenCar()
{
    glPushMatrix();
    glTranslatef(car3X, 0, 0); // right to left vehicle on lower road track

    glColor3f(0.05, 0.65, 0.20);
    drawSmallCarBody(-6.6, -47.5, 7, -43.6);
    drawSmallCarBody(-3, -43.6, 3.8, -40.7);

    glColor3f(0.70, 0.92, 1.00);
    drawSmallCarWindow(-2.3, -43.1, 0.4, -41.2);
    drawSmallCarWindow(1.3, -43.1, 3.4, -41.2);

    drawSmallCarWheel(-3.6, -47.8);
    drawSmallCarWheel(4, -47.8);

    glColor3f(1.0, 1.0, 0.2);
    drawRectangle(6.8, -45.8, 8, -44.8);

    glPopMatrix();
}

void drawMountainBus()
{
    glPushMatrix();
    glTranslatef(busX, 0, 0);

    glColor3f(0.90, 0.15, 0.15);
    drawRectangle(-19, -47.8, 19, -39);

    glColor3f(0.98, 0.85, 0.10);
    drawRectangle(-18.5, -40.8, 18.5, -39);

    glColor3f(0.65, 0.90, 1.00);
    drawRectangle(-15.5, -45.6, -10.5, -40.8);
    drawRectangle(-8.5, -45.6, -3.5, -40.8);
    drawRectangle(-1.5, -45.6, 3.5, -40.8);
    drawRectangle(5.5, -45.6, 10.5, -40.8);
    drawRectangle(12.5, -45.6, 17, -40.8);

    glColor3f(0.02, 0.02, 0.02);
    drawCircle(-12.5, -48.2, 2.6);
    drawCircle(12.5, -48.2, 2.6);

    glColor3f(0.55, 0.55, 0.55);
    drawCircle(-12.5, -48.2, 1.1);
    drawCircle(12.5, -48.2, 1.1);

    glColor3f(1.0, 1.0, 0.2);
    drawRectangle(-20.2, -44, -18.5, -42.6);

    glPopMatrix();
}

void drawHillJeep()
{
    glPushMatrix();
    glTranslatef(jeepX, 3.5, 0);

    glColor3f(0.45, 0.25, 0.08);
    drawRectangle(-8, -47.5, 8, -43);

    glColor3f(0.20, 0.45, 0.10);
    drawRectangle(-3.5, -43, 4.5, -39.8);

    glColor3f(0.75, 0.93, 1.0);
    drawRectangle(-2.5, -42.5, 0.5, -40.2);
    drawRectangle(1.5, -42.5, 3.8, -40.2);

    glColor3f(0.02, 0.02, 0.02);
    drawCircle(-4.8, -47.8, 1.8);
    drawCircle(4.8, -47.8, 1.8);

    glColor3f(0.55, 0.55, 0.55);
    drawCircle(-4.8, -47.8, 0.8);
    drawCircle(4.8, -47.8, 0.8);

    glColor3f(1.0, 1.0, 0.2);
    drawRectangle(7.8, -45.5, 9.2, -44.5);

    glPopMatrix();
}

void drawAllRoadVehicles()
{

    drawHillJeep();
    drawBlueCar();
    drawGreenCar();
    drawCar();
    drawMountainBus();

}

void drawFlower(float x, float y)
{
    glColor3f(0.0, 0.45, 0.0);

    glColor3f(1.0, 0.2, 0.4);
    drawCircle(x, y + 2.3, 0.5);
    drawCircle(x - 0.6, y + 2, 0.5);
    drawCircle(x + 0.6, y + 2, 0.5);
}

void drawFlowerGarden()
{
    drawFlower(-92, -35);
    drawFlower(-88, -33);
    drawFlower(-84, -36);
    drawFlower(-80, -33.5);
    drawFlower(-76, -35);
    drawFlower(76, -34);
    drawFlower(80.5, -36);
    drawFlower(85, -33);
    drawFlower(89.5, -35.5);
    drawFlower(94, -34);
}

void drawDirectionBoard()
{
    glColor3f(0.30, 0.18, 0.05);
    drawRectangle(-92, -39, -90.5, -28.5);

    glColor3f(0.95, 0.75, 0.25);
    drawRectangle(-98.5, -28.5, -84, -24);

    glColor3f(0.05, 0.05, 0.05);
    glRasterPos2f(-96.5, -26.8);
    char t1[] = "HILL VIEW";
    for (int i = 0; t1[i] != '\0'; i++)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, t1[i]);

}

void drawFoodStall()
{
    glColor3f(0.55, 0.20, 0.05);
    drawRectangle(60, -37, 88, -24.5);

    glColor3f(0.95, 0.15, 0.15);
    drawTriangle(57, -24.5, 74, -15.5, 91, -24.5);

    glColor3f(0.90, 0.10, 0.10);
    drawRectangle(59.5, -25.8, 88.5, -23.8);

    glColor3f(1.0, 0.95, 0.60);
    drawRectangle(63.5, -33, 74, -27);
    drawRectangle(76.5, -33, 85, -27);

    glColor3f(0.35, 0.12, 0.03);
    drawRectangle(63.5, -37, 74, -33);
    drawRectangle(76.5, -37, 85, -33);

    glColor3f(1.0, 0.90, 0.35);
    drawRectangle(65, -25.7, 83, -23.9);

    glColor3f(0.05, 0.05, 0.05);
    glRasterPos2f(69, -25.3);
    char t2[] = "TEA STALL";
    for (int i = 0; t2[i] != '\0'; i++)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, t2[i]);

    glColor3f(0.95, 0.95, 0.90);
    drawRectangle(65.5, -35.2, 67.5, -33.5);
    drawRectangle(70, -35.2, 72, -33.5);
    drawRectangle(79, -35.2, 81, -33.5);
}

// display function
void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    drawSky();
    drawSunMoon();
    drawAllClouds();
    drawMountains();
    drawGround();
    drawRiverBehindStation();
    drawBoat();
    drawFence();
    drawWindmill();
    drawTrees();
    drawStation();
    drawRailTrack();
    drawPlatformDetails();
    drawTrain();
    drawRoad();
    drawAllRoadVehicles();
    drawFlowerGarden();
    drawDirectionBoard();
    drawFoodStall();
    drawBirds();
    drawRain();
    drawText();

    glFlush();
}

// Animation
void update(int value)
{
    trainX = trainX + trainSpeed;
    if (trainX > 130)
        trainX = -120;

    cloudX = cloudX + cloudSpeed;
    if (cloudX > 120)
        cloudX = -120;

    birdX = birdX + birdSpeed;
    if (birdX > 130)
        birdX = -100;

    // right to left vehicles
    carX = carX - carSpeed;
    if (carX < -120)
        carX = 120;

    // left to right vehicles
    car2X = car2X + car2Speed;
    if (car2X > 120)
        car2X = -120;

    car3X = car3X - car3Speed;
    if (car3X < -120)
        car3X = 120;

    busX = busX - busSpeed;
    if (busX < -130)
        busX = 130;

    jeepX = jeepX + jeepSpeed;
    if (jeepX > 130)
        jeepX = -130;


    boatX = boatX + boatSpeed;
    if (boatX > 120)
        boatX = -120;

    windmillAngle = windmillAngle + 3.0;
    if (windmillAngle > 360)
        windmillAngle = 0;


    rainY = rainY - 1.2;
    if (rainY < -12)
        rainY = 0;

    glutPostRedisplay();
    glutTimerFunc(25, update, 0);
}

// Keyboard
void handleKeypress(unsigned char key, int x, int y)
{
    switch (key)
    {
    case 27:
        exit(0);
        break;

    case 'n':
    case 'N':
        nightMode = !nightMode;
        break;

    case 'r':
    case 'R':
        rainMode = true;
        break;

    case 't':
    case 'T':
        rainMode = false;
        break;

    case 'f':
    case 'F':
        trainSpeed = trainSpeed + 1.0;
        break;

    case 's':
    case 'S':
        trainSpeed = trainSpeed - 1.0;
        if (trainSpeed < 1.0)
            trainSpeed = 1.0;
        break;
    }

    glutPostRedisplay();
}

// initialization
void init()
{
    glClearColor(0.45, 0.80, 1.0, 1.0);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-100, 100, -60, 60);
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(1200, 700);
    glutInitWindowPosition(100, 50);
    glutCreateWindow("Scene 4 - Mountain Railway Station");
    init();
    glutDisplayFunc(display);
    glutKeyboardFunc(handleKeypress);
    glutTimerFunc(0, update, 0);

    glutMainLoop();
    return 0;
}
