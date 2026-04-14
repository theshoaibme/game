#include <GL/glut.h>

#include <cmath>
#include <cstdio>
#include <cstdlib>

namespace {
constexpr int WIN_W = 800;
constexpr int WIN_H = 600;

constexpr float kPi = 3.14159265358979323846f;

// Character state
float charX = 0.0f;
float charY = 0.0f;
float walkPhase = 0.0f;
bool isWalking = true;
int facingDir = 1;  // +1 = right, -1 = left
float moveSpeed = 2.0f;

// Animation timing
int lastTime = 0;
float walkSpeed = 3.5f;  // radians/sec

void setColor(float r, float g, float b) {
    glColor3f(r, g, b);
}

void drawCircle(float cx, float cy, float r, int segs = 32) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= segs; ++i) {
        float a = static_cast<float>(i) / static_cast<float>(segs) * 2.0f * kPi;
        glVertex2f(cx + r * std::cos(a), cy + r * std::sin(a));
    }
    glEnd();
}

void drawLimb(float x1, float y1, float x2, float y2, float thickness = 0.04f) {
    const float dx = x2 - x1;
    const float dy = y2 - y1;
    const float len = std::sqrt(dx * dx + dy * dy);
    if (len < 1e-5f) {
        return;
    }

    const float nx = -dy / len * thickness * 0.5f;
    const float ny = dx / len * thickness * 0.5f;

    glBegin(GL_QUADS);
    glVertex2f(x1 + nx, y1 + ny);
    glVertex2f(x1 - nx, y1 - ny);
    glVertex2f(x2 - nx, y2 - ny);
    glVertex2f(x2 + nx, y2 + ny);
    glEnd();

    drawCircle(x1, y1, thickness * 0.5f, 12);
    drawCircle(x2, y2, thickness * 0.5f, 12);
}

void drawFigure(float phase) {
    const float limbW = 0.055f;

    const float hipY = 0.70f;
    const float shY = 1.10f;
    const float neckY = 1.20f;
    const float headY = 1.38f;
    const float headR = 0.14f;

    const float lean = std::sin(phase * 2.0f) * 0.03f;
    const float hipX = lean;
    const float shX = lean * 0.5f;

    const float maxLegAngle = 0.65f;
    const float legL = std::sin(phase) * maxLegAngle;
    const float legR = std::sin(phase + kPi) * maxLegAngle;
    const float kneeBend = 0.35f;

    const float maxArmAngle = 0.50f;
    const float armL = std::sin(phase + kPi) * maxArmAngle;
    const float armR = std::sin(phase) * maxArmAngle;

    setColor(0.15f, 0.15f, 0.15f);
    drawLimb(hipX, hipY, shX, shY, limbW);
    drawLimb(shX, shY, shX, neckY, limbW * 0.7f);
    drawCircle(shX, headY, headR);

    const float thighLen = 0.40f;
    const float shinLen = 0.35f;

    {
        const float tx = hipX + std::sin(legL) * thighLen;
        const float ty = hipY - std::cos(legL) * thighLen;

        const float kDir = (legL > 0.0f) ? -1.0f : 1.0f;
        const float kAngle = legL + kDir * kneeBend * std::fabs(std::sin(phase));
        const float fx = tx + std::sin(kAngle) * shinLen;
        const float fy = ty - std::cos(kAngle) * shinLen;

        setColor(0.30f, 0.30f, 0.30f);
        drawLimb(hipX, hipY, tx, ty, limbW);
        drawLimb(tx, ty, fx, fy, limbW * 0.85f);
        drawLimb(fx, fy, fx + std::cos(kAngle) * 0.12f * static_cast<float>(facingDir),
                 fy - std::sin(kAngle) * 0.04f, limbW * 0.7f);
    }

    {
        const float tx = hipX + std::sin(legR) * thighLen;
        const float ty = hipY - std::cos(legR) * thighLen;

        const float kDir = (legR > 0.0f) ? -1.0f : 1.0f;
        const float kAngle = legR + kDir * kneeBend * std::fabs(std::sin(phase + kPi));
        const float fx = tx + std::sin(kAngle) * shinLen;
        const float fy = ty - std::cos(kAngle) * shinLen;

        setColor(0.10f, 0.10f, 0.10f);
        drawLimb(hipX, hipY, tx, ty, limbW);
        drawLimb(tx, ty, fx, fy, limbW * 0.85f);
        drawLimb(fx, fy, fx + std::cos(kAngle) * 0.12f * static_cast<float>(facingDir),
                 fy - std::sin(kAngle) * 0.04f, limbW * 0.7f);
    }

    const float shoulderW = 0.12f;
    const float upperLen = 0.32f;
    const float lowerLen = 0.28f;

    {
        setColor(0.30f, 0.30f, 0.30f);
        const float sx = shX - shoulderW;
        const float tx = sx + std::sin(armL) * upperLen;
        const float ty = shY - std::cos(armL) * upperLen;
        const float kDir = (armL > 0.0f) ? 1.0f : -1.0f;
        const float elbowA = armL + kDir * 0.4f * std::fabs(std::sin(phase + kPi));
        const float ex = tx + std::sin(elbowA) * lowerLen;
        const float ey = ty - std::cos(elbowA) * lowerLen;
        drawLimb(sx, shY, tx, ty, limbW * 0.85f);
        drawLimb(tx, ty, ex, ey, limbW * 0.75f);
    }

    {
        setColor(0.10f, 0.10f, 0.10f);
        const float sx = shX + shoulderW;
        const float tx = sx + std::sin(armR) * upperLen;
        const float ty = shY - std::cos(armR) * upperLen;
        const float kDir = (armR > 0.0f) ? 1.0f : -1.0f;
        const float elbowA = armR + kDir * 0.4f * std::fabs(std::sin(phase));
        const float ex = tx + std::sin(elbowA) * lowerLen;
        const float ey = ty - std::cos(elbowA) * lowerLen;
        drawLimb(sx, shY, tx, ty, limbW * 0.85f);
        drawLimb(tx, ty, ex, ey, limbW * 0.75f);
    }
}

