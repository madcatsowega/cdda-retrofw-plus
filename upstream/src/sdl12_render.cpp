#if 0 /* Replaced by native RetroFW 2.3+ SDL2 (libSDL2 2.30.11) */
#include "../compat/SDL2/SDL.h"
#include <cstdio>
#include <cstring>
#include <new>

static const int RFW_W = 320;
static const int RFW_H = 480;
static SDL_Surface *g_screen = NULL;

static SDL_Surface *make_argb32(int w, int h)
{
#if SDL_BYTEORDER == SDL_BIG_ENDIAN
    return SDL_CreateRGBSurface(SDL_SWSURFACE, w, h, 32,
                                0xff000000, 0x00ff0000, 0x0000ff00, 0x000000ff);
#else
    return SDL_CreateRGBSurface(SDL_SWSURFACE, w, h, 32,
                                0x000000ff, 0x0000ff00, 0x00ff0000, 0xff000000);
#endif
}

/* Match the physical framebuffer (16-bit on the RS-97). Avoids SDL 1.2's
 * 32→16 blit, which can SIGBUS on MIPS due to unaligned 32-bit loads. */
static SDL_Surface *make_video_surf(int w, int h)
{
    if (g_screen && g_screen->format) {
        SDL_Surface *s = SDL_CreateRGBSurface(SDL_SWSURFACE, w, h,
                                              g_screen->format->BitsPerPixel,
                                              g_screen->format->Rmask,
                                              g_screen->format->Gmask,
                                              g_screen->format->Bmask,
                                              g_screen->format->Amask);
        if (s) {
            return s;
        }
    }
    return make_argb32(w, h);
}

SDL_Window *SDL_CreateWindow(const char *title, int, int, int, int, Uint32)
{
    SDL_WM_SetCaption(title ? title : "Cataclysm", NULL);
    SDL_ShowCursor(SDL_DISABLE);

    Uint32 flags = SDL_SWSURFACE | SDL_FULLSCREEN;
    SDL_Surface *screen = SDL_SetVideoMode(RFW_W, RFW_H, 16, flags);
    if (!screen) {
        screen = SDL_SetVideoMode(RFW_W, RFW_H, 32, flags);
    }
    if (!screen) {
        screen = SDL_SetVideoMode(RFW_W, RFW_H, 0, flags);
    }
    if (!screen) {
        /* last chance: windowed (host testing) */
        screen = SDL_SetVideoMode(RFW_W, RFW_H, 16, SDL_SWSURFACE);
    }
    if (!screen) {
        return NULL;
    }

    SDL_Window *win = new (std::nothrow) SDL_Window;
    if (!win) {
        return NULL;
    }
    win->screen = screen;
    win->w = screen->w;
    win->h = screen->h;
    g_screen = screen;
    return win;
}

void SDL_RFW_Splash(Uint8 r, Uint8 g, Uint8 b)
{
    if (!g_screen) {
        return;
    }
    SDL_ShowCursor(SDL_DISABLE);
    const Uint32 color = SDL_MapRGB(g_screen->format, r, g, b);
    SDL_FillRect(g_screen, NULL, color);
    SDL_Flip(g_screen);
}

void SDL_DestroyWindow(SDL_Window *window)
{
    delete window;
}

void SDL_GetWindowSize(SDL_Window *window, int *w, int *h)
{
    if (!window) {
        return;
    }
    if (w) {
        *w = window->w;
    }
    if (h) {
        *h = window->h;
    }
}

Uint32 SDL_GetWindowPixelFormat(SDL_Window *)
{
    return SDL_PIXELFORMAT_ARGB8888;
}

