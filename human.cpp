/*
 * Human Body Animation - OpenGL GLUT + Gravity Physics
 * Compile: g++ human.cpp -o human -lGL -lGLU -lglut -lm
 * Controls: LEFT/RIGHT (Walk), ESC (Quit)
 */
#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif
#include <cmath>
#include <utility>

// Simple 2D point structure
struct Vec2 { float x, y; };

// Global Variables
static const int WIN_W = 900, WIN_H = 520;       // Set window width and height
static float charX = 0.0f;                       // Character's horizontal position
static float phase = 0.0f;                       // Current step in the walk animation
static bool moving = false;                      // Walking state
static bool keyLeft = false, keyRight = false;   // Input states
static int dir = 1;                              // Facing direction (1 = Right, -1 = Left)
static int lastMs = 0;                           // Timer for animation

static const float WALK_SPEED = 1.8f;            // Movement speed
static const float WALK_RATE = 5.0f;             // Limb swing speed

// Helper function to set colors easily
static void setColor(float r, float g, float b, float a = 1.0f) { 
    glColor4f(r, g, b, a); 
}

// Function to draw a filled circle
static void fillCircle(float cx, float cy, float r, int segs = 36) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy); 
    for (int i = 0; i <= segs; ++i) {
        float a = (float)i / segs * 2.0f * (float)M_PI;
        glVertex2f(cx + r * cosf(a), cy + r * sinf(a));
    }
    glEnd();
}

// Function to draw a rounded limb or bone
static void capsule(Vec2 p1, Vec2 p2, float r) {
    float dx = p2.x - p1.x;
    float dy = p2.y - p1.y;
    float len = sqrtf(dx*dx + dy*dy);
    
    // Draw circle if length is too small
    if (len < 1e-4f) { 
        fillCircle(p1.x, p1.y, r); 
        return; 
    }
    
    // Calculate perpendicular normal vectors
    float nx = -dy / len * r;
    float ny = dx / len * r;
    
    // Draw connecting rectangle
    glBegin(GL_QUADS);
    glVertex2f(p1.x + nx, p1.y + ny);
    glVertex2f(p2.x + nx, p2.y + ny);
    glVertex2f(p2.x - nx, p2.y - ny);
    glVertex2f(p1.x - nx, p1.y - ny);
    glEnd();
    
    // Draw joints
    fillCircle(p1.x, p1.y, r); 
    fillCircle(p2.x, p2.y, r);
}

// Function to draw the character's torso
static void taperQuad(Vec2 b, float bw, Vec2 t, float tw) {
    glBegin(GL_QUADS);
    glVertex2f(b.x - bw, b.y); 
    glVertex2f(b.x + bw, b.y); 
    glVertex2f(t.x + tw, t.y); 
    glVertex2f(t.x - tw, t.y); 
    glEnd();
}

