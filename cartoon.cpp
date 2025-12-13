#include <windows.h>
#include <GL/glut.h>
#include <cmath>
#include <stdlib.h>
#include <time.h>

// global for animation
float boyX = -400.0f;
float waveOffset = 0.0f;
int boyLegPhase = 0;


void putPixel(int x, int y) {
    glVertex2i(x, y);
}

// DDA line drawing
void drawLineDDA(int x1, int y1, int x2, int y2) {
    int dx = x2 - x1;
    int dy = y2 - y1;

    // steps we need
    int steps = abs(dx) > abs(dy) ? abs(dx) : abs(dy);

    if(steps == 0) return;

    float xInc = (float)dx / steps;
    float yInc = (float)dy / steps;

    float x = x1;
    float y = y1;

    glBegin(GL_POINTS);
    for (int i = 0; i <= steps; i++) {
        putPixel(round(x), round(y));
        x += xInc;
        y += yInc;
    }
    glEnd();
}

// bresenham
void drawLineBresenham(int x1, int y1, int x2, int y2) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;
    int err = dx - dy;

    glBegin(GL_POINTS);
    while (true) {
        putPixel(x1, y1);

        if (x1 == x2 && y1 == y2) break;

        int e2 = 2 * err;
        if (e2 > -dy) {
            err -= dy;
            x1 += sx;
        }
        if (e2 < dx) {
            err += dx;
            y1 += sy;
        }
    }
    glEnd();
}

// midpoint circle - draws circle outline
void drawCircleMidpoint(int xc, int yc, int r) {
    int x = 0;
    int y = r;
    int p = 1 - r;

    glBegin(GL_POINTS);
    while (x <= y) {

        putPixel(xc + x, yc + y);
        putPixel(xc - x, yc + y);
        putPixel(xc + x, yc - y);
        putPixel(xc - x, yc - y);
        putPixel(xc + y, yc + x);
        putPixel(xc - y, yc + x);
        putPixel(xc + y, yc - x);
        putPixel(xc - y, yc - x);

        x++;
        if (p < 0) {
            p += 2 * x + 1;
        } else {
            y--;
            p += 2 * (x - y) + 1;
        }
    }
    glEnd();
}

// fill a circle by drawing horizontal lines
void fillCircle(float xc, float yc, float r) {
    int radius = (int)r;
    int xcInt = (int)xc;
    int ycInt = (int)yc;

    // draw horizontal lines for each y
    for (int y = -radius; y <= radius; y++) {
        int xval = (int)sqrt(radius * radius - y * y);
        if(xval > 0) {
            drawLineBresenham(xcInt - xval, ycInt + y, xcInt + xval, ycInt + y);
        }
    }
}

// fill ellipse
void fillEllipse(float xc, float yc, float rx, float ry) {
    int rxInt = (int)rx;
    int ryInt = (int)ry;
    int xcInt = (int)xc;
    int ycInt = (int)yc;

    if(ryInt == 0) return;

    for (int y = -ryInt; y <= ryInt; y++) {
        float temp = 1.0f - (float)(y * y) / (ryInt * ryInt);
        if(temp >= 0) {
            int xval = (int)(rxInt * sqrt(temp));
            drawLineBresenham(xcInt - xval, ycInt + y, xcInt + xval, ycInt + y);
        }
    }
}

// simple rectangle fill
void fillRect(float x1, float y1, float x2, float y2) {
    int x1Int = (int)x1;
    int y1Int = (int)y1;
    int x2Int = (int)x2;
    int y2Int = (int)y2;


    for (int y = y1Int; y <= y2Int; y++) {
        drawLineBresenham(x1Int, y, x2Int, y);
    }
}


void drawLine(float x1, float y1, float x2, float y2) {
    drawLineDDA((int)x1, (int)y1, (int)x2, (int)y2);
}

// gradient sky for sunset
void drawSunsetSky() {
    for (int y = 500; y >= -500; y -= 4) {  // bigger steps = faster
        float ratio = (float)(y + 500) / 1000.0f;
        glColor3f(0.9f - ratio * 0.5f, 0.6f - ratio * 0.3f, 0.4f - ratio * 0.3f);
        fillRect(-500, y, 500, y + 4);
    }
}