SDL_Renderer *SDL_CreateRenderer(SDL_Window *window, int, Uint32)
{
    if (!window || !window->screen) {
        return NULL;
    }
    SDL_Renderer *r = new (std::nothrow) SDL_Renderer;
    if (!r) {
        return NULL;
    }
    r->window = window;
    r->backbuffer = make_video_surf(window->w, window->h);
    if (!r->backbuffer) {
        delete r;
        return NULL;
    }
    SDL_FillRect(r->backbuffer, NULL, 0);
    r->target = r->backbuffer;
    r->r = r->g = r->b = 0;
    r->a = 255;
    r->clip.x = r->clip.y = 0;
    r->clip.w = window->w;
    r->clip.h = window->h;
    r->clip_enabled = 0;
    return r;
}

void SDL_DestroyRenderer(SDL_Renderer *renderer)
{
    if (!renderer) {
        return;
    }
    if (renderer->backbuffer) {
        SDL_FreeSurface(renderer->backbuffer);
    }
    delete renderer;
}

int SDL_SetRenderDrawBlendMode(SDL_Renderer *, int)
{
    return 0;
}

int SDL_SetRenderDrawColor(SDL_Renderer *renderer, Uint8 r, Uint8 g, Uint8 b, Uint8 a)
{
    if (!renderer) {
        return -1;
    }
    renderer->r = r;
    renderer->g = g;
    renderer->b = b;
    renderer->a = a;
    return 0;
}

int SDL_SetRenderTarget(SDL_Renderer *renderer, SDL_Texture *texture)
{
    if (!renderer) {
        return -1;
    }
    renderer->target = texture ? texture->surf : renderer->backbuffer;
    return renderer->target ? 0 : -1;
}

int SDL_RenderClear(SDL_Renderer *renderer)
{
    if (!renderer || !renderer->target) {
        return -1;
    }
    const Uint32 color = SDL_MapRGBA(renderer->target->format,
                                     renderer->r, renderer->g, renderer->b, renderer->a);
    return SDL_FillRect(renderer->target, NULL, color) == 0 ? 0 : -1;
}

int SDL_RenderFillRect(SDL_Renderer *renderer, const SDL_Rect *rect)
{
    if (!renderer || !renderer->target) {
        return -1;
    }
    const Uint32 color = SDL_MapRGBA(renderer->target->format,
                                     renderer->r, renderer->g, renderer->b, renderer->a);
    SDL_Rect copy;
    const SDL_Rect *r = rect;
    if (rect) {
        copy = *rect;
        r = &copy;
    }
    return SDL_FillRect(renderer->target, const_cast<SDL_Rect *>(r), color) == 0 ? 0 : -1;
}

