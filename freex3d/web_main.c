#include <stdio.h>
#include <emscripten.h>
#include <emscripten/html5.h>
#include <libFreeWRL.h>

#ifndef KeyPress
#define KeyPress        2
#define KeyRelease      3
#define ButtonPress     4
#define ButtonRelease   5
#define MotionNotify    6
#endif

static int canvas_w = 1024;
static int canvas_h = 768;

static EM_BOOL on_mouse(int eventType, const EmscriptenMouseEvent *e, void *userData) {
    (void)userData;
    int action = (eventType == EMSCRIPTEN_EVENT_MOUSEDOWN) ? ButtonPress :
                 (eventType == EMSCRIPTEN_EVENT_MOUSEUP)   ? ButtonRelease : MotionNotify;
    int button = (e->button == 0) ? 1 : (e->button == 2) ? 3 : 2;
    fwl_handle_mouse(action, (unsigned int)button, (int)e->targetX, (int)e->targetY, 0);
    return EM_TRUE;
}

static EM_BOOL on_wheel(int eventType, const EmscriptenWheelEvent *e, void *userData) {
    (void)eventType;
    (void)userData;
    int button = (e->deltaY < 0) ? 4 : 5;
    fwl_handle_mouse(ButtonPress, (unsigned int)button, (int)e->mouse.targetX, (int)e->mouse.targetY, 0);
    fwl_handle_mouse(ButtonRelease, (unsigned int)button, (int)e->mouse.targetX, (int)e->mouse.targetY, 0);
    return EM_TRUE;
}

static EM_BOOL on_key(int eventType, const EmscriptenKeyboardEvent *e, void *userData) {
    (void)userData;
    int action = (eventType == EMSCRIPTEN_EVENT_KEYDOWN) ? KeyPress : KeyRelease;
    if (e->key[0] != '\0' && e->key[1] == '\0') {
        fwl_do_keyPress(e->key[0], action);
    }
    return EM_TRUE;
}

void web_parser_step(void);
void web_texture_step(void);
void web_display_step(void);

static void render_frame(void) {
    web_parser_step();
    web_texture_step();
    web_display_step();
}

int main(int argc, char **argv) {
    (void)argc;
    (void)argv;

    emscripten_set_canvas_element_size("#canvas", canvas_w, canvas_h);

    EmscriptenWebGLContextAttributes attrs;
    emscripten_webgl_init_context_attributes(&attrs);
    attrs.majorVersion = 2;
    attrs.alpha = EM_FALSE;
    attrs.depth = EM_TRUE;
    attrs.stencil = EM_TRUE;
    attrs.antialias = EM_TRUE;

    EMSCRIPTEN_WEBGL_CONTEXT_HANDLE ctx = emscripten_webgl_create_context("#canvas", &attrs);
    emscripten_webgl_make_context_current(ctx);

    freewrl_params_t params = {0};
    params.width = canvas_w;
    params.height = canvas_h;
    params.fullscreen = 0;

    fwl_init_instance();
    fwl_initFreeWRL(&params);
    fwl_setScreenDim(canvas_w, canvas_h);

    emscripten_set_mousedown_callback("#canvas", NULL, 1, on_mouse);
    emscripten_set_mouseup_callback("#canvas", NULL, 1, on_mouse);
    emscripten_set_mousemove_callback("#canvas", NULL, 1, on_mouse);
    emscripten_set_wheel_callback("#canvas", NULL, 1, on_wheel);
    emscripten_set_keydown_callback(EMSCRIPTEN_EVENT_TARGET_WINDOW, NULL, 1, on_key);
    emscripten_set_keyup_callback(EMSCRIPTEN_EVENT_TARGET_WINDOW, NULL, 1, on_key);

    fwl_startFreeWRL("/test.x3d");
    // fwl_startFreeWRL("/freewrlflowers.x3d");
    // fwl_startFreeWRL("/freewrlflowers2.x3d");

    emscripten_set_main_loop(render_frame, 0, 1);
    return 0;
}