// sun in the background
void drawSunsetSun() {
    glColor3f(1.0f, 0.7f, 0.3f);
    fillCircle(-320, 350, 70);
    glColor3f(1.0f, 0.85f, 0.4f);
    fillCircle(-320, 350, 55);
}

// forest ground
void drawForestGround() {
    // dark green at bottom
    for (int y = -500; y <= -250; y += 4) {
        glColor3f(0.15f, 0.25f, 0.15f);
        fillRect(-500, y, 500, y + 4);
    }


    for (int y = -250; y <= -50; y += 4) {
        float ratio = (float)(y + 250) / 200.0f;
        glColor3f(0.2f + ratio * 0.05f, 0.35f + ratio * 0.1f, 0.2f + ratio * 0.05f);
        fillRect(-500, y, 500, y + 4);
    }
}

// hills
void drawDistantHills() {
    glColor3f(0.4f, 0.35f, 0.3f);

    // left hill
    for (int y = 100; y <= 200; y++) {
        int x1 = -500 + (y - 100);
        int x2 = -300 - (y - 100);
        drawLineBresenham(x1, y, x2, y);
    }

    // right hill
    for (int y = 100; y <= 180; y++) {
        int x1 = 200 + (y - 100) * 100 / 80;
        int x2 = 400 - (y - 100) * 100 / 80;
        drawLineBresenham(x1, y, x2, y);
    }
}

// draw tree with trunk and leaves
void drawForestTree(float x, float y, float size, int depth) {
    // trunk
    if (depth == 0) glColor3f(0.25f, 0.15f, 0.1f);
    else glColor3f(0.35f, 0.22f, 0.15f);
    fillRect(x - size * 4, y, x + size * 4, y + size * 35);


    glColor3f(0.4f, 0.28f, 0.2f);
    fillRect(x - size * 2, y, x, y + size * 35);

    // leaves
    if (depth == 0) {
        // background trees
        glColor3f(0.1f, 0.3f, 0.1f);
        fillCircle(x - size * 8, y + size * 32, size * 12);
        glColor3f(0.12f, 0.35f, 0.12f);
        fillCircle(x + size * 6, y + size * 36, size * 11);
        glColor3f(0.15f, 0.4f, 0.15f);
        fillCircle(x - size * 3, y + size * 40, size * 14);
        glColor3f(0.18f, 0.45f, 0.18f);
        fillCircle(x, y + size * 45, size * 11);
    }
    else {
        // foreground trees
        glColor3f(0.2f, 0.5f, 0.2f);
        fillCircle(x - size * 8, y + size * 32, size * 12);
        glColor3f(0.25f, 0.55f, 0.25f);
        fillCircle(x + size * 6, y + size * 36, size * 11);
        glColor3f(0.3f, 0.6f, 0.3f);
        fillCircle(x - size * 3, y + size * 40, size * 14);
        glColor3f(0.35f, 0.65f, 0.35f);
        fillCircle(x, y + size * 45, size * 11);
    }
}

// Draw Grass
void drawTallGrass(float x, float y, float height, int depth) {
    glPointSize(2.0f);
    if (depth == 0) glColor3f(0.2f, 0.45f, 0.2f);
    else glColor3f(0.3f, 0.6f, 0.3f);

    drawLine(x - 3, y, x - 5, y + height);
    drawLine(x, y, x, y + height + 5);
    drawLine(x + 3, y, x + 5, y + height);

    if (depth == 1) {
        glColor3f(0.4f, 0.7f, 0.4f);
        drawLine(x - 1, y + height / 2, x - 1, y + height);
    }
}

