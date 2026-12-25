/* Signatures copied from src/lib/libFreeWRL.h: keep them in step. */
#pragma once
#include <stdbool.h>
typedef struct { int width, height; bool fullscreen; } freewrl_params_t;
void *fwl_init_instance(void);
bool fwl_initFreeWRL(freewrl_params_t *params);
void fwl_setScreenDim(int wi, int he);
void fwl_startFreeWRL(const char *url);
int  fwl_handle_mouse(int mev, int button, int x, int y, int windex);
void fwl_do_keyPress(char kp, int type);
