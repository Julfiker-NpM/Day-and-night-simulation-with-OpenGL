/*
 * Day / Night landscape — OpenGL, fixed pipeline.
 * Grayscale still image: vertical split (left = day, right = night), like Day Night simulation.jpg.
 * No animation. Windows: Win32 + OpenGL unless USE_GLUT.
 */
#if defined(_WIN32) && !defined(USE_GLUT)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <GL/gl.h>
#include <GL/glu.h>
#else
#include <GL/glut.h>
#endif
#include <math.h>
#include <stdlib.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

/* Split-screen reference: static scene (left = day, right = night). */
static int g_winW = 900;
static int g_winH = 600;

/* Precomputed star positions (NDC), fixed seed */
#define NUM_STARS 80
static float g_starX[NUM_STARS];
static float g_starY[NUM_STARS];

static void initStars(void) {
    unsigned seed = 12345u;
    int i;
    for (i = 0; i < NUM_STARS; i++) {
        seed = seed * 1103515245u + 12345u;
        g_starX[i] = (float)(seed & 0xFFFF) / 65535.0f * 2.0f - 1.0f;
        seed = seed * 1103515245u + 12345u;
        /* Keep stars in upper sky only (above mountains), like reference */
        g_starY[i] = (float)(seed & 0xFFFF) / 65535.0f * 0.55f + 0.22f;
    }
}

static void drawCircle(float cx, float cy, float r, int segments) {
    int i;
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (i = 0; i <= segments; i++) {
        float a = (float)(2.0 * M_PI * i / segments);
        glVertex2f(cx + cosf(a) * r, cy + sinf(a) * r);
    }
    glEnd();
}

static void drawEllipse(float cx, float cy, float rx, float ry, int segments) {
    int i;
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (i = 0; i <= segments; i++) {
        float a = (float)(2.0 * M_PI * i / segments);
        glVertex2f(cx + cosf(a) * rx, cy + sinf(a) * ry);
    }
    glEnd();
}

static void gray(float v) {
    glColor3f(v, v, v);
}

static void skyGradientDay(void) {
    glBegin(GL_QUADS);
    gray(0.94f);
    glVertex2f(-1.0f, 1.0f);
    glVertex2f(1.0f, 1.0f);
    gray(0.86f);
    glVertex2f(1.0f, -0.15f);
    glVertex2f(-1.0f, -0.15f);
    glEnd();
}

static void skyGradientNight(void) {
    glBegin(GL_QUADS);
    gray(0.06f);
    glVertex2f(-1.0f, 1.0f);
    glVertex2f(1.0f, 1.0f);
    gray(0.2f);
    glVertex2f(1.0f, -0.15f);
    glVertex2f(-1.0f, -0.15f);
    glEnd();
}

static void drawMountains(float dayF) {
    if (dayF < 0.35f) {
        gray(0.11f);
        glBegin(GL_TRIANGLES);
        glVertex2f(-1.0f, -0.12f);
        glVertex2f(-0.35f, 0.42f);
        glVertex2f(0.05f, -0.12f);
        glVertex2f(-0.2f, -0.12f);
        glVertex2f(0.25f, 0.52f);
        glVertex2f(0.65f, -0.12f);
        glVertex2f(0.4f, -0.12f);
        glVertex2f(0.85f, 0.38f);
        glVertex2f(1.0f, -0.12f);
        glEnd();
        return;
    }
    gray(0.42f);
    glBegin(GL_TRIANGLES);
    glVertex2f(-1.0f, -0.12f);
    glVertex2f(-0.35f, 0.42f);
    glVertex2f(0.05f, -0.12f);
    glEnd();
    gray(0.5f);
    glBegin(GL_TRIANGLES);
    glVertex2f(-0.2f, -0.12f);
    glVertex2f(0.25f, 0.52f);
    glVertex2f(0.65f, -0.12f);
    glEnd();
    gray(0.45f);
    glBegin(GL_TRIANGLES);
    glVertex2f(0.4f, -0.12f);
    glVertex2f(0.85f, 0.38f);
    glVertex2f(1.0f, -0.12f);
    glEnd();

    gray(0.93f);
    glBegin(GL_TRIANGLES);
    glVertex2f(-0.38f, 0.38f);
    glVertex2f(-0.35f, 0.42f);
    glVertex2f(-0.32f, 0.38f);
    glVertex2f(0.18f, 0.48f);
    glVertex2f(0.25f, 0.52f);
    glVertex2f(0.32f, 0.48f);
    glVertex2f(0.78f, 0.34f);
    glVertex2f(0.85f, 0.38f);
    glVertex2f(0.92f, 0.34f);
    glEnd();
}

