// The few old OpenGL 1 calls the generated engine makes, on WebGL 2. Everything it draws is flat, so points are moved into
// place here, turned into triangles and collected; they are drawn together until the picture or a setting changes.
// Written for this port. GPL-2.0, like the engine. hooks.h sends the engine's gl... calls to the k_... functions.
#include <GLES3/gl3.h>
#include <math.h>
#include <stddef.h>
#include <string.h>

typedef struct { float x, y, u, v; GLubyte c[4]; float add; } P;
enum { MAX = 6 * 4096 };
static P buf[MAX];
static int n;
typedef struct { float a, b, c, d, x, y; } M;          // x' = a*x + c*y + x,  y' = b*x + d*y + y
static M stack[2][32] = {{{1, 0, 0, 1, 0, 0}}, {{1, 0, 0, 1, 0, 0}}};
static int top[2], mode;                                 // 0: modelview, 1: projection
static GLuint tex, blank, prog, vbo, vao;
static int textured, adding, useV, useT, useC;
static const float *vp, *tp;
static const GLubyte *cp;
static GLubyte color[4] = {255, 255, 255, 255};
static float lineW = 1, vw = 1, vh = 1;
int k_draws, k_points;                                   // for measuring

static GLuint shader(GLenum kind, const char *s) { GLuint i = glCreateShader(kind); glShaderSource(i, 1, &s, NULL); glCompileShader(i); return i; }
static void start(void) {
    prog = glCreateProgram();
    glAttachShader(prog, shader(GL_VERTEX_SHADER, "#version 300 es\nlayout(location=0) in vec4 p; layout(location=1) in vec4 c; layout(location=2) in float a;"
        "out vec2 t; out vec4 k; out float q; void main() { gl_Position = vec4(p.xy, 0., 1.); t = p.zw; k = c; q = a; }"));
    glAttachShader(prog, shader(GL_FRAGMENT_SHADER, "#version 300 es\nprecision mediump float; in highp vec2 t; in vec4 k; in float q; uniform sampler2D s; out vec4 o;"
        "void main() { vec4 x = texture(s, t); o = vec4(q > .5 ? min(x.rgb + k.rgb, 1.) : x.rgb * k.rgb, x.a * k.a); }"));
    glLinkProgram(prog);
    glGenBuffers(1, &vbo); glGenVertexArrays(1, &vao); glBindVertexArray(vao); glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof buf, NULL, GL_STREAM_DRAW);
    glEnableVertexAttribArray(0); glVertexAttribPointer(0, 4, GL_FLOAT, 0, sizeof(P), 0);
    glEnableVertexAttribArray(1); glVertexAttribPointer(1, 4, GL_UNSIGNED_BYTE, 1, sizeof(P), (void *)offsetof(P, c));
    glEnableVertexAttribArray(2); glVertexAttribPointer(2, 1, GL_FLOAT, 0, sizeof(P), (void *)offsetof(P, add));
    glGenTextures(1, &blank); glActiveTexture(GL_TEXTURE0); glBindTexture(GL_TEXTURE_2D, blank);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, "\xff\xff\xff\xff");
    glBindTexture(GL_TEXTURE_2D, tex);
}
void k_flush(void) {
    if (!n) return;
    if (!prog) start();
    glUseProgram(prog); glBindVertexArray(vao); glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBindTexture(GL_TEXTURE_2D, textured && useT ? tex : blank);
    glBufferData(GL_ARRAY_BUFFER, n * sizeof(P), buf, GL_STREAM_DRAW);
    glDrawArrays(GL_TRIANGLES, 0, n);
    glBindTexture(GL_TEXTURE_2D, tex);
    k_draws++; k_points += n; n = 0;
}

static P point(int i) {
    M m = stack[0][top[0]], j = stack[1][top[1]];
    float X = vp[2 * i], Y = vp[2 * i + 1], x = m.a * X + m.c * Y + m.x, y = m.b * X + m.d * Y + m.y;
    P p = {j.a * x + j.c * y + j.x, j.b * x + j.d * y + j.y, 0, 0, {0}, adding};
    if (textured && useT && tp) { p.u = tp[2 * i]; p.v = tp[2 * i + 1]; }
    memcpy(p.c, useC && cp ? cp + 4 * i : color, 4);
    return p;
}
static void triangle(P a, P b, P c) { if (n + 3 > MAX) k_flush(); buf[n++] = a; buf[n++] = b; buf[n++] = c; }
static void line(P a, P b) {                             // WebGL's own lines are always one dot wide
    float w = lineW < 1 ? 1 : lineW, dx = (b.x - a.x) * vw, dy = (b.y - a.y) * vh, l = sqrtf(dx * dx + dy * dy);
    if (l < 1e-6f) return;
    dx /= l; dy /= l;
    float ex = dx * w * .25f / vw, ey = dy * w * .25f / vh, ox = -dy * w / vw, oy = dx * w / vh;
    a.x -= ex; a.y -= ey; b.x += ex; b.y += ey;
    P c = a, d = a, e = b, f = b;
    c.x += ox; c.y += oy; d.x -= ox; d.y -= oy; e.x += ox; e.y += oy; f.x -= ox; f.y -= oy;
    triangle(c, d, e); triangle(e, d, f);
}
void k_DrawArrays(GLenum kind, GLint first, GLsizei count) {
    if (!useV || !vp || count < 2) return;
    P a = point(first), b = point(first + 1), z = a;
    if (kind == GL_LINES) { for (int i = 0; i + 1 < count; i += 2) line(point(first + i), point(first + i + 1)); return; }
    if (kind == GL_LINE_STRIP || kind == GL_LINE_LOOP) {
        line(a, b);
        for (int i = 2; i < count; i++) { P c = point(first + i); line(b, c); b = c; }
        if (kind == GL_LINE_LOOP) line(b, z);
        return;
    }
    for (int i = 2; i < count; i++) { P c = point(first + i); triangle(a, b, c); if (kind == GL_TRIANGLE_STRIP) a = b; b = c; }
}

