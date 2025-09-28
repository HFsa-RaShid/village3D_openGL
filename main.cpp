#include <windows.h>
#include <GL/glut.h>
#include <math.h>
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")

// Global variables for camera movement
float cameraAngle = 0.0f;
float cameraHeight = 10.0f;
float cameraDistance = 40.0f;
static float a1 = 0, a2 = 0, a3 = 0;
static float tx = 0, ty = 0, tz = -5;
static float zoom = 1.0;

// River animation
float waterOffset = 0.0f;
// Boat position variables
float boatX = -15.0f;
float boatDirection = 0.1f;

// Cloud animation variables
float cloudX1 = -20.0f;
float cloudX2 = 0.0f;
float cloudX3 = 15.0f;
float cloudSpeed1 = 0.05f;
float cloudSpeed2 = 0.07f;
float cloudSpeed3 = 0.06f;

// Car animation variables
float carX = -20.0f;
float carDirection = 0.15f;
bool carMoving = true;
bool doorOpen = false;
bool doorAnimationDone = false;
int waitCounter = 0;
const int WAIT_TIME = 40; // 4.0 seconds (40 * 100ms)

// Sound variables
bool soundPlaying = false;
const char* CAR_SOUND = "car.wav";  // Make sure to add this sound file to your project directory

// Initialize OpenGL
void init() {
    glClearColor(0.5f, 0.8f, 1.0f, 1.0f);
    glEnable(GL_DEPTH_TEST);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, 1.0, 1.0, 1000.0);
    glMatrixMode(GL_MODELVIEW);
}

// Draw cube with custom size
void drawCube(float width, float height, float depth) {
    glPushMatrix();
    glScalef(width, height, depth);
    glutSolidCube(1.0);
    glPopMatrix();
}

// Draw ground
void drawGround() {
    glColor3f(0.3f, 0.8f, 0.3f);
    glBegin(GL_QUADS);
    glVertex3f(-22.0f, -1.0f, -20.0f);
    glVertex3f(30.0f, -1.0f, -20.0f);
    glVertex3f(30.0f, -1.0f, 30.0f);
    glVertex3f(-22.0f, -1.0f, 30.0f);
    glEnd();
}

void myTranslatef(float tx, float ty, float tz) {

    float translationMatrix[16] = {
        1.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f,
        tx,   ty,   tz,   1.0f
    };

    glMultMatrixf(translationMatrix);
}

//UserDefined function to apply rotation
void myRotatef(float angle, float x, float y, float z) {

    float angleRad = angle * (3.14159265f / 180.0f);


    float length = sqrt(x*x + y*y + z*z);
    if (length < 0.0001f) return; // Avoid division by zero

    x /= length;
    y /= length;
    z /= length;

    float c = cos(angleRad);
    float s = sin(angleRad);
    float t = 1.0f - c;

    float rotationMatrix[16] = {
        t*x*x + c,     t*x*y - z*s,  t*x*z + y*s,  0.0f,
        t*x*y + z*s,   t*y*y + c,    t*y*z - x*s,  0.0f,
        t*x*z - y*s,   t*y*z + x*s,  t*z*z + c,    0.0f,
        0.0f,          0.0f,         0.0f,         1.0f
    };


    glMultMatrixf(rotationMatrix);
}

//Userdefined function to apply scaling
void myScalef(float sx, float sy, float sz) {
    // Create a scaling matrix
    float scaleMatrix[16] = {
        sx,   0.0f, 0.0f, 0.0f,
        0.0f, sy,   0.0f, 0.0f,
        0.0f, 0.0f, sz,   0.0f,
        0.0f, 0.0f, 0.0f, 1.0f
    };


    glMultMatrixf(scaleMatrix);
}