static void drawRiver(float dayF) {
    gray(0.18f + 0.38f * dayF);
    glBegin(GL_POLYGON);
    glVertex2f(-1.0f, -0.35f);
    glVertex2f(-0.2f, -0.42f);
    glVertex2f(0.3f, -0.38f);
    glVertex2f(1.0f, -0.35f);
    glVertex2f(1.0f, -1.0f);
    glVertex2f(-1.0f, -1.0f);
    glEnd();
}

static void drawRiverRipples(float dayF) {
    int i;
    gray(0.28f + 0.38f * dayF);
    glLineWidth(1.0f);
    glBegin(GL_LINES);
    for (i = -14; i <= 14; i++) {
        float x = i * 0.065f;
        float y = -0.37f + 0.012f * sinf(x * 14.0f);
        glVertex2f(x - 0.045f, y);
        glVertex2f(x + 0.045f, y);
    }
    glEnd();
}

static void drawGround(float dayF) {
    gray(0.22f + 0.48f * dayF);
    glBegin(GL_QUADS);
    glVertex2f(-1.0f, -0.12f);
    glVertex2f(1.0f, -0.12f);
    glVertex2f(1.0f, -0.35f);
    glVertex2f(-1.0f, -0.35f);
    glEnd();
}

static void drawTree(float x, float baseY, float dayF, float scale) {
    float s = scale;
    float trunkW = 0.03f * s;
    float trunkH = 0.18f * s;

    gray(0.12f + 0.22f * dayF);
    glBegin(GL_QUADS);
    glVertex2f(x - trunkW, baseY);
    glVertex2f(x + trunkW, baseY);
    glVertex2f(x + trunkW, baseY + trunkH);
    glVertex2f(x - trunkW, baseY + trunkH);
    glEnd();

    gray(0.2f + 0.35f * dayF);
    drawCircle(x, baseY + trunkH + 0.1f * s, 0.12f * s, 32);
    drawCircle(x - 0.08f * s, baseY + trunkH + 0.02f * s, 0.09f * s, 24);
    drawCircle(x + 0.08f * s, baseY + trunkH + 0.02f * s, 0.09f * s, 24);
}

static void drawPine(float x, float baseY, float h, float dayF) {
    if (dayF < 0.2f) {
        gray(0.05f);
    } else {
        gray(0.22f + 0.18f * dayF);
    }
    glBegin(GL_TRIANGLES);
    glVertex2f(x, baseY + h);
    glVertex2f(x - 0.06f, baseY + 0.02f);
    glVertex2f(x + 0.06f, baseY + 0.02f);
    glEnd();
    glBegin(GL_TRIANGLES);
    glVertex2f(x, baseY + h * 0.65f);
    glVertex2f(x - 0.08f, baseY + 0.02f);
    glVertex2f(x + 0.08f, baseY + 0.02f);
    glEnd();
}

static void drawForestLine(float dayF) {
    float x;
    for (x = -0.95f; x < 0.95f; x += 0.07f) {
        float jitter = 0.015f * sinf(x * 31.0f);
        drawPine(x + jitter, -0.13f, 0.14f + 0.04f * sinf(x * 17.0f), dayF);
    }
}

