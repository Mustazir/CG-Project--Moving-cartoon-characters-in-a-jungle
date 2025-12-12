#include <windows.h>
#include <GL/glut.h>
#include <cmath>
#include <stdlib.h>
#include <time.h>

// Leaf structure
struct Leaf {
    float x, y;
    float speed;
    float sway;
    int active;
};

Leaf leaves[50];
float boyX = -400.0f;
float waveOffset = 0.0f;
int boyLegPhase = 0;

void initLeaves() {
    srand(time(NULL));
    for (int i = 0; i < 50; i++) {
        leaves[i].x = -500 + rand() % 1000;
        leaves[i].y = 100 + rand() % 400;
        leaves[i].speed = 1.0f + (rand() % 20) / 10.0f;
        leaves[i].sway = (rand() % 10) / 10.0f;
        leaves[i].active = 1;
    }
}

// Draw filled circle using GL_POLYGON
void fillCircle(float xc, float yc, float r) {
    glBegin(GL_POLYGON);
    for (int i = 0; i < 360; i += 5) {
        float angle = i * 3.14159f / 180.0f;
        glVertex2f(xc + r * cos(angle), yc + r * sin(angle));
    }
    glEnd();
}

// Draw filled ellipse using GL_POLYGON
void fillEllipse(float xc, float yc, float rx, float ry) {
    glBegin(GL_POLYGON);
    for (int i = 0; i < 360; i += 5) {
        float angle = i * 3.14159f / 180.0f;
        glVertex2f(xc + rx * cos(angle), yc + ry * sin(angle));
    }
    glEnd();
}

// Draw filled rectangle using GL_QUADS
void fillRect(float x1, float y1, float x2, float y2) {
    glBegin(GL_QUADS);
    glVertex2f(x1, y1);
    glVertex2f(x2, y1);
    glVertex2f(x2, y2);
    glVertex2f(x1, y2);
    glEnd();
}

// Draw line
void drawLine(float x1, float y1, float x2, float y2) {
    glBegin(GL_LINES);
    glVertex2f(x1, y1);
    glVertex2f(x2, y2);
    glEnd();
}

// Draw Sunset Sky
void drawSunsetSky() {
    for (int y = 500; y >= -500; y -= 2) {
        float ratio = (float)(y + 500) / 1000.0f;
        glColor3f(0.9f - ratio * 0.5f, 0.6f - ratio * 0.3f, 0.4f - ratio * 0.3f);
        fillRect(-500, y, 500, y + 2);
    }
}

// Draw Sun
void drawSunsetSun() {
    glColor3f(1.0f, 0.7f, 0.3f);
    fillCircle(-320, 350, 70);
    glColor3f(1.0f, 0.85f, 0.4f);
    fillCircle(-320, 350, 55);
}

// Draw Ground
void drawForestGround() {
    for (int y = -500; y <= -250; y += 2) {
        glColor3f(0.15f, 0.25f, 0.15f);
        fillRect(-500, y, 500, y + 2);
    }

    for (int y = -250; y <= -50; y += 2) {
        float ratio = (float)(y + 250) / 200.0f;
        glColor3f(0.2f + ratio * 0.05f, 0.35f + ratio * 0.1f, 0.2f + ratio * 0.05f);
        fillRect(-500, y, 500, y + 2);
    }
}

// Draw Hills
void drawDistantHills() {
    glColor3f(0.4f, 0.35f, 0.3f);
    glBegin(GL_TRIANGLES);
    glVertex2f(-500, 100);
    glVertex2f(-400, 200);
    glVertex2f(-300, 100);
    glEnd();

    glBegin(GL_TRIANGLES);
    glVertex2f(200, 100);
    glVertex2f(300, 180);
    glVertex2f(400, 100);
    glEnd();
}