// Draw house
void drawHouse(float x, float z, bool isFirstHouse) {
    // House body - light gray
    glColor3f(0.85f, 0.85f, 0.85f);
    glPushMatrix();
    glTranslatef(x, 0.5f, z);
    drawCube(4.0f, 2.0f, 4.0f);
    glPopMatrix();

    // Door - maroon
    glColor3f(0.5f, 0.0f, 0.0f);
    if (isFirstHouse && doorOpen) {
        // Open door (rotated)
        glPushMatrix();
        glTranslatef(x - 0.5f, 0.6f, z + 2.01f);
        glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
        glTranslatef(0.0f, 0.0f, -1.0f);
        glBegin(GL_QUADS);
        glVertex3f(0.0f, -0.6f, 0.0f);
        glVertex3f(1.0f, -0.6f, 0.0f);
        glVertex3f(1.0f, 0.6f, 0.0f);
        glVertex3f(0.0f, 0.6f, 0.0f);
        glEnd();
        glPopMatrix();
    } else {
        // Closed door
        glBegin(GL_QUADS);
        glVertex3f(x - 0.5f, 0.0f, z + 2.01f);
        glVertex3f(x + 0.5f, 0.0f, z + 2.01f);
        glVertex3f(x + 0.5f, 1.2f, z + 2.01f);
        glVertex3f(x - 0.5f, 1.2f, z + 2.01f);
        glEnd();
    }

    // Roof - maroon
    glColor3f(0.5f, 0.0f, 0.0f);
    if (isFirstHouse) {
        // Modified code for first house roof placement
        glPushMatrix();
        // Position the roof directly above the house body (at y=1.5f which is the top of the house body)
        myTranslatef(x, 1.2f, z);

        // Create a roof shape
        glBegin(GL_TRIANGLES);
        // Front face
        glVertex3f(-2.0f, 0.5f, 2.0f);
        glVertex3f(2.0f, 0.5f, 2.0f);
        glVertex3f(0.0f, 2.0f, 0.0f);

        // Back face
        glVertex3f(-2.0f, 0.5f, -2.0f);
        glVertex3f(2.0f, 0.5f, -2.0f);
        glVertex3f(0.0f, 2.0f, 0.0f);
        glEnd();

        glBegin(GL_QUADS);
        // Left face
        glVertex3f(-2.0f, 0.5f, -2.0f);
        glVertex3f(-2.0f, 0.5f, 2.0f);
        glVertex3f(0.0f, 2.0f, 0.0f);
        glVertex3f(0.0f, 2.0f, 0.0f);

        // Right face
        glVertex3f(2.0f, 0.5f, -2.0f);
        glVertex3f(2.0f, 0.5f, 2.0f);
        glVertex3f(0.0f, 2.0f, 0.0f);
        glVertex3f(0.0f, 2.0f, 0.0f);
        glEnd();
        glPopMatrix();
    } else {
        // User-defined transformation functions for second house roof
        glPushMatrix();

        // Apply the special keys transformations ONLY for the second house roof
        myTranslatef(x, 1.7f, z);


        myRotatef(a1, 1.0, 0.0, 0.0);
        myRotatef(a2, 0.0, 1.0, 0.0);
        myRotatef(a3, 0.0, 0.0, 1.0);
        myScalef(2.0f * zoom, 1.5f * zoom, 2.0f * zoom);

        glBegin(GL_TRIANGLES);

        // 3D pyramid roof with 5 vertices (4 base, 1 top)
        glVertex3f(0.0, 1.5, 0.0);
        glVertex3f(-1.0, 0.0, -1.0);
        glVertex3f(1.0, 0.0, -1.0);

        glVertex3f(0.0, 1.5, 0.0);
        glVertex3f(1.0, 0.0, -1.0);
        glVertex3f(1.0, 0.0, 1.0);

        glVertex3f(0.0, 1.5, 0.0);
        glVertex3f(1.0, 0.0, 1.0);
        glVertex3f(-1.0, 0.0, 1.0);

        glVertex3f(0.0, 1.5, 0.0);
        glVertex3f(-1.0, 0.0, 1.0);
        glVertex3f(-1.0, 0.0, -1.0);
        glEnd();

        glPopMatrix();
    }

    // Window - light blue
    glColor3f(0.5f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex3f(x + 2.01f, 0.8f, z - 0.5f);
    glVertex3f(x + 2.01f, 0.8f, z + 0.5f);
    glVertex3f(x + 2.01f, 1.6f, z + 0.5f);
    glVertex3f(x + 2.01f, 1.6f, z - 0.5f);
    glEnd();
}


// Draw tree
void drawTree(float x, float z) {
    x -= 1.0f; // Shift the whole tree left

    // Trunk
    glColor3f(0.55f, 0.27f, 0.07f);
    glPushMatrix();
    glTranslatef(x, 2.0f, z);
    glScalef(0.8f, 4.0f, 0.8f);
    glutSolidCube(1.0);
    glPopMatrix();

    // Leaves
    glColor3f(0.0f, 0.6f, 0.0f);
    glPushMatrix();
    glTranslatef(x, 5.0f, z);
    glutSolidSphere(1.8, 20, 20);
    glTranslatef(1.0, 0.6, 0.0);
    glutSolidSphere(1.5, 20, 20);
    glTranslatef(-2.0, 0.0, 0.5);
    glutSolidSphere(1.5, 20, 20);
    glTranslatef(1.0, 0.5, -1.0);
    glutSolidSphere(1.2, 20, 20);
    glPopMatrix();
}

// Draw boat
void drawBoat(float x, float z) {
    glColor3f(0.4f, 0.2f, 0.0f);
    glPushMatrix();
    glTranslatef(x, -0.8f, z);
    glScalef(4.0f, 0.3f, 1.5f);
    glutSolidCube(1.0);
    glPopMatrix();

    // Boat sides
    glColor3f(0.5f, 0.25f, 0.0f);
    glBegin(GL_QUADS);
    // Left side
    glVertex3f(x - 2.0f, -0.8f, z - 0.75f);
    glVertex3f(x + 2.0f, -0.8f, z - 0.75f);
    glVertex3f(x + 2.0f, -0.6f, z - 0.75f);
    glVertex3f(x - 2.0f, -0.6f, z - 0.75f);

    // Right side
    glVertex3f(x - 2.0f, -0.8f, z + 0.75f);
    glVertex3f(x + 2.0f, -0.8f, z + 0.75f);
    glVertex3f(x + 2.0f, -0.6f, z + 0.75f);
    glVertex3f(x - 2.0f, -0.6f, z + 0.75f);

    // Front (pointed)
    glVertex3f(x + 2.0f, -0.8f, z - 0.75f);
    glVertex3f(x + 2.0f, -0.8f, z + 0.75f);
    glVertex3f(x + 2.3f, -0.6f, z);
    glVertex3f(x + 2.0f, -0.6f, z);

    // Back
    glVertex3f(x - 2.0f, -0.8f, z - 0.75f);
    glVertex3f(x - 2.0f, -0.8f, z + 0.75f);
    glVertex3f(x - 2.0f, -0.6f, z + 0.75f);
    glVertex3f(x - 2.0f, -0.6f, z - 0.75f);
    glEnd();

    // Boat cabin
    glColor3f(0.7f, 0.4f, 0.1f);
    glPushMatrix();
    glTranslatef(x - 0.5f, -0.3f, z);
    glScalef(2.0f, 0.6f, 1.2f);
    glutSolidCube(1.0);
    glPopMatrix();

    // Small flag
    glColor3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_TRIANGLES);
    glVertex3f(x + 1.7f, -0.3f, z);
    glVertex3f(x + 1.7f, 0.3f, z);
    glVertex3f(x + 2.2f, -0.1f, z);
    glEnd();

    // Flag pole
    glColor3f(0.3f, 0.3f, 0.3f);
    glBegin(GL_LINES);
    glVertex3f(x + 1.7f, -0.6f, z);
    glVertex3f(x + 1.7f, 0.3f, z);
    glEnd();
}