// Settings. Those that change the picture first draw what was collected.
void k_BindTexture(GLenum t, GLuint i) { if (i != tex) { k_flush(); tex = i; glBindTexture(t, i); } }
void k_Enable(GLenum c) { if (c == GL_BLEND) { k_flush(); glEnable(c); } else if (c == 0x0DE1 && !textured) { k_flush(); textured = 1; } }
void k_Disable(GLenum c) { if (c == GL_BLEND) { k_flush(); glDisable(c); } else if (c == 0x0DE1 && textured) { k_flush(); textured = 0; } }
static void array(GLenum a, int on) { if (a == 0x8074) useV = on; else if (a == 0x8076) useC = on; else if (a == 0x8078 && useT != on) { k_flush(); useT = on; } }
void k_EnableClientState(GLenum a) { array(a, 1); }
void k_DisableClientState(GLenum a) { array(a, 0); }
void k_VertexPointer(GLint s, GLenum t, GLsizei d, const void *p) { vp = p; }
void k_TexCoordPointer(GLint s, GLenum t, GLsizei d, const void *p) { tp = p; }
void k_ColorPointer(GLint s, GLenum t, GLsizei d, const void *p) { cp = p; }
void k_Color4ub(GLubyte r, GLubyte g, GLubyte b, GLubyte a) { color[0] = r; color[1] = g; color[2] = b; color[3] = a; }
void k_TexEnvi(GLenum t, GLenum p, GLint v) { adding = v == 0x0104; }
void k_Hint(GLenum a, GLenum b) {}
void k_LineWidth(GLfloat w) { lineW = w; }
void k_BlendFunc(GLenum a, GLenum b) { k_flush(); glBlendFunc(a, b); }
void k_ColorMask(GLboolean r, GLboolean g, GLboolean b, GLboolean a) { k_flush(); glColorMask(r, g, b, a); }
void k_Clear(GLbitfield m) { k_flush(); glClear(m); }
void k_Viewport(GLint x, GLint y, GLsizei w, GLsizei h) { k_flush(); vw = w; vh = h; glViewport(x, y, w, h); }
void k_BindFramebuffer(GLenum t, GLuint f) { k_flush(); glBindFramebuffer(t, f); }
void k_TexImage2D(GLenum t, GLint l, GLint i, GLsizei w, GLsizei h, GLint b, GLenum f, GLenum k, const void *p) { k_flush(); glTexImage2D(t, l, i, w, h, b, f, k, p); }
void k_TexParameteri(GLenum t, GLenum p, GLint v) { if (p != 0x8066) { k_flush(); glTexParameteri(t, p, v); } }
void k_DeleteTextures(GLsizei c, const GLuint *t) { k_flush(); glDeleteTextures(c, t); for (int i = 0; i < c; i++) if (t[i] == tex) tex = 0; }
void k_ReadPixels(GLint x, GLint y, GLsizei w, GLsizei h, GLenum f, GLenum t, void *p) { k_flush(); glReadPixels(x, y, w, h, f, t, p); }

// Places
void k_MatrixMode(GLenum m) { mode = m == 0x1701; }
void k_LoadIdentity(void) { stack[mode][top[mode]] = (M){1, 0, 0, 1, 0, 0}; }
void k_PushMatrix(void) { if (top[mode] < 31) { stack[mode][top[mode] + 1] = stack[mode][top[mode]]; top[mode]++; } }
void k_PopMatrix(void) { if (top[mode]) top[mode]--; }
void k_Translatef(GLfloat x, GLfloat y, GLfloat z) { M *m = &stack[mode][top[mode]]; m->x += m->a * x + m->c * y; m->y += m->b * x + m->d * y; }
void k_Scalef(GLfloat x, GLfloat y, GLfloat z) { M *m = &stack[mode][top[mode]]; m->a *= x; m->b *= x; m->c *= y; m->d *= y; }
void k_Rotatef(GLfloat deg, GLfloat x, GLfloat y, GLfloat z) {
    if (z == 0) return;
    float r = deg * (float)M_PI / 180 * (z < 0 ? -1 : 1), c = cosf(r), s = sinf(r);
    M *m = &stack[mode][top[mode]], o = *m;
    m->a = o.a * c + o.c * s; m->b = o.b * c + o.d * s; m->c = o.c * c - o.a * s; m->d = o.d * c - o.b * s;
}
