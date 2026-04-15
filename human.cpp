/*
 *  Exact Human Body — OpenGL GLUT + Gravity Physics
 *  Body shape matches the icon: thick silhouette, rounded joints,
 *  broad shoulders, merged torso, large head.
 *
 *  Compile (Linux):
 *    g++ human_gravity.cpp -o human_gravity -lGL -lGLU -lglut -lm
 *  Compile (Windows with freeglut):
 *    g++ human_gravity.cpp -o human_gravity.exe -lfreeglut -lopengl32 -lglu32
 *
 *  Controls:
 *    LEFT / RIGHT  — walk
 *    SPACE         — jump
 *    ESC           — quit
 */

#include <GL/glut.h>
#include <cmath>
#include <cstdio>
#include <cstring>

// ─── Window ──────────────────────────────────────────────────────────────────
static const int WIN_W = 900;
static const int WIN_H = 520;

// ─── Physics / state ─────────────────────────────────────────────────────────
static float charX     = 0.0f;
static float charY     = 0.0f;   // vertical offset from ground (in world units)
static float velY      = 0.0f;
static bool  onGround  = true;
static bool  moving    = false;
static int   dir       = 1;       // +1 right, -1 left
static float phase     = 0.0f;   // walk cycle 0..2π

static const float GRAVITY    = 22.0f;
static const float JUMP_FORCE = 9.5f;
static const float WALK_SPEED = 1.8f;
static const float WALK_RATE  = 4.0f;  // rad/s

// ─── Timing ──────────────────────────────────────────────────────────────────
static int lastMs = 0;

// ─── Keys held ───────────────────────────────────────────────────────────────
static bool keyLeft  = false;
static bool keyRight = false;

// ─── Drawing helpers ─────────────────────────────────────────────────────────
static void setColor(float r, float g, float b, float a = 1.0f)
{
    glColor4f(r, g, b, a);
}

// Filled circle with smooth fan
static void fillCircle(float cx, float cy, float r, int segs = 36)
{
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= segs; ++i) {
        float a = (float)i / segs * 2.0f * (float)M_PI;
        glVertex2f(cx + r * cosf(a), cy + r * sinf(a));
    }
    glEnd();
}

// Rounded-cap capsule (limb)
static void capsule(float x1, float y1, float x2, float y2, float r)
{
    float dx = x2 - x1, dy = y2 - y1;
    float len = sqrtf(dx*dx + dy*dy);
    if (len < 1e-4f) { fillCircle(x1, y1, r); return; }
    float nx = -dy / len * r;
    float ny =  dx / len * r;

    glBegin(GL_QUADS);
    glVertex2f(x1 + nx, y1 + ny);
    glVertex2f(x2 + nx, y2 + ny);
    glVertex2f(x2 - nx, y2 - ny);
    glVertex2f(x1 - nx, y1 - ny);
    glEnd();
    fillCircle(x1, y1, r);
    fillCircle(x2, y2, r);
}

// Tapered quad (torso: wide at hips, narrow at shoulders)
static void taperQuad(float bx, float by, float bw,   // bottom centre, half-width
                      float tx, float ty, float tw)   // top centre, half-width
{
    glBegin(GL_QUADS);
    glVertex2f(bx - bw, by);
    glVertex2f(bx + bw, by);
    glVertex2f(tx + tw, ty);
    glVertex2f(tx - tw, ty);
    glEnd();
}

// ─── Draw one complete figure ─────────────────────────────────────────────────
/*
 *  Proportions (y = 0 is foot level, 1.65 units tall):
 *    feet       0.00
 *    knees      0.38
 *    hips       0.70
 *    waist      0.80
 *    shoulders  1.18
 *    neck-top   1.28
 *    head-ctr   1.48  (r = 0.135)
 *
 *  Body is a tapered quad (hips wider than shoulders) capped with a neck
 *  capsule and a large head circle, matching the icon's thick silhouette.
 *
 *  Limbs use the capsule() function so every joint is rounded — no sharp
 *  corners even at extreme swing angles.
 *
 *  ph  = walk phase (0..2π)
 *  air = 0 on ground, 1 at apex of jump (spread limbs in air)
 */
