/*
 *  হিউম্যান বডি অ্যানিমেশন — OpenGL GLUT + গ্র্যাভিটি ফিজিক্স
 *  এই কোডটি একটি মানুষের অবয়ব (silhouette) তৈরি করে যা হাঁটা এবং লাফানোর কাজ করতে পারে।
 *
 *  কম্পাইল করার নিয়ম (Linux):
 *    g++ human.cpp -o human -lGL -lGLU -lglut -lm
 *
 *  কন্ট্রোল:
 *    LEFT / RIGHT  — হাঁটা
 *    SPACE         — লাফানো
 *    ESC           — বন্ধ করা
 */

#include <GL/glut.h>
#include <cmath>
#include <utility>

// ─── জ্যামিতিক কাঠামো ────────────────────────────────────────────────────────
struct Vec2 {
    float x, y;
};

// ─── উইন্ডো সেটিংস ──────────────────────────────────────────────────────────
static const int WIN_W = 900;
static const int WIN_H = 520;

// ─── ফিজিক্স এবং গেম স্টেট ─────────────────────────────────────────────────────
static float charX     = 0.0f;
static float charY     = 0.0f;   // মাটি থেকে উচ্চতা
static float velY      = 0.0f;    // উলম্ব গতিবেগ
static bool  onGround  = true;   // মাটিতে আছে কি না
static bool  moving    = false;   // হাঁটছে কি না
static int   dir       = 1;       // দিক: +1 ডান, -1 বাম
static float phase     = 0.0f;   // হাঁটার চক্র (0..2π)

static const float GRAVITY    = 22.0f;   // অভিকর্ষজ বল
static const float JUMP_FORCE = 9.5f;    // লাফানোর শক্তি
static const float WALK_SPEED = 1.8f;    // হাঁটার গতি
static const float WALK_RATE  = 5.0f;    // অ্যানিমেশন রেট

static int lastMs = 0; // টাইমিং ট্র্যাকিং

// মাউস/কীবোর্ড ইনপুট স্ট্যাটাস
static bool keyLeft  = false;
static bool keyRight = false;

// ─── ড্রয়িং হেল্পার ফাংশন ───────────────────────────────────────────────────

// রং সেট করার সহজ ফাংশন
static void setColor(float r, float g, float b, float a = 1.0f) {
    glColor4f(r, g, b, a);
}

// ভরাট বৃত্ত আঁকার ফাংশন
static void fillCircle(float cx, float cy, float r, int segs = 36) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= segs; ++i) {
        float a = (float)i / segs * 2.0f * (float)M_PI;
        glVertex2f(cx + r * cosf(a), cy + r * sinf(a));
    }
    glEnd();
}

// হাত বা পায়ের হাড় (ক্যাপসুল) আঁকার ফাংশন
static void capsule(Vec2 p1, Vec2 p2, float r) {
    float dx = p2.x - p1.x, dy = p2.y - p1.y;
    float len = sqrtf(dx*dx + dy*dy);
    if (len < 1e-4f) { fillCircle(p1.x, p1.y, r); return; }
    
    float nx = -dy / len * r;
    float ny =  dx / len * r;

    glBegin(GL_QUADS);
    glVertex2f(p1.x + nx, p1.y + ny);
    glVertex2f(p2.x + nx, p2.y + ny);
    glVertex2f(p2.x - nx, p2.y - ny);
    glVertex2f(p1.x - nx, p1.y - ny);
    glEnd();
    fillCircle(p1.x, p1.y, r);
    fillCircle(p2.x, p2.y, r);
}

// শরীরের মাঝখানের অংশ (Torso) আঁকার ফাংশন
static void taperQuad(Vec2 b, float bw, Vec2 t, float tw) {
    glBegin(GL_QUADS);
    glVertex2f(b.x - bw, b.y);
    glVertex2f(b.x + bw, b.y);
    glVertex2f(t.x + tw, t.y);
    glVertex2f(t.x - tw, t.y);
    glEnd();
}