// Draw Boy
void drawCartoonBoy(float offsetX, int legPhase) {
    float x = offsetX;
    float y = -180;

    // Hair
    glColor3f(0.3f, 0.15f, 0.05f);
    fillCircle(x, y + 75, 28);
    fillCircle(x - 20, y + 80, 12);
    fillCircle(x + 20, y + 80, 12);
    fillCircle(x, y + 85, 10);

    // Head
    glColor3f(0.98f, 0.85f, 0.75f);
    fillCircle(x, y + 65, 25);

    // Eyes
    glColor3f(1.0f, 1.0f, 1.0f);
    fillCircle(x - 11, y + 70, 7);
    fillCircle(x + 11, y + 70, 7);
    glColor3f(0.1f, 0.1f, 0.1f);
    fillCircle(x - 11, y + 70, 4);
    fillCircle(x + 11, y + 70, 4);
    glColor3f(1.0f, 1.0f, 1.0f);
    fillCircle(x - 10, y + 72, 2);
    fillCircle(x + 12, y + 72, 2);

    // Eyebrows
    glColor3f(0.2f, 0.1f, 0.05f);
    glPointSize(2.0f);
    drawLine(x - 15, y + 78, x - 7, y + 80);
    drawLine(x + 7, y + 80, x + 15, y + 78);

    // Smile
    glColor3f(0.9f, 0.3f, 0.3f);
    glPointSize(2.0f);
    drawLine(x - 10, y + 58, x - 5, y + 56);
    drawLine(x - 5, y + 56, x + 5, y + 56);
    drawLine(x + 5, y + 56, x + 10, y + 58);

    // Body
    glColor3f(0.3f, 0.5f, 0.9f);
    fillEllipse(x, y + 25, 24, 35);

    // T-shirt design
    glColor3f(0.4f, 0.6f, 1.0f);
    fillCircle(x, y + 30, 8);

    // Pants
    glColor3f(0.5f, 0.35f, 0.25f);
    fillEllipse(x, y - 15, 22, 30);

    // Arms
    glColor3f(0.98f, 0.85f, 0.75f);
    if (legPhase < 20) {
        fillEllipse(x - 32, y + 32, 8, 26);
        fillEllipse(x + 32, y + 28, 8, 26);
    }
    else {
        fillEllipse(x - 32, y + 28, 8, 26);
        fillEllipse(x + 32, y + 32, 8, 26);
    }

    // Legs
    glColor3f(0.5f, 0.35f, 0.25f);
    if (legPhase < 20) {
        fillEllipse(x - 12, y - 55, 8, 28);
        fillEllipse(x + 12, y - 50, 8, 28);
    }
    else {
        fillEllipse(x - 12, y - 50, 8, 28);
        fillEllipse(x + 12, y - 55, 8, 28);
    }
}

// main drawing function
void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    drawSunsetSky();
    drawSunsetSun();
    drawDistantHills();
    drawForestGround();

    // trees
    drawForestTree(-420, -200, 5, 0);
    drawForestTree(-280, -180, 5, 0);
    drawForestTree(-80, -190, 5, 0);
    drawForestTree(120, -185, 5, 0);
    drawForestTree(320, -195, 5, 0);
    drawForestTree(450, -180, 5, 0);

    // background trees
    drawForestTree(-380, -250, 6, 0);
    drawForestTree(-150, -240, 6, 0);
    drawForestTree(50, -245, 6, 0);
    drawForestTree(250, -235, 6, 0);
    drawForestTree(420, -250, 6, 0);

    // background grass
    for (int x = -480; x < 500; x += 40) {
        drawTallGrass(x, -220, 80 + (x % 20), 0);
    }

    //  boy walking
    drawCartoonBoy(boyX, boyLegPhase);

    // foreground grass
    for (int x = -480; x < 500; x += 35) {
        drawTallGrass(x, -240, 120 + (x % 30), 1);
    }

    // trees front
    drawForestTree(-450, -280, 5, 1);
    drawForestTree(-180, -260, 4, 1);
    drawForestTree(180, -250, 4, 1);
    drawForestTree(430, -240, 5, 1);

    //  grass in front
    for (int x = -490; x < 500; x += 40) {
        drawTallGrass(x, -280, 140 + (x % 25), 1);
    }

    glutSwapBuffers();
}

// animation timer
void timer(int value) {
    boyX += 2.0f;  // move boy to the right
    boyLegPhase = (boyLegPhase + 1) % 40;  // cycle leg animation
    waveOffset += 2.5f;
    if (waveOffset > 360) waveOffset = 0;

    // loop back boy
    if (boyX > 550) boyX = -500;

    glutPostRedisplay();
    glutTimerFunc(30, timer, 0);
}

// setup and run
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(1200, 800);
    glutInitWindowPosition(50, 50);
    glutCreateWindow("Cartoon Boy Walking Through a Jungle - DDA, Bresenham, Midpoint Circle");

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    gluOrtho2D(-500, 500, -500, 500);

    
    glEnable(GL_POINT_SMOOTH);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glHint(GL_POINT_SMOOTH_HINT, GL_NICEST);

    glutDisplayFunc(display);
    glutTimerFunc(0, timer, 0);
    glutMainLoop();

    return 0;
}