static void drawHouse(float dayF) {
    float hx = 0.52f;
    float base = -0.12f;

    gray(dayF < 0.35f ? 0.22f : 0.58f);
    glBegin(GL_QUADS);
    glVertex2f(hx - 0.14f, base);
    glVertex2f(hx + 0.14f, base);
    glVertex2f(hx + 0.14f, base + 0.16f);
    glVertex2f(hx - 0.14f, base + 0.16f);
    glEnd();

    gray(dayF < 0.35f ? 0.14f : 0.38f);
    glBegin(GL_TRIANGLES);
    glVertex2f(hx - 0.17f, base + 0.16f);
    glVertex2f(hx + 0.17f, base + 0.16f);
    glVertex2f(hx, base + 0.28f);
    glEnd();

    gray(dayF < 0.35f ? 0.12f : 0.36f);
    glBegin(GL_QUADS);
    glVertex2f(hx + 0.06f, base + 0.22f);
    glVertex2f(hx + 0.11f, base + 0.22f);
    glVertex2f(hx + 0.11f, base + 0.32f);
    glVertex2f(hx + 0.06f, base + 0.32f);
    glEnd();

    /* Day: dark windows/door (unlit); night: bright (lit) */
    gray(dayF < 0.35f ? 0.92f : 0.14f);
    glBegin(GL_QUADS);
    glVertex2f(hx - 0.1f, base + 0.08f);
    glVertex2f(hx - 0.04f, base + 0.08f);
    glVertex2f(hx - 0.04f, base + 0.13f);
    glVertex2f(hx - 0.1f, base + 0.13f);
    glVertex2f(hx + 0.04f, base + 0.08f);
    glVertex2f(hx + 0.1f, base + 0.08f);
    glVertex2f(hx + 0.1f, base + 0.13f);
    glVertex2f(hx + 0.04f, base + 0.13f);
    glEnd();

    gray(dayF < 0.35f ? 0.9f : 0.12f);
    glBegin(GL_QUADS);
    glVertex2f(hx - 0.03f, base);
    glVertex2f(hx + 0.03f, base);
    glVertex2f(hx + 0.03f, base + 0.09f);
    glVertex2f(hx - 0.03f, base + 0.09f);
    glEnd();
}

static void drawFlowers(float dayF) {
    int i;
    static const float pos[][2] = {
        {-0.85f, -0.22f}, {-0.75f, -0.24f}, {-0.9f, -0.26f},
        {0.75f, -0.23f}, {0.88f, -0.25f}, {-0.82f, -0.28f}, {0.8f, -0.27f}
    };
    for (i = 0; i < 7; i++) {
        gray(0.35f + 0.45f * dayF);
        drawCircle(pos[i][0], pos[i][1], 0.014f, 12);
    }
}

static void drawHouseBushes(float dayF) {
    float hx = 0.52f;
    float base = -0.13f;
    gray(0.15f + 0.35f * dayF);
    drawEllipse(hx - 0.2f, base, 0.07f, 0.045f, 20);
    drawEllipse(hx + 0.17f, base, 0.065f, 0.04f, 18);
}

static void drawCloud(float cx, float cy, float dayF, float s) {
    gray(dayF > 0.4f ? 0.88f : 0.2f);
    drawEllipse(cx, cy, 0.12f * s, 0.06f * s, 24);
    drawEllipse(cx + 0.1f * s, cy - 0.02f * s, 0.1f * s, 0.05f * s, 20);
    drawEllipse(cx - 0.09f * s, cy - 0.01f * s, 0.09f * s, 0.05f * s, 20);
}

