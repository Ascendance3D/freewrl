/* Fake of the parts of <emscripten/html5.h> that web_main.c uses. */
#pragma once
typedef int EM_BOOL;
#define EM_TRUE 1
#define EM_FALSE 0
#define EMSCRIPTEN_EVENT_KEYDOWN 2
#define EMSCRIPTEN_EVENT_KEYUP 3
#define EMSCRIPTEN_EVENT_MOUSEDOWN 5
#define EMSCRIPTEN_EVENT_MOUSEUP 6
#define EMSCRIPTEN_EVENT_MOUSEMOVE 8
#define EMSCRIPTEN_EVENT_WHEEL 9
#define EMSCRIPTEN_EVENT_TARGET_WINDOW ((const char *)2)
typedef struct { unsigned short button, buttons; long targetX, targetY; } EmscriptenMouseEvent;
typedef struct { EmscriptenMouseEvent mouse; double deltaY; } EmscriptenWheelEvent;
typedef struct { char key[32]; } EmscriptenKeyboardEvent;
typedef int EMSCRIPTEN_WEBGL_CONTEXT_HANDLE;
typedef struct { int majorVersion; EM_BOOL alpha, depth, stencil, antialias; } EmscriptenWebGLContextAttributes;
typedef EM_BOOL (*mouse_cb)(int, const EmscriptenMouseEvent *, void *);
typedef EM_BOOL (*wheel_cb)(int, const EmscriptenWheelEvent *, void *);
typedef EM_BOOL (*key_cb)(int, const EmscriptenKeyboardEvent *, void *);
void emscripten_set_canvas_element_size(const char *, int, int);
void emscripten_webgl_init_context_attributes(EmscriptenWebGLContextAttributes *);
EMSCRIPTEN_WEBGL_CONTEXT_HANDLE emscripten_webgl_create_context(const char *, const EmscriptenWebGLContextAttributes *);
void emscripten_webgl_make_context_current(EMSCRIPTEN_WEBGL_CONTEXT_HANDLE);
void emscripten_set_mousedown_callback(const char *, void *, int, mouse_cb);
void emscripten_set_mouseup_callback(const char *, void *, int, mouse_cb);
void emscripten_set_mousemove_callback(const char *, void *, int, mouse_cb);
void emscripten_set_wheel_callback(const char *, void *, int, wheel_cb);
void emscripten_set_keydown_callback(const char *, void *, int, key_cb);
void emscripten_set_keyup_callback(const char *, void *, int, key_cb);