// Main function to draw the human body parts
static void drawFigure(float ph, float air) {
    // Body part vertical positions
    const float HIP_Y=0.70f, SH_Y=1.18f, NK_Y=1.28f, HD_Y=1.48f;
    const float HD_R=0.135f; 

    // Limb segment lengths
    const float THIGH=0.38f, SHIN=0.34f, UPPER=0.30f, LOWER=0.26f, FOOT_L=0.10f;
    
    // Body part thickness
    const float RH=0.058f; 
    const float RS=0.050f; 
    const float RA=0.050f; 
    const float RF=0.045f; 
    const float RFT=0.040f; 
    const float RBD=0.072f; 
    const float RBT=0.058f; 
    
    // Calculate slight body lean while walking
    float lean = sinf(ph * 2.0f) * 0.025f;
    float hipX = lean;
    float shX = lean * 0.5f;

    // Limb swing amplitudes
    const float MAX_LEG = 0.68f; 
    const float MAX_ARM = 0.52f; 
    const float KB = 0.38f;      
    
    // Calculate opposite limb swings using Sine waves
    float legL = sinf(ph) * MAX_LEG + air * 0.22f;
    float legR = sinf(ph + (float)M_PI) * MAX_LEG - air * 0.22f;
    float armL = sinf(ph + (float)M_PI) * MAX_ARM - air * 0.28f;
    float armR = sinf(ph) * MAX_ARM + air * 0.28f;

    // Helper to calculate knee and foot positions
    auto getLeg = [&](float ang, bool useKnee) -> std::pair<Vec2, Vec2> {
        Vec2 knee = { hipX + sinf(ang) * THIGH, HIP_Y - cosf(ang) * THIGH };
        float ka = ang + ((ang > 0.0f) ? -1.0f : 1.0f) * KB * fabsf(sinf(ph)) * (useKnee ? 1.0f : 0.0f);
        return {knee, { knee.x + sinf(ka) * SHIN, knee.y - cosf(ka) * SHIN }};
    };

    // Helper to calculate elbow and hand positions
    auto getArm = [&](float ang, float sx) -> std::pair<Vec2, Vec2> {
        Vec2 elbow = { sx + sinf(ang) * UPPER, SH_Y - cosf(ang) * UPPER };
        float ea = ang + ((ang > 0.0f) ? 1.0f : -1.0f) * 0.42f * fabsf(sinf(ph));
        return {elbow, { elbow.x + sinf(ea) * LOWER, elbow.y - cosf(ea) * LOWER }};
    };

    // Body colors (dark for foreground, lighter for background)
    const float CLR_DARK[3] = {0.13f, 0.13f, 0.13f};
    const float CLR_MID[3] = {0.32f, 0.32f, 0.32f};

    // Draw background leg
    setColor(CLR_MID[0], CLR_MID[1], CLR_MID[2]);
    auto [bKnee, bFoot] = getLeg(legL, !air);
    capsule({hipX, HIP_Y}, bKnee, RH); 
    capsule(bKnee, bFoot, RS);         
    float bFa = atan2f(bFoot.y - bKnee.y, bFoot.x - bKnee.x);
    capsule(bFoot, {bFoot.x + cosf(bFa) * FOOT_L, bFoot.y + sinf(bFa) * FOOT_L * 0.3f}, RFT); 

    // Draw background arm
    float bSx = shX - 0.11f; 
    auto [bElbow, bHand] = getArm(armL, bSx);
    capsule({bSx, SH_Y}, bElbow, RA); 
    capsule(bElbow, bHand, RF);       

    // Draw torso
    setColor(CLR_DARK[0], CLR_DARK[1], CLR_DARK[2]);
    taperQuad({hipX, HIP_Y}, RBD, {shX, SH_Y}, RBT); 
    fillCircle(hipX - RBD, HIP_Y, RBD * 0.15f);      
    fillCircle(hipX + RBD, HIP_Y, RBD * 0.15f);
    capsule({hipX - RBD * 0.8f, HIP_Y}, {hipX + RBD * 0.8f, HIP_Y}, RBD * 0.12f); 
    capsule({shX - RBT * 0.9f, SH_Y}, {shX + RBT * 0.9f, SH_Y}, RBT * 0.12f);     

    // Draw neck and head
    capsule({shX, SH_Y}, {shX, NK_Y}, 0.04f); 
    fillCircle(shX, HD_Y, HD_R);              

    // Draw foreground leg
    setColor(CLR_DARK[0], CLR_DARK[1], CLR_DARK[2]);
    auto [fKnee, fFoot] = getLeg(legR, !air);
    capsule({hipX, HIP_Y}, fKnee, RH); 
    capsule(fKnee, fFoot, RS);         
    float fFa = atan2f(fFoot.y - fKnee.y, fFoot.x - fKnee.x);
    capsule(fFoot, {fFoot.x + cosf(fFa) * FOOT_L, fFoot.y + sinf(fFa) * FOOT_L * 0.3f}, RFT); 

    // Draw foreground arm
    float fSx = shX + 0.11f; 
    auto [fElbow, fHand] = getArm(armR, fSx);
    capsule({fSx, SH_Y}, fElbow, RA); 
    capsule(fElbow, fHand, RF);       
}