static int blit_scaled(SDL_Surface *src, const SDL_Rect *srcrect,
                       SDL_Surface *dst, const SDL_Rect *dstrect)
{
    SDL_Rect s, d;
    if (srcrect) {
        s = *srcrect;
    } else {
        s.x = 0;
        s.y = 0;
        s.w = src->w;
        s.h = src->h;
    }
    if (dstrect) {
        d = *dstrect;
    } else {
        d.x = 0;
        d.y = 0;
        d.w = dst->w;
        d.h = dst->h;
    }
    if (d.w <= 0 || d.h <= 0 || s.w <= 0 || s.h <= 0) {
        return 0;
    }

    if (SDL_MUSTLOCK(src)) {
        SDL_LockSurface(src);
    }
    if (SDL_MUSTLOCK(dst)) {
        SDL_LockSurface(dst);
    }

    const int src_bpp = src->format->BytesPerPixel;
    const int dst_bpp = dst->format->BytesPerPixel;

    /* Fast path: unscaled same-format 16-bit copy (e.g. display_buffer -> backbuffer) */
    if (s.w == d.w && s.h == d.h && s.x == 0 && s.y == 0 && d.x == 0 && d.y == 0 &&
        src_bpp == dst_bpp && src->format->BitsPerPixel == dst->format->BitsPerPixel &&
        !(src->flags & SDL_SRCCOLORKEY) && src->format->Amask == 0) {
        const int rows = s.h < dst->h ? s.h : dst->h;
        const int bytes = s.w * src_bpp;
        for (int y = 0; y < rows; ++y) {
            memcpy(static_cast<Uint8 *>(dst->pixels) + y * dst->pitch,
                   static_cast<Uint8 *>(src->pixels) + y * src->pitch,
                   bytes);
        }
        if (SDL_MUSTLOCK(dst)) {
            SDL_UnlockSurface(dst);
        }
        if (SDL_MUSTLOCK(src)) {
            SDL_UnlockSurface(src);
        }
        return 0;
    }

    const bool has_colorkey = (src->flags & SDL_SRCCOLORKEY) != 0;
    const Uint32 colorkey = src->format->colorkey;
    const bool is_paletted = src->format->palette != NULL;

    for (int y = 0; y < d.h; ++y) {
        const int sy = s.y + (y * s.h) / d.h;
        if (sy < 0 || sy >= src->h) {
            continue;
        }
        const int dy = d.y + y;
        if (dy < 0 || dy >= dst->h) {
            continue;
        }
        Uint8 *src_row = static_cast<Uint8 *>(src->pixels) + sy * src->pitch;
        Uint8 *dst_row = static_cast<Uint8 *>(dst->pixels) + dy * dst->pitch;
        for (int x = 0; x < d.w; ++x) {
            const int sx = s.x + (x * s.w) / d.w;
            if (sx < 0 || sx >= src->w) {
                continue;
            }
            const int dx = d.x + x;
            if (dx < 0 || dx >= dst->w) {
                continue;
            }
            Uint32 pixel = 0;
            memcpy(&pixel, src_row + sx * src_bpp, src_bpp);
            if (has_colorkey && pixel == colorkey) {
                continue;
            }
            if (is_paletted && pixel == 0 && (src_bpp == 1)) {
                /* TTF_RenderUTF8_Solid sets palette index 0 as transparent background */
                continue;
            }
            Uint8 r, g, b, a;
            SDL_GetRGBA(pixel, src->format, &r, &g, &b, &a);
            if (a == 0) {
                continue;
            }
            if (a < 255 && dst->format->Amask == 0) {
                Uint32 dst_pix = 0;
                memcpy(&dst_pix, dst_row + dx * dst_bpp, dst_bpp);
                Uint8 dr, dg, db, da;
                SDL_GetRGBA(dst_pix, dst->format, &dr, &dg, &db, &da);
                r = static_cast<Uint8>((r * a + dr * (255 - a)) / 255);
                g = static_cast<Uint8>((g * a + dg * (255 - a)) / 255);
                b = static_cast<Uint8>((b * a + db * (255 - a)) / 255);
                a = 255;
            }
            const Uint32 out = SDL_MapRGBA(dst->format, r, g, b, a);
            memcpy(dst_row + dx * dst_bpp, &out, dst_bpp);
        }
    }
    if (SDL_MUSTLOCK(dst)) {
        SDL_UnlockSurface(dst);
    }
    if (SDL_MUSTLOCK(src)) {
        SDL_UnlockSurface(src);
    }
    return 0;
}

int SDL_RenderCopy(SDL_Renderer *renderer, SDL_Texture *texture,
                   const SDL_Rect *srcrect, const SDL_Rect *dstrect)
{
    if (!renderer || !renderer->target || !texture || !texture->surf) {
        return -1;
    }
    return blit_scaled(texture->surf, srcrect, renderer->target, dstrect);
}

int SDL_RenderCopyEx(SDL_Renderer *renderer, SDL_Texture *texture,
                     const SDL_Rect *srcrect, const SDL_Rect *dstrect,
                     const double, const SDL_Point *,
                     const SDL_RendererFlip)
{
    /* Rotations/flips ignored for the RS-97 PoC. */
    return SDL_RenderCopy(renderer, texture, srcrect, dstrect);
}

int SDL_RenderSetClipRect(SDL_Renderer *renderer, const SDL_Rect *rect)
{
    if (!renderer || !renderer->target) {
        return -1;
    }
    if (!rect) {
        SDL_SetClipRect(renderer->target, NULL);
        renderer->clip_enabled = 0;
        return 0;
    }
    renderer->clip = *rect;
    renderer->clip_enabled = 1;
    SDL_SetClipRect(renderer->target, &renderer->clip);
    return 0;
}

