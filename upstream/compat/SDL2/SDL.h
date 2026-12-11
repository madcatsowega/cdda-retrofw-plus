#ifndef CDDA_RETROFW_SDL2_COMPAT_H
#define CDDA_RETROFW_SDL2_COMPAT_H

/*
 * Minimal SDL2 API on top of RetroFW's real SDL 1.2 (fbcon) video.
 * The official 2.3 SDK libSDL2 is dummy-video only, so TILES builds
 * cannot talk to the JZ4760 framebuffer through it.
 */

#include <SDL.h>
#include <cstdlib>
#include <cstring>

#ifndef SDL_TRUE
#define SDL_TRUE 1
#define SDL_FALSE 0
#endif

#ifndef SDL_WINDOWPOS_CENTERED
#define SDL_WINDOWPOS_CENTERED 0x2FFF0000
#endif
#ifndef SDL_WINDOW_FULLSCREEN
#define SDL_WINDOW_FULLSCREEN 0x00000001
#endif

#define SDL_RENDERER_SOFTWARE      0x00000001
#define SDL_RENDERER_ACCELERATED   0x00000002
#define SDL_RENDERER_PRESENTVSYNC  0x00000004
#define SDL_RENDERER_TARGETTEXTURE 0x00000008

#define SDL_TEXTUREACCESS_STATIC   0
#define SDL_TEXTUREACCESS_STREAMING 1
#define SDL_TEXTUREACCESS_TARGET   2

#define SDL_PIXELFORMAT_ARGB8888   0x16362004u
#define SDL_PIXELFORMAT_RGB565     0x15151002u

#define SDL_BLENDMODE_NONE  0
#define SDL_BLENDMODE_BLEND 1

#ifndef SDL_FLIP_NONE
typedef enum {
    SDL_FLIP_NONE       = 0x00000000,
    SDL_FLIP_HORIZONTAL = 0x00000001,
    SDL_FLIP_VERTICAL   = 0x00000002
} SDL_RendererFlip;
#endif

/* SDL2 keyboard names used by sdltiles.cpp */
typedef SDL_keysym SDL_Keysym;
typedef SDLKey SDL_Keycode;

#ifndef SDLK_RETURN2
#define SDLK_RETURN2 SDLK_RETURN
#endif
#ifndef SDLK_KP_BACKSPACE
#define SDLK_KP_BACKSPACE SDLK_BACKSPACE
#endif

#ifndef SDL_SCANCODE_LALT
#define SDL_SCANCODE_LALT SDLK_LALT
#define SDL_SCANCODE_RALT SDLK_RALT
#endif

/* Window / wheel events do not exist in SDL 1.2; unused values so
 * the switch in CheckMessages still compiles. We never emit them. */
#ifndef SDL_WINDOWEVENT
#define SDL_WINDOWEVENT     0x80
#define SDL_WINDOWEVENT_SHOWN    1
#define SDL_WINDOWEVENT_EXPOSED  2
#define SDL_WINDOWEVENT_RESTORED 3
#define SDL_TEXTINPUT       0x81
#define SDL_MOUSEWHEEL      0x82
#endif

#ifndef SDL_BUTTON_LEFT
#define SDL_BUTTON_LEFT 1
#endif
#ifndef SDL_BUTTON_RIGHT
#define SDL_BUTTON_RIGHT 3
#endif

struct SDL_Window {
    SDL_Surface *screen;
    int w;
    int h;
};

struct SDL_Texture {
    SDL_Surface *surf;
};

struct SDL_Renderer {
    SDL_Window *window;
    SDL_Surface *backbuffer;
    SDL_Surface *target;
    Uint8 r, g, b, a;
    SDL_Rect clip;
    int clip_enabled;
};

struct SDL_Point {
    int x, y;
};

SDL_Window *SDL_CreateWindow(const char *title, int x, int y, int w, int h, Uint32 flags);
void SDL_DestroyWindow(SDL_Window *window);
void SDL_GetWindowSize(SDL_Window *window, int *w, int *h);
Uint32 SDL_GetWindowPixelFormat(SDL_Window *window);

SDL_Renderer *SDL_CreateRenderer(SDL_Window *window, int index, Uint32 flags);
void SDL_DestroyRenderer(SDL_Renderer *renderer);
int SDL_SetRenderDrawBlendMode(SDL_Renderer *renderer, int mode);
int SDL_SetRenderDrawColor(SDL_Renderer *renderer, Uint8 r, Uint8 g, Uint8 b, Uint8 a);
int SDL_SetRenderTarget(SDL_Renderer *renderer, SDL_Texture *texture);
int SDL_RenderClear(SDL_Renderer *renderer);
int SDL_RenderFillRect(SDL_Renderer *renderer, const SDL_Rect *rect);
int SDL_RenderCopy(SDL_Renderer *renderer, SDL_Texture *texture,
                   const SDL_Rect *srcrect, const SDL_Rect *dstrect);
int SDL_RenderCopyEx(SDL_Renderer *renderer, SDL_Texture *texture,
                     const SDL_Rect *srcrect, const SDL_Rect *dstrect,
                     const double angle, const SDL_Point *center,
                     const SDL_RendererFlip flip);
int SDL_RenderSetClipRect(SDL_Renderer *renderer, const SDL_Rect *rect);
void SDL_RenderPresent(SDL_Renderer *renderer);

SDL_Texture *SDL_CreateTexture(SDL_Renderer *renderer, Uint32 format,
                               int access, int w, int h);
SDL_Texture *SDL_CreateTextureFromSurface(SDL_Renderer *renderer, SDL_Surface *surface);
void SDL_DestroyTexture(SDL_Texture *texture);

SDL_PixelFormat *SDL_AllocFormat(Uint32 pixel_format);
void SDL_FreeFormat(SDL_PixelFormat *format);

int SDL_SetSurfaceRLE(SDL_Surface *surface, int flag);

/* Fill the physical framebuffer and flip it (bypass the 32-bit backbuffer). */
void SDL_RFW_Splash(Uint8 r, Uint8 g, Uint8 b);

#ifdef __cplusplus
/* SDL2 renamed this; 1.2 uses key *indexes* not scancodes. */
inline const Uint8 *SDL_GetKeyboardState(int *numkeys)
{
    return SDL_GetKeyState(numkeys);
}

inline int SDL_SetColorKey_Compat(SDL_Surface *surface, int flag, Uint32 key)
{
    return SDL_SetColorKey(surface, flag ? SDL_SRCCOLORKEY : 0, key);
}
#define SDL_SetColorKey SDL_SetColorKey_Compat
#endif /* __cplusplus */

#endif /* CDDA_RETROFW_SDL2_COMPAT_H */