// ─── মূল চরিত্র অঙ্কন ────────────────────────────────────────────────────────
static void drawFigure(float ph, float air) {
    // শরীরের বিভিন্ন অংশের মাপ (Proportions)
    const float HIP_Y  = 0.70f;
    const float SH_Y   = 1.18f;
    const float NK_Y   = 1.28f;
    const float HD_Y   = 1.48f;
    const float HD_R   = 0.135f;

    const float THIGH  = 0.38f;
    const float SHIN   = 0.34f;
    const float UPPER  = 0.30f;
    const float LOWER  = 0.26f;
    const float FOOT_L = 0.10f;

    const float RH     = 0.058f;  // উরুর প্রস্থ
    const float RS     = 0.050f;  // পায়ের নিচের অংশের প্রস্থ
    const float RA     = 0.050f;  // হাতের উপরের অংশের প্রস্থ
    const float RF     = 0.045f;  // হাতের নিচের অংশের প্রস্থ
    const float RFT    = 0.040f;  // পাতার প্রস্থ
    const float RBD    = 0.072f;  // কোমরের প্রস্থ
    const float RBT    = 0.058f;  // কাঁধের প্রস্থ

    // হাঁটার সময় শরীরের দুলুনি
    float lean = sinf(ph * 2.0f) * 0.025f;
    float hipX = lean;
    float shX  = lean * 0.5f;

    // হাত ও পায়ের অ্যাঙ্গেল নির্ধারণ
    const float MAX_LEG  = 0.68f;
    const float MAX_ARM  = 0.52f;
    const float KB       = 0.38f;   // হাঁটু ভাজ হওয়ার পরিমাণ

    float legL = sinf(ph) * MAX_LEG + air * 0.22f;
    float legR = sinf(ph + (float)M_PI) * MAX_LEG - air * 0.22f;
    float armL = sinf(ph + (float)M_PI) * MAX_ARM - air * 0.28f;
    float armR = sinf(ph) * MAX_ARM + air * 0.28f;

    // পা গণনার জন্য ল্যাম্বডা ফাংশন
    auto getLeg = [&](float ang, bool useKnee) -> std::pair<Vec2, Vec2> {
        Vec2 knee = { hipX + sinf(ang) * THIGH, HIP_Y - cosf(ang) * THIGH };
        float kd = (ang > 0.0f) ? -1.0f : 1.0f;
        float ka = ang + kd * KB * fabsf(sinf(ph)) * (useKnee ? 1.0f : 0.0f);
        Vec2 foot = { knee.x + sinf(ka) * SHIN, knee.y - cosf(ka) * SHIN };
        return {knee, foot};
    };

    // হাত গণনার জন্য ল্যাম্বডা ফাংশন
    auto getArm = [&](float ang, float sx) -> std::pair<Vec2, Vec2> {
        Vec2 elbow = { sx + sinf(ang) * UPPER, SH_Y - cosf(ang) * UPPER };
        float kd = (ang > 0.0f) ? 1.0f : -1.0f;
        float ea = ang + kd * 0.42f * fabsf(sinf(ph));
        Vec2 hand = { elbow.x + sinf(ea) * LOWER, elbow.y - cosf(ea) * LOWER };
        return {elbow, hand};
    };

    // রঙ প্যালেট
    const float CLR_DARK[3] = {0.13f, 0.13f, 0.13f};
    const float CLR_MID[3]  = {0.32f, 0.32f, 0.32f};

    // ১. পিছনের পা (Back Leg)
    setColor(CLR_MID[0], CLR_MID[1], CLR_MID[2]);
    {
        auto [knee, foot] = getLeg(legL, !air);
        capsule({hipX, HIP_Y}, knee, RH);
        capsule(knee, foot, RS);
        float fa = atan2f(foot.y - knee.y, foot.x - knee.x);
        capsule(foot, {foot.x + cosf(fa) * FOOT_L, foot.y + sinf(fa) * FOOT_L * 0.3f}, RFT);
    }

    // ২. পিছনের হাত (Back Arm)
    setColor(CLR_MID[0], CLR_MID[1], CLR_MID[2]);
    {
        float sx = shX - 0.11f;
        auto [elbow, hand] = getArm(armL, sx);
        capsule({sx, SH_Y}, elbow, RA);
        capsule(elbow, hand, RF);
    }

    // ৩. শরীর (Torso)
    setColor(CLR_DARK[0], CLR_DARK[1], CLR_DARK[2]);
    taperQuad({hipX, HIP_Y}, RBD, {shX, SH_Y}, RBT);
    fillCircle(hipX - RBD, HIP_Y, RBD * 0.15f);
    fillCircle(hipX + RBD, HIP_Y, RBD * 0.15f);
    capsule({hipX - RBD * 0.8f, HIP_Y}, {hipX + RBD * 0.8f, HIP_Y}, RBD * 0.12f);
    capsule({shX - RBT * 0.9f, SH_Y}, {shX + RBT * 0.9f, SH_Y}, RBT * 0.12f);

    // ৪. ঘাড় ও মাথা (Neck & Head)
    capsule({shX, SH_Y}, {shX, NK_Y}, 0.04f);
    fillCircle(shX, HD_Y, HD_R);

    // ৫. সামনের পা (Front Leg)
    setColor(CLR_DARK[0], CLR_DARK[1], CLR_DARK[2]);
    {
        auto [knee, foot] = getLeg(legR, !air);
        capsule({hipX, HIP_Y}, knee, RH);
        capsule(knee, foot, RS);
        float fa = atan2f(foot.y - knee.y, foot.x - knee.x);
        capsule(foot, {foot.x + cosf(fa) * FOOT_L, foot.y + sinf(fa) * FOOT_L * 0.3f}, RFT);
    }

    // ৬. সামনের হাত (Front Arm)
    {
        float sx = shX + 0.11f;
        auto [elbow, hand] = getArm(armR, sx);
        capsule({sx, SH_Y}, elbow, RA);
        capsule(elbow, hand, RF);
    }
}

