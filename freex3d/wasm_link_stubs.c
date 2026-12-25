void visit_check_sound(void *a, void *b) { (void)a; (void)b; }
void render_AudioClip(void *node) { (void)node; }
void render_Sound(void *node) { (void)node; }
unsigned char glUnmapBuffer(unsigned int target) { (void)target; return 1; }

void* gluNewNurbsRenderer(void) { return 0; }
void gluDeleteNurbsRenderer(void *r) { (void)r; }
void gluNurbsProperty(void *r, int p, float v) { (void)r; (void)p; (void)v; }
void gluNurbsCallbackData(void *r, void *d) { (void)r; (void)d; }
void gluNurbsCallback(void *r, int w, void (*fn)(void)) { (void)r; (void)w; (void)fn; }
void gluBeginCurve(void *r) { (void)r; }
void gluNurbsCurve(void *r, int nk, float *k, int s, float *c, int o, int t) {
    (void)r; (void)nk; (void)k; (void)s; (void)c; (void)o; (void)t;
}
void gluEndCurve(void *r) { (void)r; }
void gluBeginSurface(void *r) { (void)r; }
void gluNurbsSurface(void *r, int sk, float *s, int tk, float *t, int ss, int ts, float *c, int so, int to, int ty) {
    (void)r; (void)sk; (void)s; (void)tk; (void)t; (void)ss; (void)ts; (void)c; (void)so; (void)to; (void)ty;
}
void gluEndSurface(void *r) { (void)r; }
void gluBeginTrim(void *r) { (void)r; }
void gluPwlCurve(void *r, int c, float *d, int s, int t) { (void)r; (void)c; (void)d; (void)s; (void)t; }
void gluEndTrim(void *r) { (void)r; }