static void drawFigure(float ph, float air)
{
    // ── Proportions ──
    const float HIP_Y  = 0.70f;
    const float SH_Y   = 1.18f;
    const float NK_Y   = 1.28f;
    const float HD_Y   = 1.48f;
    const float HD_R   = 0.135f;

    const float THIGH  = 0.38f;
    const float SHIN   = 0.34f;
    const float UPPER  = 0.30f;
    const float LOWER  = 0.26f;
    const float FOOT   = 0.10f;

    const float RH     = 0.058f;  // hip / leg
    const float RS     = 0.050f;  // shin (slightly thinner)
    const float RA     = 0.050f;  // upper arm
    const float RF     = 0.045f;  // forearm
    const float RFT    = 0.040f;  // foot
    const float RBD    = 0.072f;  // body width at hips
    const float RBT    = 0.058f;  // body width at shoulders

    float lean = sinf(ph * 2.0f) * 0.025f;
    float hipX = lean;
    float shX  = lean * 0.5f;

    // ── Walk angles ──
    const float MAX_LEG  = 0.68f;
    const float MAX_ARM  = 0.52f;
    const float KB       = 0.38f;   // knee bend amount

    float legL = sinf(ph)          * MAX_LEG + air * 0.22f;
    float legR = sinf(ph + (float)M_PI) * MAX_LEG - air * 0.22f;
    float armL = sinf(ph + (float)M_PI) * MAX_ARM - air * 0.28f;
    float armR = sinf(ph)          * MAX_ARM + air * 0.28f;

    // ── Helper: compute knee/foot ──
    auto legSegments = [&](float ang, float hipYv, bool left, bool useKnee)
        -> std::pair<std::pair<float,float>, std::pair<float,float>>
    {
        float tx = hipX + sinf(ang) * THIGH;
        float ty = hipYv - cosf(ang) * THIGH;
        float kd = (ang > 0.0f) ? -1.0f : 1.0f;
        float ka = ang + kd * KB * fabsf(sinf(ph)) * (useKnee ? 1.0f : 0.0f);
        float fx = tx + sinf(ka) * SHIN;
        float fy = ty - cosf(ka) * SHIN;
        return {{tx, ty}, {fx, fy}};
    };

    auto armSegments = [&](float ang, float shoulderX) 
        -> std::pair<std::pair<float,float>, std::pair<float,float>>
    {
        float kd = (ang > 0.0f) ? 1.0f : -1.0f;
        float tx = shoulderX + sinf(ang) * UPPER;
        float ty = SH_Y - cosf(ang) * UPPER;
        float ea = ang + kd * 0.42f * fabsf(sinf(ph));
        float ex = tx + sinf(ea) * LOWER;
        float ey = ty - cosf(ea) * LOWER;
        return {{tx, ty}, {ex, ey}};
    };

    // ── Colours ──
    const float DARK[3] = {0.13f, 0.13f, 0.13f};
    const float MID[3]  = {0.32f, 0.32f, 0.32f};
    auto setDark = [&]() { setColor(DARK[0], DARK[1], DARK[2]); };
    auto setMid  = [&]() { setColor(MID[0],  MID[1],  MID[2]);  };

    // ── Back leg ──
    setMid();
    {
        auto [knee, foot] = legSegments(legL, HIP_Y, true, !air);
        capsule(hipX, HIP_Y, knee.first, knee.second, RH);
        capsule(knee.first, knee.second, foot.first, foot.second, RS);
        // Foot tip
        float fa = atan2f(foot.second - knee.second, foot.first - knee.first);
        capsule(foot.first, foot.second,
                foot.first + cosf(fa) * FOOT,
                foot.second + sinf(fa) * FOOT * 0.3f, RFT);
    }

    // ── Back arm ──
    setMid();
    {
        float sx = shX - 0.110f;
        auto [elbow, hand] = armSegments(armL, sx);
        capsule(sx, SH_Y, elbow.first, elbow.second, RA);
        capsule(elbow.first, elbow.second, hand.first, hand.second, RF);
    }

    // ── Torso (tapered, matching icon's thick merged body) ──
    setDark();
    taperQuad(hipX, HIP_Y, RBD, shX, SH_Y, RBT);
    // Fill the rounded sides of the torso with caps along the edge
    fillCircle(hipX - RBD, HIP_Y, RBD * 0.15f);
    fillCircle(hipX + RBD, HIP_Y, RBD * 0.15f);
    // Waist bridge
    capsule(hipX - RBD * 0.8f, HIP_Y, hipX + RBD * 0.8f, HIP_Y, RBD * 0.12f);
    capsule(shX - RBT * 0.9f, SH_Y, shX + RBT * 0.9f, SH_Y, RBT * 0.12f);

    // ── Neck ──
    capsule(shX, SH_Y, shX, NK_Y, 0.040f);

    // ── Head ──
    fillCircle(shX, HD_Y, HD_R);

    // ── Front leg ──
    setDark();
    {
        auto [knee, foot] = legSegments(legR, HIP_Y, false, !air);
        capsule(hipX, HIP_Y, knee.first, knee.second, RH);
        capsule(knee.first, knee.second, foot.first, foot.second, RS);
        float fa = atan2f(foot.second - knee.second, foot.first - knee.first);
        capsule(foot.first, foot.second,
                foot.first + cosf(fa) * FOOT,
                foot.second + sinf(fa) * FOOT * 0.3f, RFT);
    }

    // ── Front arm ──
    setDark();
    {
        float sx = shX + 0.110f;
        auto [elbow, hand] = armSegments(armR, sx);
        capsule(sx, SH_Y, elbow.first, elbow.second, RA);
        capsule(elbow.first, elbow.second, hand.first, hand.second, RF);
    }
}