// Draw road
void drawRoad() {
    glColor3f(0.3f, 0.3f, 0.3f); // Dark grey road
    glBegin(GL_QUADS);
    glVertex3f(-22.0f, -0.99f, 8.0f);
    glVertex3f(30.0f, -0.99f, 8.0f);
    glVertex3f(30.0f, -0.99f, 15.0f);
    glVertex3f(-22.0f, -0.99f, 15.0f);
    glEnd();

    // Road divider lines
    glColor3f(1.0f, 1.0f, 1.0f);
    for (float i = -17; i <= 25; i += 10) {
        glBegin(GL_QUADS);
        glVertex3f(i, -0.98f, 11.3f);
        glVertex3f(i + 5, -0.98f, 11.3f);
        glVertex3f(i + 5, -0.98f, 11.7f);
        glVertex3f(i, -0.98f, 11.7f);
        glEnd();
    }
}

// Draw car
void drawCar(float x, float z) {
    // Car body - normal red
    glColor3f(1.0f, 0.0f, 0.0f);
    glPushMatrix();
    glTranslatef(x, 0.0f, z);
    glScalef(4.0f, 1.0f, 2.0f);
    glutSolidCube(1.0);
    glPopMatrix();

    // Car top - dark red
    glColor3f(0.5f, 0.0f, 0.0f);
    glPushMatrix();
    glTranslatef(x, 0.75f, z);
    glScalef(2.0f, 1.0f, 1.5f);
    glutSolidCube(1.0);
    glPopMatrix();

    // Car wheels - black
    glColor3f(0.0f, 0.0f, 0.0f);
    glPushMatrix();
    glTranslatef(x - 1.5f, -0.5f, z - 0.8f);
    glutSolidTorus(0.2, 0.4, 10, 20);
    glTranslatef(3.0f, 0.0f, 0.0f);
    glutSolidTorus(0.2, 0.4, 10, 20);
    glTranslatef(-3.0f, 0.0f, 1.6f);
    glutSolidTorus(0.2, 0.4, 10, 20);
    glTranslatef(3.0f, 0.0f, 0.0f);
    glutSolidTorus(0.2, 0.4, 10, 20);
    glPopMatrix();
}