// Main display function to render the scene
static void display() {
    // Clear screen
    glClearColor(0.86f, 0.84f, 0.80f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    // Draw solid ground
    setColor(0.55f, 0.48f, 0.36f);
    glBegin(GL_QUADS);
    glVertex2f(-6.0f, -0.12f); 
    glVertex2f(6.0f, -0.12f);
    glVertex2f(6.0f, 0.0f); 
    glVertex2f(-6.0f, 0.0f);
    glEnd();

    // Draw scrolling ground grid
    setColor(0.45f, 0.38f, 0.28f);
    glBegin(GL_LINES);
    for (int i = -30; i < 30; i += 2) {
        glVertex2f(i * 0.3f - charX * 0.1f, 0.0f);
        glVertex2f(i * 0.3f - charX * 0.1f, -0.10f);
    }
    glEnd();

    // Draw the character (flipped if facing left)
    glPushMatrix(); 
    glScalef((float)dir, 1.0f, 1.0f); 
    drawFigure(phase, 0.0f);
    glPopMatrix();  

    // Draw text HUD using 2D projection
    const char* info = "ARROW: walk   ESC: quit";
    int ww = glutGet(GLUT_WINDOW_WIDTH);
    int wh = glutGet(GLUT_WINDOW_HEIGHT);
    
    glMatrixMode(GL_PROJECTION); 
    glPushMatrix(); 
    glLoadIdentity(); 
    gluOrtho2D(0, ww, 0, wh);
    
    glMatrixMode(GL_MODELVIEW); 
    glPushMatrix(); 
    glLoadIdentity();
    
    // Render text string
    setColor(0.2f, 0.2f, 0.2f, 1.0f);
    int tw = glutBitmapLength(GLUT_BITMAP_HELVETICA_12, (const unsigned char*)info);
    glRasterPos2i((ww - tw) / 2, 18); 
    for (const char* p = info; *p; ++p) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *p);
    }
    
    // Restore 3D projection
    glMatrixMode(GL_PROJECTION); 
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW); 
    glPopMatrix();

    // Swap buffers
    glutSwapBuffers();
}

// Timer function to update physics and animation
static void timer(int) {
    int now = glutGet(GLUT_ELAPSED_TIME);
    float dt = (now - lastMs) / 1000.0f;
    lastMs = now;
    
    // Cap delta time to prevent large jumps
    if (dt > 0.05f) {
        dt = 0.05f;
    }

    // Process movement
    moving = keyLeft || keyRight;
    
    if (keyLeft) { 
        dir = -1; 
        charX -= WALK_SPEED * dt; 
    }
    if (keyRight) { 
        dir = 1;  
        charX += WALK_SPEED * dt; 
    }
    
    // Advance walk animation phase if moving
    if (moving) {
        phase += WALK_RATE * dt;
    }

    // Trigger frame redraw
    glutPostRedisplay();
    
    // Schedule next frame (~60 FPS)
    glutTimerFunc(16, timer, 0);
}

// Handle arrow key press
static void specialDown(int key, int, int) {
    if (key == GLUT_KEY_LEFT)  keyLeft  = true;
    if (key == GLUT_KEY_RIGHT) keyRight = true;
}

// Handle arrow key release
static void specialUp(int key, int, int) {
    if (key == GLUT_KEY_LEFT)  keyLeft  = false;
    if (key == GLUT_KEY_RIGHT) keyRight = false;
}

// Handle standard key press (ESC to quit)
static void keyDown(unsigned char key, int, int) { 
    if (key == 27) {
        exit(0); 
    }
}

// Maintain aspect ratio when window is resized
static void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION); 
    glLoadIdentity();
    
    float asp = (float)w / (h > 0 ? h : 1);
    glOrtho(-asp, asp, -0.15, 2.5, -1, 1);
    
    glMatrixMode(GL_MODELVIEW); 
    glLoadIdentity();
}

// Program entry point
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