static void display()
{
    glClearColor(0.86f, 0.84f, 0.80f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    // Sky
    setColor(0.76f, 0.83f, 0.90f);
    glBegin(GL_QUADS);
    glVertex2f(-6, 0);  glVertex2f(6, 0);
    glVertex2f(6, 2.5f); glVertex2f(-6, 2.5f);
    glEnd();

    // Ground band
    setColor(0.55f, 0.48f, 0.36f);
    glBegin(GL_QUADS);
    glVertex2f(-6, -0.12f); glVertex2f(6, -0.12f);
    glVertex2f(6, 0.0f);    glVertex2f(-6, 0.0f);
    glEnd();

    // Ground tiles
    setColor(0.45f, 0.38f, 0.28f);
    for (int i = -30; i < 30; ++i) {
        if (i % 2 == 0) {
            glBegin(GL_LINES);
            glVertex2f((float)i * 0.3f - charX * 0.1f, 0.0f);
            glVertex2f((float)i * 0.3f - charX * 0.1f, -0.10f);
            glEnd();
        }
    }

    // ── Shadow under character ──
    float airFrac = fminf(charY / 2.0f, 1.0f);
    float shadowW = 0.12f * (1.0f - airFrac * 0.5f);
    setColor(0.0f, 0.0f, 0.0f, 0.15f * (1.0f - airFrac * 0.5f));
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0.0f, -0.06f);
    for (int i = 0; i <= 24; ++i) {
        float a = (float)i / 24 * 2.0f * (float)M_PI;
        glVertex2f(cosf(a) * shadowW, -0.06f + sinf(a) * 0.03f);
    }
    glEnd();

    glPushMatrix();
    glTranslatef(0.0f, charY, 0.0f);
    glScalef((float)dir, 1.0f, 1.0f);
    drawFigure(phase, airFrac);
    glPopMatrix();

    // ── HUD (centred in pixel space) ──
    {
        const char* h = "ARROW: walk   SPACE: jump   ESC: quit";
        int tw = glutBitmapLength(GLUT_BITMAP_HELVETICA_12,
                                  (const unsigned char*)h);
        int ww = glutGet(GLUT_WINDOW_WIDTH);
        int wh = glutGet(GLUT_WINDOW_HEIGHT);

        // switch to pixel-coordinate 2-D projection
        glMatrixMode(GL_PROJECTION);
        glPushMatrix();
        glLoadIdentity();
        gluOrtho2D(0, ww, 0, wh);
        glMatrixMode(GL_MODELVIEW);
        glPushMatrix();
        glLoadIdentity();

        setColor(0.2f, 0.2f, 0.2f, 1.0f);
        glRasterPos2i((ww - tw) / 2, 18);   // 18 px from bottom, centred
        for (const char* p = h; *p; ++p)
            glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *p);

        // restore matrices
        glMatrixMode(GL_PROJECTION);
        glPopMatrix();
        glMatrixMode(GL_MODELVIEW);
        glPopMatrix();
    }

    glutSwapBuffers();
}

static void timer(int)
{
    int now = glutGet(GLUT_ELAPSED_TIME);
    float dt = (now - lastMs) / 1000.0f;
    lastMs = now;
    if (dt > 0.05f) dt = 0.05f;

    // Movement
    moving = keyLeft || keyRight;
    if (keyLeft)  { dir = -1; charX -= WALK_SPEED * dt; }
    if (keyRight) { dir =  1; charX += WALK_SPEED * dt; }

    if (moving || !onGround)
        phase += WALK_RATE * dt;

    // Gravity
    if (!onGround) {
        velY -= GRAVITY * dt;
        charY += velY * dt;
        if (charY <= 0.0f) {
            charY = 0.0f;
            velY  = 0.0f;
            onGround = true;
        }
    }

  

    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

// ─── Input 
static void specialDown(int key, int, int)
{
    if (key == GLUT_KEY_LEFT)  keyLeft  = true;
    if (key == GLUT_KEY_RIGHT) keyRight = true;
}

static void specialUp(int key, int, int)
{
    if (key == GLUT_KEY_LEFT)  keyLeft  = false;
    if (key == GLUT_KEY_RIGHT) keyRight = false;
}

static void keyDown(unsigned char key, int, int)
{
    if (key == ' ' && onGround) {
        velY     = JUMP_FORCE;
        onGround = false;
    }
    if (key == 27) exit(0);
}

// ─── Reshape 
static void reshape(int w, int h)
{
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    float asp = (float)w / (h > 0 ? h : 1);
    glOrtho(-asp, asp, -0.15, 2.5, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_MULTISAMPLE);
    glutInitWindowSize(WIN_W, WIN_H);
    glutCreateWindow("Human");

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_LINE_SMOOTH);
    glEnable(GL_POLYGON_SMOOTH);
    glHint(GL_POLYGON_SMOOTH_HINT, GL_NICEST);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyDown);
    glutSpecialFunc(specialDown);
    glutSpecialUpFunc(specialUp);

    lastMs = glutGet(GLUT_ELAPSED_TIME);
    glutTimerFunc(16, timer, 0);
    glutMainLoop();
    return 0;
}