// Draw sun
void drawSun() {
    glColor3f(1.0f, 0.8f, 0.0f);
    glPushMatrix();
    glTranslatef(30.0f, 25.0f, -30.0f);
    glutSolidSphere(3.0, 20, 20);
    glPopMatrix();
}

// Draw cloud
void drawCloud(float x, float y, float z) {
    glColor3f(1.0f, 1.0f, 1.0f);
    glPushMatrix();
    glTranslatef(x, y, z);
    glutSolidSphere(1.5, 20, 20);
    glTranslatef(1.5, 0.5, 0.0);
    glutSolidSphere(1.2, 20, 20);
    glTranslatef(1.5, -0.5, 0.0);
    glutSolidSphere(1.5, 20, 20);
    glTranslatef(-1.0, 1.0, 0.0);
    glutSolidSphere(1.2, 20, 20);
    glPopMatrix();
}

// Draw the river
void drawRiver() {
    // River base (dark blue)
    glColor3f(0.0f, 0.3f, 0.7f);
    glBegin(GL_POLYGON);
    glVertex3f(-22.0f, -0.95f, -10.0f);
    glVertex3f(-22.0f, -0.95f, 7.0f);
    glVertex3f(-10.0f, -0.95f, 7.4f);
    glVertex3f(0.0f, -0.95f, 6.6f);
    glVertex3f(2.5f, -0.95f, 5.2f);
    glVertex3f(3.2f, -0.95f, 3.0f);
    glVertex3f(4.0f, -0.95f, 0.0f);
    glVertex3f(3.6f, -0.95f, -3.0f);
    glVertex3f(2.5f, -0.95f, -5.5f);
    glVertex3f(0.0f, -0.95f, -7.8f);
    glVertex3f(-10.0f, -0.95f, -11.8f);
    glEnd();

    // River surface (lighter blue)
    glColor3f(0.0f, 0.5f, 0.8f);
    glBegin(GL_POLYGON);
    glVertex3f(-22.0f, -0.94f, -9.5f);
    glVertex3f(-22.0f, -0.94f, 6.5f);
    glVertex3f(-10.0f, -0.94f, 7.1f);
    glVertex3f(0.0f, -0.94f, 6.2f);
    glVertex3f(2.2f, -0.94f, 4.8f);
    glVertex3f(2.8f, -0.94f, 2.8f);
    glVertex3f(3.6f, -0.94f, 0.0f);
    glVertex3f(3.2f, -0.94f, -2.8f);
    glVertex3f(2.2f, -0.94f, -5.3f);
    glVertex3f(0.0f, -0.94f, -7.5f);
    glVertex3f(-10.0f, -0.94f, -11.5f);
    glEnd();

    // Ripples
    glColor3f(0.2f, 0.6f, 0.9f);
    glBegin(GL_LINES);
    for (float i = -21.0f; i <= 4.0f; i += 2.0f) {
        for (float j = -11.0f; j <= 6.0f; j += 1.5f) {
            float offset_i = i + waterOffset;
            float offset_j = j + waterOffset / 2;
            if (offset_i > 4.0f) offset_i = -21.0f + (offset_i - 4.0f);
            if (offset_j > 6.0f) offset_j = -11.0f + (offset_j - 6.0f);

            float x_pos = offset_i;
            float z_pos = offset_j;

            if (x_pos > -21.0f && x_pos <= 4.5f && z_pos >= -12.0f && z_pos <= 6.5f) {
                if ((x_pos > 2.2f && z_pos < -5.5f) || (x_pos > 3.2f && z_pos > 4.5f))
                    continue;

                glVertex3f(offset_i, -0.93f, offset_j);
                glVertex3f(offset_i + 1.0f, -0.93f, offset_j + 0.5f);
            }
        }
    }
    glEnd();
}