void display() {
    glClearColor(0.92f, 0.92f, 0.88f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glColor3f(0.4f, 0.35f, 0.25f);
    glLineWidth(2.5f);
    glBegin(GL_LINES);
    glVertex2f(-20.0f, 0.0f);
    glVertex2f(20.0f, 0.0f);
    glEnd();

    glPushMatrix();
    glTranslatef(-charX, -charY, 0.0f);

    glColor3f(0.60f, 0.55f, 0.45f);
    glLineWidth(1.0f);
    for (int i = -20; i <= 20; ++i) {
        glBegin(GL_LINES);
        glVertex2f(static_cast<float>(i), 0.0f);
        glVertex2f(static_cast<float>(i), -0.05f);
        glEnd();
    }

    glPushMatrix();
    glTranslatef(charX, charY, 0.0f);
    glScalef(static_cast<float>(facingDir), 1.0f, 1.0f);
    drawFigure(isWalking ? walkPhase : 0.0f);
    glPopMatrix();

    glPopMatrix();

    glColor3f(0.2f, 0.2f, 0.2f);
    glRasterPos2f(-0.95f, 0.88f);
    const char* hint = "ARROW KEYS: move   SPACE: pause   ESC: quit";
    for (const char* p = hint; *p; ++p) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *p);
    }

    char pos[64];
    std::snprintf(pos, sizeof(pos), "X: %.1f", charX);
    glRasterPos2f(0.70f, 0.88f);
    for (const char* p = pos; *p; ++p) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *p);
    }

    glutSwapBuffers();
}

void timer(int) {
    const int now = glutGet(GLUT_ELAPSED_TIME);
    float dt = static_cast<float>(now - lastTime) / 1000.0f;
    lastTime = now;
    if (dt > 0.05f) {
        dt = 0.05f;
    }

    if (isWalking) {
        walkPhase += walkSpeed * dt;
    }

    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

void specialKeys(int key, int, int) {
    switch (key) {
        case GLUT_KEY_RIGHT:
            charX += moveSpeed * 0.016f;
            facingDir = 1;
            isWalking = true;
            break;
        case GLUT_KEY_LEFT:
            charX -= moveSpeed * 0.016f;
            facingDir = -1;
            isWalking = true;
            break;
        default:
            break;
    }
}

void specialKeysUp(int, int, int) {
    isWalking = false;
}

void keyboard(unsigned char key, int, int) {
    switch (key) {
        case ' ':
            isWalking = !isWalking;
            break;
        case 27:
            std::exit(0);
            break;
        default:
            break;
    }
}

void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    const float aspect = static_cast<float>(w) / static_cast<float>(h > 0 ? h : 1);
    glOrtho(-aspect, aspect, -0.2, 1.8, -1.0, 1.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}
}  // namespace

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_MULTISAMPLE);
    glutInitWindowSize(WIN_W, WIN_H);
    glutCreateWindow("Walking Stick Figure - OpenGL GLUT");

    glEnable(GL_LINE_SMOOTH);
    glEnable(GL_POLYGON_SMOOTH);
    glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);
    glHint(GL_POLYGON_SMOOTH_HINT, GL_NICEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);
    glutSpecialUpFunc(specialKeysUp);

    lastTime = glutGet(GLUT_ELAPSED_TIME);
    glutTimerFunc(16, timer, 0);

    glutMainLoop();
    return 0;
}