static void drawStarsNightPanel(void) {
    int i;
    glPointSize(2.5f);
    glBegin(GL_POINTS);
    for (i = 0; i < NUM_STARS; i++) {
        gray(0.92f);
        glVertex2f(g_starX[i], g_starY[i]);
    }
    glEnd();
    glLineWidth(1.0f);
    gray(0.88f);
    glBegin(GL_LINES);
    for (i = 0; i < 28; i++) {
        float x = g_starX[i];
        float y = g_starY[i];
        float s = 0.012f;
        glVertex2f(x - s, y);
        glVertex2f(x + s, y);
        glVertex2f(x, y - s);
        glVertex2f(x, y + s);
    }
    glEnd();
}

static void drawSunTopLeft(void) {
    float sx = -0.66f;
    float sy = 0.74f;
    int i;
    gray(0.96f);
    drawCircle(sx, sy, 0.1f, 48);
    gray(0.72f);
    glLineWidth(1.5f);
    glBegin(GL_LINES);
    for (i = 0; i < 12; i++) {
        float a = (float)(2.0 * M_PI * i / 12.0);
        glVertex2f(sx + cosf(a) * 0.14f, sy + sinf(a) * 0.14f);
        glVertex2f(sx + cosf(a) * 0.2f, sy + sinf(a) * 0.2f);
    }
    glEnd();
}

static void drawMoonTopRight(void) {
    float mx = 0.62f;
    float my = 0.72f;
    gray(0.94f);
    drawCircle(mx, my, 0.065f, 40);
    gray(0.07f);
    drawCircle(mx + 0.03f, my, 0.06f, 36);
}

static void drawCornerBush(float dayF, int isLeft) {
    float x = isLeft ? -0.88f : 0.86f;
    float y = -0.92f;
    gray(dayF > 0.4f ? 0.28f : 0.07f);
    glBegin(GL_TRIANGLES);
    glVertex2f(x, y + 0.14f);
    glVertex2f(x - 0.1f, y);
    glVertex2f(x - 0.05f, y + 0.02f);
    glVertex2f(x, y + 0.16f);
    glVertex2f(x + 0.05f, y + 0.02f);
    glVertex2f(x + 0.1f, y);
    glEnd();
}