// Draw Tree
void drawForestTree(float x, float y, float size, int depth) {
    // Trunk - taller
    if (depth == 0) glColor3f(0.25f, 0.15f, 0.1f);
    else glColor3f(0.35f, 0.22f, 0.15f);
    fillRect(x - size * 4, y, x + size * 4, y + size * 35);  // Increased from 25 to 35

    // Trunk highlight
    glColor3f(0.4f, 0.28f, 0.2f);
    fillRect(x - size * 2, y, x, y + size * 35);

    // Canopy - bigger and higher
    if (depth == 0) {
        glColor3f(0.1f, 0.3f, 0.1f);
        fillCircle(x - size * 8, y + size * 32, size * 12);  // Bigger
        glColor3f(0.12f, 0.35f, 0.12f);
        fillCircle(x + size * 6, y + size * 36, size * 11);
        glColor3f(0.15f, 0.4f, 0.15f);
        fillCircle(x - size * 3, y + size * 40, size * 14);
        glColor3f(0.18f, 0.45f, 0.18f);
        fillCircle(x, y + size * 45, size * 11);  // Top higher
    }
    else {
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
    glLineWidth(2.0f);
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
    glLineWidth(2.0f);
    drawLine(x - 15, y + 78, x - 7, y + 80);
    drawLine(x + 7, y + 80, x + 15, y + 78);

    // Smile
    glColor3f(0.9f, 0.3f, 0.3f);
    glLineWidth(2.0f);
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



// Update Leaves
void updateLeaves() {
    for (int i = 0; i < 50; i++) {
        if (leaves[i].active) {
            leaves[i].y -= leaves[i].speed;
            leaves[i].x += sin(leaves[i].y * 0.05f) * leaves[i].sway;

            if (leaves[i].y < -500) {
                leaves[i].x = -500 + rand() % 1000;
                leaves[i].y = 500;
                leaves[i].speed = 1.0f + (rand() % 20) / 10.0f;
            }
        }
    }
}

// Display
void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    drawSunsetSky();
    drawSunsetSun();
    drawDistantHills();
    drawForestGround();

    // Background trees - much bigger
    drawForestTree(-420, -200, 5, 0);
    drawForestTree(-280, -180, 5, 0);
    drawForestTree(-80, -190, 5, 0);
    drawForestTree(120, -185, 5, 0);
    drawForestTree(320, -195, 5, 0);
    drawForestTree(450, -180, 5, 0);
    drawForestTree(-380, -250, 6, 0);
    drawForestTree(-150, -240, 6, 0);
    drawForestTree(50, -245, 6, 0);
    drawForestTree(250, -235, 6, 0);
    drawForestTree(420, -250, 6, 0);

    // Background grass
    for (int x = -480; x < 500; x += 25) {
        drawTallGrass(x, -220, 80 + (x % 20), 0);
    }

    // Boy
    drawCartoonBoy(boyX, boyLegPhase);

    // Foreground grass
    for (int x = -480; x < 500; x += 20) {
        drawTallGrass(x, -240, 120 + (x % 30), 1);
    }

    // Foreground trees - smaller size
    drawForestTree(-450, -280, 5, 1);
    drawForestTree(-180, -260, 4, 1);
    drawForestTree(180, -250, 4, 1);
    drawForestTree(430, -240, 5, 1);

    // More grass
    for (int x = -490; x < 500; x += 15) {
        drawTallGrass(x, -280, 140 + (x % 25), 1);
    }



    glutSwapBuffers();
}

// Timer
void timer(int value) {
    boyX += 2.0f;
    boyLegPhase = (boyLegPhase + 1) % 40;
    waveOffset += 2.5f;
    if (waveOffset > 360) waveOffset = 0;
    updateLeaves();
    if (boyX > 550) boyX = -500;
    glutPostRedisplay();
    glutTimerFunc(30, timer, 0);
}

// Main
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(1200, 800);
    glutInitWindowPosition(50, 50);
    glutCreateWindow("Cartoon  Walking Through a Jungle ");

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    gluOrtho2D(-500, 500, -500, 500);

    // Enable antialiasing
    glEnable(GL_LINE_SMOOTH);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);

    initLeaves();

    glutDisplayFunc(display);
    glutTimerFunc(0, timer, 0);
    glutMainLoop();

    return 0;
}