// Check if a position is within the river
bool isInRiver(float x, float z) {
    // Simplified river boundary check
    if (x < -22.0f || x > 4.0f || z < -12.0f || z > 7.0f)
        return false;

    // Rough check for the curved parts of the river
    if (x > 0.0f) {
        // Right side of river narrows
        float maxZ = 6.0f - (x * 0.8f);
        float minZ = -7.0f - (x * 0.5f);
        return (z <= maxZ && z >= minZ);
    }

    return true;
}

// Animation timer function
void timer(int value) {
    // Animate water
    waterOffset += 0.2f;
    if (waterOffset > 2.0f) waterOffset = 0.0f;

    // Move boat
    boatX += boatDirection;

    // Check river boundaries and change direction if needed
    if (!isInRiver(boatX + 3.0f, -2.0f) || !isInRiver(boatX - 3.0f, -2.0f)) {
        boatDirection = -boatDirection;
        boatX += boatDirection * 2;
    }

    // Animate car
    if (carMoving) {
        carX += carDirection;

        // Play car sound when moving
        if (!soundPlaying) {
            PlaySound(CAR_SOUND, NULL, SND_ASYNC | SND_LOOP);
            soundPlaying = true;
        }

        // Check if car has reached the first house
        if (carX >= 10.0f && carDirection > 0 && !doorAnimationDone) {
            carMoving = false;
            doorOpen = true;
            doorAnimationDone = true;
            waitCounter = 0;

            // Stop car sound when stopped
            PlaySound(NULL, NULL, 0);
            soundPlaying = false;
        }
    } else {
        // Car is stopped, count wait time
        waitCounter++;

        // After waiting for 4.0 seconds, continue moving and close door
        if (waitCounter >= WAIT_TIME) {
            carMoving = true;
            doorOpen = false;

            // Resume car sound when moving again
            PlaySound(CAR_SOUND, NULL, SND_ASYNC | SND_LOOP);
            soundPlaying = true;
        }
    }

    // If car reached the end of the scene, reset position and animation state
    if (carX >= 30.0f) {
        carX = -20.0f;
        doorAnimationDone = false;

        // Stop car sound when car resets
        PlaySound(NULL, NULL, 0);
        soundPlaying = false;
    }

    // Animate clouds
    cloudX1 += cloudSpeed1;
    cloudX2 += cloudSpeed2;
    cloudX3 += cloudSpeed3;

    // Reset clouds when they move out of view
    if (cloudX1 > 30.0f) cloudX1 = -25.0f;
    if (cloudX2 > 30.0f) cloudX2 = -25.0f;
    if (cloudX3 > 30.0f) cloudX3 = -25.0f;

    glutPostRedisplay();
    glutTimerFunc(100, timer, 0);
}