void SDL_RenderPresent(SDL_Renderer *renderer)
{
    if (!renderer || !renderer->window || !renderer->window->screen || !renderer->backbuffer) {
        return;
    }
    SDL_Surface *screen = renderer->window->screen;
    /* Same-format copy, byte-wise — no SDL blit converter. */
    if (SDL_MUSTLOCK(renderer->backbuffer)) {
        SDL_LockSurface(renderer->backbuffer);
    }
    if (SDL_MUSTLOCK(screen)) {
        SDL_LockSurface(screen);
    }
    const int rows = renderer->backbuffer->h < screen->h ? renderer->backbuffer->h : screen->h;
    const int bytes = renderer->backbuffer->pitch < screen->pitch ? renderer->backbuffer->pitch : screen->pitch;
    const Uint8 *srcp = static_cast<Uint8 *>(renderer->backbuffer->pixels);
    Uint8 *dstp = static_cast<Uint8 *>(screen->pixels);
    for (int y = 0; y < rows; ++y) {
        memcpy(dstp + y * screen->pitch, srcp + y * renderer->backbuffer->pitch, bytes);
    }
    if (SDL_MUSTLOCK(screen)) {
        SDL_UnlockSurface(screen);
    }
    if (SDL_MUSTLOCK(renderer->backbuffer)) {
        SDL_UnlockSurface(renderer->backbuffer);
    }
    SDL_Flip(screen);
}

SDL_Texture *SDL_CreateTexture(SDL_Renderer *, Uint32, int access, int w, int h)
{
    if (w <= 0 || h <= 0) {
        return NULL;
    }
    SDL_Texture *t = new (std::nothrow) SDL_Texture;
    if (!t) {
        return NULL;
    }
    if (access == SDL_TEXTUREACCESS_TARGET) {
        t->surf = make_video_surf(w, h);
    } else {
        t->surf = make_argb32(w, h);
    }
    if (!t->surf) {
        delete t;
        return NULL;
    }
    SDL_FillRect(t->surf, NULL, 0);
    return t;
}

SDL_Texture *SDL_CreateTextureFromSurface(SDL_Renderer *, SDL_Surface *surface)
{
    if (!surface) {
        return NULL;
    }
    SDL_Texture *t = new (std::nothrow) SDL_Texture;
    if (!t) {
        return NULL;
    }
    t->surf = make_argb32(surface->w, surface->h);
    if (!t->surf) {
        delete t;
        return NULL;
    }
    SDL_FillRect(t->surf, NULL, 0);
    blit_scaled(surface, NULL, t->surf, NULL);
    return t;
}

void SDL_DestroyTexture(SDL_Texture *texture)
{
    if (!texture) {
        return;
    }
    if (texture->surf) {
        SDL_FreeSurface(texture->surf);
    }
    delete texture;
}

SDL_PixelFormat *SDL_AllocFormat(Uint32)
{
    SDL_Surface *tmp = make_video_surf(1, 1);
    if (!tmp) {
        return NULL;
    }
    SDL_PixelFormat *fmt = static_cast<SDL_PixelFormat *>(malloc(sizeof(SDL_PixelFormat)));
    if (!fmt) {
        SDL_FreeSurface(tmp);
        return NULL;
    }
    memcpy(fmt, tmp->format, sizeof(SDL_PixelFormat));
    fmt->palette = NULL;
    SDL_FreeSurface(tmp);
    return fmt;
}

void SDL_FreeFormat(SDL_PixelFormat *format)
{
    free(format);
}

int SDL_SetSurfaceRLE(SDL_Surface *surface, int flag)
{
    if (!surface) {
        return -1;
    }
    if (flag) {
        surface->flags |= SDL_RLEACCEL;
    } else {
        surface->flags = static_cast<Uint32>(surface->flags & ~SDL_RLEACCEL);
    }
    return 0;
}
#endif