static void setupPanelOrtho(int pw, int ph) {
    float aspect = (float)pw / (float)ph;
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    if (aspect >= 1.0f) {
        glOrtho(-aspect, aspect, -1.0f, 1.0f, -1.0f, 1.0f);
    } else {
        glOrtho(-1.0f, 1.0f, -1.0f / aspect, 1.0f / aspect, -1.0f, 1.0f);
    }
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

static void renderHalf(int isDay) {
    float dayF = isDay ? 1.0f : 0.1f;

    if (isDay) {
        skyGradientDay();
        drawCloud(-0.55f, 0.68f, 1.0f, 1.0f);
        drawCloud(-0.05f, 0.58f, 1.0f, 0.92f);
        drawCloud(0.42f, 0.64f, 1.0f, 0.88f);
        drawSunTopLeft();
    } else {
        skyGradientNight();
        drawStarsNightPanel();
        drawMoonTopRight();
    }

    drawMountains(dayF);
    drawGround(dayF);
    drawRiver(dayF);
    drawRiverRipples(dayF);
    drawForestLine(dayF);
    drawTree(-0.55f, -0.13f, dayF, 1.0f);
    drawHouse(dayF);
    drawHouseBushes(dayF);
    drawFlowers(dayF);
    drawCornerBush(dayF, isDay);
}

static void display(void) {
    int half;
    int w = g_winW;
    int h = g_winH;
    if (w <= 0) w = 900;
    if (h <= 0) h = 600;

    glClear(GL_COLOR_BUFFER_BIT);

    half = w / 2;
    glViewport(0, 0, half, h);
    setupPanelOrtho(half, h);
    renderHalf(1);

    glViewport(half, 0, w - half, h);
    setupPanelOrtho(w - half, h);
    renderHalf(0);

#if !defined(_WIN32) || defined(USE_GLUT)
    glutSwapBuffers();
#endif
}

static void applyViewport(int w, int h) {
    if (w <= 0) w = 1;
    if (h <= 0) h = 1;
    g_winW = w;
    g_winH = h;
}

#if defined(_WIN32) && !defined(USE_GLUT)

static HDC g_hdc;
static HGLRC g_hglrc;

static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE: {
        PIXELFORMATDESCRIPTOR pfd;
        int pf;
        g_hdc = GetDC(hwnd);
        ZeroMemory(&pfd, sizeof(pfd));
        pfd.nSize = sizeof(pfd);
        pfd.nVersion = 1;
        pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
        pfd.iPixelType = PFD_TYPE_RGBA;
        pfd.cColorBits = 32;
        pfd.cDepthBits = 24;
        pfd.iLayerType = PFD_MAIN_PLANE;
        pf = ChoosePixelFormat(g_hdc, &pfd);
        SetPixelFormat(g_hdc, pf, &pfd);
        g_hglrc = wglCreateContext(g_hdc);
        wglMakeCurrent(g_hdc, g_hglrc);
        glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
        initStars();
        {
            RECT r;
            GetClientRect(hwnd, &r);
            applyViewport((int)(r.right - r.left), (int)(r.bottom - r.top));
        }
        return 0;
    }
    case WM_DESTROY:
        wglMakeCurrent(NULL, NULL);
        wglDeleteContext(g_hglrc);
        ReleaseDC(hwnd, g_hdc);
        PostQuitMessage(0);
        return 0;
    case WM_SIZE:
        wglMakeCurrent(g_hdc, g_hglrc);
        {
            int ww = LOWORD(lParam);
            int hh = HIWORD(lParam);
            if (ww <= 0) ww = 1;
            if (hh <= 0) hh = 1;
            applyViewport(ww, hh);
        }
        InvalidateRect(hwnd, NULL, FALSE);
        return 0;
    case WM_KEYDOWN:
        if (wParam == VK_ESCAPE) {
            DestroyWindow(hwnd);
        }
        return 0;
    case WM_PAINT: {
        PAINTSTRUCT ps;
        BeginPaint(hwnd, &ps);
        wglMakeCurrent(g_hdc, g_hglrc);
        display();
        SwapBuffers(g_hdc);
        EndPaint(hwnd, &ps);
        return 0;
    }
    default:
        return DefWindowProc(hwnd, msg, wParam, lParam);
    }
}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE hPrev, LPSTR cmd, int show) {
    WNDCLASS wc;
    MSG msg;
    HWND hwnd;
    (void)hPrev;
    (void)cmd;
    wc.style = CS_OWNDC;
    wc.lpfnWndProc = WndProc;
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 0;
    wc.hInstance = hInst;
    wc.hIcon = LoadIcon(NULL, IDI_APPLICATION);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    wc.lpszMenuName = NULL;
    wc.lpszClassName = "DayNightLandscape";
    RegisterClass(&wc);
    hwnd = CreateWindow("DayNightLandscape", "Day and Night Landscape — OpenGL",
                          WS_OVERLAPPEDWINDOW | WS_VISIBLE,
                          CW_USEDEFAULT, CW_USEDEFAULT, 900, 600,
                          NULL, NULL, hInst, NULL);
    ShowWindow(hwnd, show);
    InvalidateRect(hwnd, NULL, FALSE);
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return (int)msg.wParam;
}

#else /* GLUT */

static void reshape(int w, int h) {
    applyViewport(w, h);
    glutPostRedisplay();
}

static void keyboard(unsigned char key, int x, int y) {
    (void)x;
    (void)y;
    if (key == 27 || key == 'q' || key == 'Q')
        exit(0);
}

int main(int argc, char **argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(900, 600);
    glutCreateWindow("Day and Night Landscape — OpenGL");
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    initStars();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutMainLoop();
    return 0;
}

#endif
