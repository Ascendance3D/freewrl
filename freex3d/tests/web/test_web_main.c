/* Native unit tests for web_main.c. The source is #included so that its
   static handlers are visible; its main() is renamed out of the way. */
#define main web_main_entry
#include "../../web_main.c"
#undef main
#include <string.h>

/* ---- fakes that record every call ---- */
static char calls[2048];
#define LOG(...) snprintf(calls + strlen(calls), sizeof calls - strlen(calls), __VA_ARGS__)
static void (*loop_fn)(void);

void *fwl_init_instance(void) { LOG("instance;"); return calls; }
bool fwl_initFreeWRL(freewrl_params_t *p) { LOG("init %dx%d fs=%d;", p->width, p->height, p->fullscreen); return true; }
void fwl_setScreenDim(int w, int h) { LOG("dim %dx%d;", w, h); }
void fwl_startFreeWRL(const char *u) { LOG("start %s;", u); }
int  fwl_handle_mouse(int m, int b, int x, int y, int w) { LOG("mouse %d %d %d %d %d;", m, b, x, y, w); return 0; }
void fwl_do_keyPress(char k, int t) { LOG("key %c %d;", k, t); }
void web_parser_step(void)  { LOG("parse;"); }
void web_texture_step(void) { LOG("texture;"); }
void web_display_step(void) { LOG("display;"); }
void emscripten_set_main_loop(void (*f)(void), int fps, int inf) { (void)fps; (void)inf; loop_fn = f; LOG("loop;"); }
void emscripten_set_canvas_element_size(const char *s, int w, int h) { (void)s; (void)w; (void)h; }
void emscripten_webgl_init_context_attributes(EmscriptenWebGLContextAttributes *a) { memset(a, 0, sizeof *a); }
EMSCRIPTEN_WEBGL_CONTEXT_HANDLE emscripten_webgl_create_context(const char *s, const EmscriptenWebGLContextAttributes *a)
{ (void)s; LOG("gl%d;", a->majorVersion); return 1; }
void emscripten_webgl_make_context_current(EMSCRIPTEN_WEBGL_CONTEXT_HANDLE c) { (void)c; LOG("current;"); }
#define CB(name, type) void name(const char *t, void *u, int c, type f) { (void)t; (void)u; (void)c; (void)f; }
CB(emscripten_set_mousedown_callback, mouse_cb) CB(emscripten_set_mouseup_callback, mouse_cb)
CB(emscripten_set_mousemove_callback, mouse_cb) CB(emscripten_set_wheel_callback, wheel_cb)
CB(emscripten_set_keydown_callback, key_cb)     CB(emscripten_set_keyup_callback, key_cb)

/* ---- tiny harness ---- */
static int failures, known;
static void check(const char *name, const char *want) {
    if (strcmp(calls, want)) { failures++; printf("FAIL  %s\n  want: %s\n  got:  %s\n", name, want, calls); }
    else printf("ok    %s\n", name);
    calls[0] = '\0';
}
static void mouse(int type, int button, int buttons) {
    EmscriptenMouseEvent e = { .button = button, .buttons = buttons, .targetX = 10, .targetY = 20 };
    on_mouse(type, &e, NULL);
}
static void wheel(double dy) {
    EmscriptenWheelEvent e = { .mouse = { .targetX = 10, .targetY = 20 }, .deltaY = dy };
    on_wheel(EMSCRIPTEN_EVENT_WHEEL, &e, NULL);
}
static void key(int type, const char *k) {
    EmscriptenKeyboardEvent e = {0};
    snprintf(e.key, sizeof e.key, "%s", k);
    on_key(type, &e, NULL);
}

int main(void) {
    mouse(EMSCRIPTEN_EVENT_MOUSEDOWN, 0, 1); check("left press",    "mouse 4 1 10 20 0;");
    mouse(EMSCRIPTEN_EVENT_MOUSEUP,   0, 0); check("left release",  "mouse 5 1 10 20 0;");
    mouse(EMSCRIPTEN_EVENT_MOUSEDOWN, 1, 4); check("middle press",  "mouse 4 2 10 20 0;");
    mouse(EMSCRIPTEN_EVENT_MOUSEDOWN, 2, 2); check("right press",   "mouse 4 3 10 20 0;");
    mouse(EMSCRIPTEN_EVENT_MOUSEMOVE, 0, 1); check("left drag",     "mouse 6 1 10 20 0;");
    wheel(-100); check("wheel up is button 4",   "mouse 4 4 10 20 0;mouse 5 4 10 20 0;");
    wheel(100);  check("wheel down is button 5", "mouse 4 5 10 20 0;mouse 5 5 10 20 0;");
    key(EMSCRIPTEN_EVENT_KEYDOWN, "e");     check("key down",            "key e 2;");
    key(EMSCRIPTEN_EVENT_KEYUP,   "e");     check("key up",              "key e 3;");
    key(EMSCRIPTEN_EVENT_KEYDOWN, "Shift"); check("named key ignored",   "");
    key(EMSCRIPTEN_EVENT_KEYDOWN, "");      check("empty key ignored",   "");
    render_frame(); check("frame order", "parse;texture;display;");
    web_main_entry(0, NULL);
    check("startup order", "gl2;current;instance;init 1024x768 fs=0;dim 1024x768;start /freewrlflowers.x3d;loop;");
    loop_fn(); check("main loop runs a frame", "parse;texture;display;");

    /* Known bug: on mousemove the browser reports button=0 whatever is held,
       so a right-drag reaches FreeWRL as button 1. */
    mouse(EMSCRIPTEN_EVENT_MOUSEMOVE, 0, 2);
    if (strcmp(calls, "mouse 6 3 10 20 0;")) { known++; printf("XFAIL right drag (got: %s)\n", calls); }
    else { failures++; printf("XPASS right drag: fixed, so make this a normal check\n"); }

    printf("\n%d failure(s), %d known bug(s)\n", failures, known);
    return failures != 0;
}
