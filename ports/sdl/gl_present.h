/**
 *    Name:        gl_present.h
 *    Description: the picture in the window through the GPU's own shader: SMOOTH's sharp bilinear and CRT's
 *                 scanlines, phosphors and vignette, and CRT ARCADE's tube (OPTIONS > VIDEO's PIXELS), on SDL's
 *                 OpenGL renderers
 *    Version:     0.1.0
 *    Created:     25-12-2026
 *    Modified:    25-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    Drawn in the renderer's own GL context, between its calls (SDL_FlushRenderer, which has SDL 3 forget the GL
 *    state it keeps), with the state it finds put back (outrunners-port's file). Where the renderer is not SDL 3's "opengl" or "opengles2"
 *    (Metal on Apple's systems, Direct3D, the software one), or the shader does not build, the window port draws
 *    as before: SMOOTH through a picture at a whole number of times, CRT's look as a texture over it, CRT ARCADE as CRT. Not in the
 *    handhelds' build (SDL 2's renderers keep a texture they are given bound in their cache: not tried there).
 */
#ifndef SEGASONIC_SDL_GL_PRESENT_H
#define SEGASONIC_SDL_GL_PRESENT_H

#include "port_sdl.h"

#include <stdbool.h>

/* What the shader draws */
typedef enum gl_present_look
{
	GL_PRESENT_SMOOTH,    /* sharp bilinear: square pixels with soft edges */
	GL_PRESENT_CRT,       /* the same, with scanlines, a phosphor mask and a little vignette */
	GL_PRESENT_ARCADE     /* a tube's beam, mask and glow, and its glass bent if asked (gl_present_set_tube) */
} gl_present_look;

/* CRT ARCADE's tube, each 0 to 1: how much the glass bends the picture (where that leaves three lines a game row), how deep the
   mask is, and how much of the light comes from around */
void gl_present_set_tube(float curve, float mask, float glow);

/* The renderer's GL and the shader, once: false where they are not there (and from then on) */
bool gl_present_open(SDL_Renderer *renderer);

/* Whether that GPU draws CRT ARCADE (gl_present_open first) */
bool gl_present_has_arcade(void);

/* The part 'from' of 'texture' (its texels) shown at 'to' (the renderer's output pixels), half round when
   'turned'; CRT's 'crt_look' the texture of its look at 'to''s size, each pixel's light (make_crt_overlay), not
   read for SMOOTH. The renderer's commands so far are drawn first. False: nothing drawn (no GL, CRT without its
   look, or CRT ARCADE where gl_present_has_arcade is false) */
bool gl_present_draw(SDL_Renderer *renderer, SDL_Texture *texture, const SDL_Rect *from, const SDL_Rect *to,
	bool turned, gl_present_look look, SDL_Texture *crt_look);

#endif