// Handle special key inputs (arrow keys, function keys)
void special(int key, int, int) {
    float step = 0.2;

    switch (key) {
        case GLUT_KEY_LEFT:  tx -= step; break;
        case GLUT_KEY_RIGHT: tx += step; break;
        case GLUT_KEY_UP:    ty += step; break;
        case GLUT_KEY_DOWN:  ty -= step; break;
        case GLUT_KEY_F6:    tz += step; break;
        case GLUT_KEY_F7:    tz -= step; break;

        //case GLUT_KEY_F1:    a1 = ((int)a1 + 5) % 360; break;
        case GLUT_KEY_F2:    a2 = ((int)a2 + 5) % 360; break;
        //case GLUT_KEY_F3:    a3 = ((int)a3 + 5) % 360; break;
        case GLUT_KEY_F4:    zoom += 0.1; break;
        case GLUT_KEY_F5:    zoom -= 0.1; break;
        default: return;
    }

    glutPostRedisplay();
}

// Display scene
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();



    // Camera movement in a circle around the scene
    float camX = sin(cameraAngle * 3.14159 / 180.0) * cameraDistance;
    float camZ = cos(cameraAngle * 3.14159 / 180.0) * cameraDistance;

    gluLookAt(camX, cameraHeight, camZ, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);

    // Draw sky elements
    drawSun();
    drawCloud(cloudX1, 20.0f, -15.0f);
    drawCloud(cloudX2, 22.0f, -20.0f);
    drawCloud(cloudX3, 18.0f, -10.0f);
    glutSpecialFunc(special);

    // Draw scene elements
    drawGround();
    drawRiver();
    drawRoad();

    // Draw houses and trees
    drawHouse(10.0f, 0.0f, true);
    drawTree(8.0f, 1.5f);
    drawHouse(17.0f, -4.0f, false);

    drawBoat(boatX, -2.0f);
    drawCar(carX, 12.0f);

    glutSwapBuffers();
}

// Keyboard function to control camera
void keyboard(unsigned char key, int x, int y) {
    switch (key) {
        case 'w': // move camera up
            cameraHeight += 1.0f;
            glutPostRedisplay();
            break;
        case 's': // move camera down
            cameraHeight -= 1.0f;
            glutPostRedisplay();
            break;
        case 'a': // move camera angle left
            cameraAngle -= 5.0f;
            if (cameraAngle < 0.0f) cameraAngle += 360.0f;
            glutPostRedisplay();
            break;
        case 'd': // move camera angle right
            cameraAngle += 5.0f;
            if (cameraAngle > 360.0f) cameraAngle -= 360.0f;
            glutPostRedisplay();
            break;
        case 'q': // zoom in
            cameraDistance -= 2.0f;
            if (cameraDistance < 10.0f) cameraDistance = 10.0f;
            glutPostRedisplay();
            break;
        case 'e': // zoom out
            cameraDistance += 2.0f;
            glutPostRedisplay();
            break;
        case 27: // ESC key
            exit(0);
            break;
    }
}

// Main
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("3D Village Scene");
    init();
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(100, timer, 0);
    glutMainLoop();
    return 0;
}