// ─── ডিসপ্লে ফাংশন ───────────────────────────────────────────────────────────
static void display() {
    glClearColor(0.86f, 0.84f, 0.80f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    // আকাশ (Sky)
    setColor(0.76f, 0.83f, 0.90f);
    glBegin(GL_QUADS);
    glVertex2f(-6, 0); glVertex2f(6, 0);
    glVertex2f(6, 2.5f); glVertex2f(-6, 2.5f);
    glEnd();

    // মাটি (Ground)
    setColor(0.55f, 0.48f, 0.36f);
    glBegin(GL_QUADS);
    glVertex2f(-6, -0.12f); glVertex2f(6, -0.12f);
    glVertex2f(6, 0.0f); glVertex2f(-6, 0.0f);
    glEnd();

    // মাটির টাইলস (Ground Grid)
    setColor(0.45f, 0.38f, 0.28f);
    for (int i = -30; i < 30; ++i) {
        if (i % 2 == 0) {
            glBegin(GL_LINES);
            glVertex2f((float)i * 0.3f - charX * 0.1f, 0.0f);
            glVertex2f((float)i * 0.3f - charX * 0.1f, -0.10f);
            glEnd();
        }
    }

    // ছায়া (Shadow)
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

    // চরিত্র অঙ্কন (Character)
    glPushMatrix();
    glTranslatef(0.0f, charY, 0.0f);
    glScalef((float)dir, 1.0f, 1.0f);
    drawFigure(phase, airFrac);
    glPopMatrix();

    // HUD - স্ক্রিনে টেক্সট প্রদর্শন
    {
        const char* info = "ARROW: walk   SPACE: jump   ESC: quit";
        int ww = glutGet(GLUT_WINDOW_WIDTH);
        int wh = glutGet(GLUT_WINDOW_HEIGHT);
        
        glMatrixMode(GL_PROJECTION);
        glPushMatrix(); glLoadIdentity();
        gluOrtho2D(0, ww, 0, wh);
        glMatrixMode(GL_MODELVIEW);
        glPushMatrix(); glLoadIdentity();

        setColor(0.2f, 0.2f, 0.2f, 1.0f);
        int tw = glutBitmapLength(GLUT_BITMAP_HELVETICA_12, (const unsigned char*)info);
        glRasterPos2i((ww - tw) / 2, 18);
        for (const char* p = info; *p; ++p) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *p);

        glMatrixMode(GL_PROJECTION); glPopMatrix();
        glMatrixMode(GL_MODELVIEW); glPopMatrix();
    }

    glutSwapBuffers();
}

// ─── টাইমার ফাংশন (আপডেট লজিক) ────────────────────────────────────────────────
static void timer(int) {
    int now = glutGet(GLUT_ELAPSED_TIME);
    float dt = (now - lastMs) / 1000.0f;
    lastMs = now;
    if (dt > 0.05f) dt = 0.05f;

    // মুভমেন্ট প্রসেসিং
    moving = keyLeft || keyRight;
    if (keyLeft)  { dir = -1; charX -= WALK_SPEED * dt; }
    if (keyRight) { dir =  1; charX += WALK_SPEED * dt; }

    if (moving || !onGround) phase += WALK_RATE * dt;

    // গ্র্যাভিটি এবং লাফানো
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

// ─── ইনপুট হ্যান্ডলিং ──────────────────────────────────────────────────────────
static void specialDown(int key, int, int) {
    if (key == GLUT_KEY_LEFT)  keyLeft  = true;
    if (key == GLUT_KEY_RIGHT) keyRight = true;
}

static void specialUp(int key, int, int) {
    if (key == GLUT_KEY_LEFT)  keyLeft  = false;
    if (key == GLUT_KEY_RIGHT) keyRight = false;
}

static void keyDown(unsigned char key, int, int) {
    if (key == ' ' && onGround) {
        velY = JUMP_FORCE;
        onGround = false;
    }
    if (key == 27) exit(0);
}

static void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    float asp = (float)w / (h > 0 ? h : 1);
    glOrtho(-asp, asp, -0.15, 2.5, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// ─── মেইন ফাংশন ─────────────────────────────────────────────────────────────
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_MULTISAMPLE);
    glutInitWindowSize(WIN_W, WIN_H);
    glutCreateWindow("Human Body Animation");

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