/**
 *    Name:        gl_present.c
 *    Description: the picture in the window through the GPU's own shader (gl_present.h)
 *    Version:     0.1.0
 *    Created:     25-12-2026
 *    Modified:    25-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    outrunners-port's file (its 2.0.7's), whose issues are the ones named here.
 *
 *    One shader for GLSL 1.00 (OpenGL ES 2 and later) and 1.10 (OpenGL 2 and later), drawn over the window's
 *    rectangle the picture takes. SMOOTH is the window port's sharp bilinear (the picture at a whole number of
 *    times, nearest, then bilinear to its size), worked out for each pixel instead of through a picture of that
 *    size; CRT is SMOOTH times the texture of its look make_crt_overlay (pixels.c) makes once for the picture's
 *    size: each game row a scanline, bright in its middle and dark at its edges, the window's columns red, green
 *    and blue phosphors in turn, and the corners a little darker. (Worked out for each pixel, with its sine, the
 *    look was too much for a Raspberry Pi 4's GPU: issue 81.) It runs for each pixel of the window, the most of
 *    any of the game's: what is the same for them all is worked out before (gl_present_draw), and SMOOTH and CRT
 *    are a program each, with nothing to choose in it (issue 86). CRT ARCADE is a program of its own, with no
 *    texture of a look: a tube's beam, glow and mask worked out for each pixel, for a GPU with room for it. The rectangle's rim, where the picture's edge has
 *    to be held, is a program of its own: what is inside it, nearly all, does without (33 instructions a pixel on a
 *    Raspberry Pi 4's GPU for CRT, where it was 44; SMOOTH 25, where it was 34).
 *
 *    GL's functions come from SDL_GL_GetProcAddress (gl_functions.h).
 */
#include "gl_present.h"
#include "gl_functions.h"

#include <stdio.h>
#include <string.h>

/* ---- the shader ---- */

#define ATTRIBUTE_CORNER 0    /* (the rectangle's corner, -1 to 1: its only vertex attribute) */

/* 'to_pixel' and 'to_look' take a corner to the picture's pixel (and half a one) and to CRT's look's texture there,
   worked out between the corners by the GPU for the pixels */
static const char vertex_source[] =
	"attribute vec2 corner;\n"
	"#ifndef RIM\n"
	"uniform vec4 to_pixel;\n"
	"varying vec2 pixel;\n"
	"#ifdef LOOK\n"
	"uniform vec4 to_look;\n"
	"varying vec2 look_at;\n"
	"#endif\n"
	"#endif\n"
	"void main()\n"
	"{\n"
	"	gl_Position = vec4(corner, 0.0, 1.0);\n"
	"#ifndef RIM\n"
	"	pixel = corner * to_pixel.xy + to_pixel.zw;\n"
	"#ifdef LOOK\n"
	"	look_at = corner * to_look.xy + to_look.zw;\n"
	"#endif\n"
	"#endif\n"
	"}\n";

/* RIM: the window's pixel (gl_FragCoord, from the framebuffer's bottom) is found in the picture, its texels from its top
   left, by 'to_pixel' (its xy times, its zw added; turned half round, or not, by their signs). Then sharp bilinear:
   within a game pixel the texture is read at its middle, but for its last 1/times on each side, where the next
   pixel's colour comes in (the texture's bilinear): the way from the nearest edge between two pixels, 'times' as
   long, to half a pixel at most. 'last' is the middle of the picture's last pixel, 'to_texture' takes a texel of the
   picture to the texture's coordinates, and 'to_look' the window's pixel to CRT's look's. LOOK and SWAP_RED_BLUE are
   defined where the program is CRT's and where the textures have their red and blue swapped (both of them).
   Inside the rim, the same place in fewer steps: 'pixel' has half a pixel more, so that its whole part is the edge and
   the rest the way from it, half a pixel more too; the way 'times' as long goes from 'least' to 'most' (half of 'times',
   and half a pixel to each side), and 'to_texture' takes that half of 'times' back */
static const char fragment_source[] =
	"#ifdef GL_ES\n"
	"#ifdef GL_FRAGMENT_PRECISION_HIGH\n"
	"precision highp float;\n"
	"#else\n"
	"precision mediump float;\n"
	"#endif\n"
	"#endif\n"
	"uniform sampler2D picture;\n"
	"uniform vec4 to_texture;\n"
	"uniform float times;\n"
	"#ifdef LOOK\n"
	"uniform sampler2D look;\n"
	"#endif\n"
	"#ifdef RIM\n"
	"uniform vec4 to_pixel;\n"
	"uniform vec2 last;\n"
	"#ifdef LOOK\n"
	"uniform vec4 to_look;\n"
	"#endif\n"
	"#else\n"
	"uniform float least;\n"
	"uniform float most;\n"
	"varying vec2 pixel;\n"
	"#ifdef LOOK\n"
	"varying vec2 look_at;\n"
	"#endif\n"
	"#endif\n"
	"void main()\n"
	"{\n"
	"#ifdef RIM\n"
	"	vec2 pixel = gl_FragCoord.xy * to_pixel.xy + to_pixel.zw;\n"
	"	vec2 edge = floor(pixel + 0.5);\n"
	"	vec2 at = clamp(edge + clamp((pixel - edge) * times, -0.5, 0.5), vec2(0.5), last);\n"
	"#ifdef LOOK\n"
	"	vec2 look_at = gl_FragCoord.xy * to_look.xy + to_look.zw;\n"
	"#endif\n"
	"#else\n"
	"	vec2 at = floor(pixel) + clamp(fract(pixel) * times, least, most);\n"
	"#endif\n"
	"	vec3 colour = texture2D(picture, at * to_texture.xy + to_texture.zw).rgb;\n"
	"#ifdef LOOK\n"
	"	colour *= texture2D(look, look_at).rgb;\n"
	"#endif\n"
	"#ifdef SWAP_RED_BLUE\n"
	"	colour = colour.bgr;\n"
	"#endif\n"
	"	gl_FragColor = vec4(colour, 1.0);\n"
	"}\n";

/* ---- CRT ARCADE's shader ---- */

/* A tube's picture, worked out in light and not in the picture's numbers. The beam draws each game row as a spot whose
   light falls off as a bell's: a dim one narrow, a bright one wider, with the same light a row whatever its width, so
   that the dark between two rows closes where the picture is bright. 'place' is the pixel from the picture's middle, -1
   to 1, its top first.
   A bell so wide has nothing that a line's place on it could turn into bands down the picture (issues 89 and 93): its
   second wave a row is 6% of the light at the most and its third under 0.1%, and three lines a row or more tell those
   apart from anything slower than the rows. Under three they do not, so that a dim spot is as wide as a bright one there
   ('spot': its second wave 0.4%), and narrower little by little up to four lines (a TV that makes 720 lines 1080 mixes
   them on their numbers, not their light: what a narrow spot loses there would show); and 'beams' takes the scanlines away little by little, none at two, as CRT's (pixels.c,
   scanline); at two exactly, 'shift' puts one line in the row's middle and the other at its edge.
   The glass: 'curve' bends the picture, and 'glow' of the light comes from around the pixel (four reads between
   pixels: the sixteen nearest).
   The mask: the columns let through green, or red and blue, in turn (no colour of its own on a screen whose pixels are
   red, green and blue side by side, and the same with red and blue swapped). What it takes from one column it gives the
   next, less of it the nearer to all the light, where there is no more to give: two columns have the picture's light */
static const char arcade_vertex_source[] =
	"attribute vec2 corner;\n"
	"uniform vec2 way;\n"
	"varying vec2 place;\n"
	"void main()\n"
	"{\n"
	"	gl_Position = vec4(corner, 0.0, 1.0);\n"
	"	place = corner * way;\n"
	"}\n";

static const char arcade_source[] =
	"#ifdef GL_ES\n"
	"#ifndef GL_FRAGMENT_PRECISION_HIGH\n"
	"#error CRT ARCADE needs highp\n"
	"#endif\n"
	"precision highp float;\n"
	"#endif\n"
	"#define TUBE_GAMMA 2.4\n"
	"#define SCREEN_GAMMA 2.2\n"
	"#define WIDEST_SPOT 0.4\n"    /* the brightest row's, in rows (where its light is 1/e) */
	"#define GLOW_REACH 1.25\n"    /* (game pixels) */
	"uniform sampler2D picture;\n"
	"uniform vec4 to_texture;\n"
	"uniform vec2 size;\n"         /* the picture's, in game pixels */
	"uniform vec2 shown;\n"        /* and in the window's */
	"uniform vec2 curve;\n"
	"uniform float spot;\n"        /* the dimmest row's */
	"uniform float beams;\n"
	"uniform float shift;\n"
	"uniform float glow;\n"
	"uniform float mask;\n"
	"uniform float column;\n"      /* a mask's column, in the window's pixels */
	"varying vec2 place;\n"
	"vec3 light_at(vec2 at)\n"
	"{\n"
	"	at = clamp(at, vec2(0.5), size - 0.5);\n"
	"	return pow(texture2D(picture, at * to_texture.xy + to_texture.zw).rgb, vec3(TUBE_GAMMA));\n"
	"}\n"
	"vec3 beam(vec3 light, float away)\n"
	"{\n"
	"	vec3 wide = spot + (WIDEST_SPOT - spot) * light * light * light;\n"
	"	vec3 off = away / wide;\n"
	"	return light * WIDEST_SPOT / wide * exp(-off * off);\n"
	"}\n"
	"void main()\n"
	"{\n"
	"	vec2 bent = place * (1.0 + curve * place.yx * place.yx);\n"
	"	vec2 glass = clamp((1.0 - abs(bent)) * shown * 0.5 + 0.5, 0.0, 1.0);\n"
	"	vec2 at = (bent * 0.5 + 0.5) * size;\n"
	"	float edge = floor(at.x - 0.5);\n"
	"	float across = at.x - 0.5 - edge;\n"
	"	float x = edge + 0.5 + across * across * (3.0 - 2.0 * across);\n"
	"	float y = at.y - 0.5 + shift;\n"
	"	float row = floor(y);\n"
	"	float down = y - row;\n"
	"	vec3 above = light_at(vec2(x, row + 0.5));\n"
	"	vec3 below = light_at(vec2(x, row + 1.5));\n"
	"	vec3 light = mix(mix(above, below, down), beam(above, down) + beam(below, 1.0 - down), beams);\n"
	"	vec3 around = light_at(at + vec2(-GLOW_REACH, -GLOW_REACH)) + light_at(at + vec2(GLOW_REACH, -GLOW_REACH))\n"
	"		+ light_at(at + vec2(-GLOW_REACH, GLOW_REACH)) + light_at(at + vec2(GLOW_REACH, GLOW_REACH));\n"
	"	light = clamp(mix(light, 0.25 * around, glow), 0.0, 1.0);\n"
	"	float green = 2.0 * step(1.0, mod(floor(gl_FragCoord.x / column), 2.0)) - 1.0;\n"
	"	light += mask * light * (1.0 - light) * vec3(-green, green, -green);\n"
	"	vec3 colour = pow(light * glass.x * glass.y, vec3(1.0 / SCREEN_GAMMA));\n"
	"#ifdef SWAP_RED_BLUE\n"
	"	colour = colour.bgr;\n"
	"#endif\n"
	"	gl_FragColor = vec4(colour, 1.0);\n"
	"}\n";

#define MOST_CURVE 0.12f    /* the curve at 100 of 100: how much farther a corner's columns are, of half the width */

static struct
{
	float curve, mask, glow;
} tube;

void gl_present_set_tube(float curve, float mask, float glow)
{
	tube.curve = curve;
	tube.mask = mask;
	tube.glow = glow;
}

/* A look's program, for the rim or inside it */
typedef struct look_program
{
	GLuint number;
	GLint to_pixel, to_texture, last, times, least, most, picture, look, to_look;
} look_program;

static struct
{
	bool tried;
	bool ready;
	bool swap_red_blue;    /* (SDL's GLES 2 keeps an ARGB texture's bytes as RGBA, its own shader swapping them) */
	look_program programs[2];    /* (gl_present_look's) */
	look_program rims[2];
	struct
	{
		GLuint number;    /* (0: not on this GPU) */
		GLint picture, to_texture, way, size, shown, curve, spot, beams, shift, glow, mask, column;
	} arcade;
} gl;

static GLuint compile(GLenum kind, const char *version, const char *defines, const char *source)
{
	const GLchar *const parts[3] = { version, defines, source };
	const GLuint shader = glCreateShader(kind);
	GLint compiled = 0;

	glShaderSource(shader, 3, parts, NULL);
	glCompileShader(shader);
	glGetShaderiv(shader, GL_COMPILE_STATUS, &compiled);
	if (!compiled)
	{
		char log[1024] = "";

		glGetShaderInfoLog(shader, sizeof(log), NULL, log);
		fprintf(stderr, "gl: the %s shader does not build: %s\n", kind == GL_VERTEX_SHADER ? "vertex" : "fragment", log);
		glDeleteShader(shader);
		return 0;
	}
	return shader;
}

/* A program of the two shaders, 0 where it does not build */
static GLuint link_program(const char *version, const char *defines, const char *vertex_text, const char *fragment_text)
{
	const GLuint vertex = compile(GL_VERTEX_SHADER, version, defines, vertex_text);
	const GLuint fragment = vertex ? compile(GL_FRAGMENT_SHADER, version, defines, fragment_text) : 0;
	GLuint number;
	GLint linked = 0;

	if (!fragment)
	{
		if (vertex)
			glDeleteShader(vertex);
		return 0;
	}
	number = glCreateProgram();
	glAttachShader(number, vertex);
	glAttachShader(number, fragment);
	glBindAttribLocation(number, ATTRIBUTE_CORNER, "corner");
	glLinkProgram(number);
	glDeleteShader(vertex);
	glDeleteShader(fragment);
	glGetProgramiv(number, GL_LINK_STATUS, &linked);
	if (!linked)
	{
		char log[1024] = "";

		glGetProgramInfoLog(number, sizeof(log), NULL, log);
		fprintf(stderr, "gl: the shader does not link: %s\n", log);
		return 0;
	}
	return number;
}

/* SMOOTH's or CRT's program built into 'program' */
static bool build(look_program *program, const char *version, const char *defines)
{
	program->number = link_program(version, defines, vertex_source, fragment_source);
	if (!program->number)
		return false;
	program->to_pixel = glGetUniformLocation(program->number, "to_pixel");
	program->to_texture = glGetUniformLocation(program->number, "to_texture");
	program->last = glGetUniformLocation(program->number, "last");
	program->times = glGetUniformLocation(program->number, "times");
	program->least = glGetUniformLocation(program->number, "least");
	program->most = glGetUniformLocation(program->number, "most");
	program->picture = glGetUniformLocation(program->number, "picture");
	program->look = glGetUniformLocation(program->number, "look");
	program->to_look = glGetUniformLocation(program->number, "to_look");
	return true;
}

bool gl_present_open(SDL_Renderer *renderer)
{
	const char *const name = SDL_GetRendererName(renderer);
	const bool es = name && strcmp(name, "opengles2") == 0;
	const char *const version = es ? "#version 100\n" : "#version 110\n";
	const char *driver;

	if (gl.tried)
		return gl.ready;
	gl.tried = true;
	if (!name || (!es && strcmp(name, "opengl") != 0))
		return false;
	if (!gl_load_functions())
	{
		fprintf(stderr, "gl: the renderer's GL lacks a function the shader needs\n");
		return false;
	}
	SDL_FlushRenderer(renderer);    /* (its context the current one) */
	if (!build(&gl.programs[GL_PRESENT_SMOOTH], version, es ? "#define SWAP_RED_BLUE\n" : "")
		|| !build(&gl.rims[GL_PRESENT_SMOOTH], version, es ? "#define RIM\n#define SWAP_RED_BLUE\n" : "#define RIM\n")
		|| !build(&gl.programs[GL_PRESENT_CRT], version, es ? "#define SWAP_RED_BLUE\n#define LOOK\n" : "#define LOOK\n")
		|| !build(&gl.rims[GL_PRESENT_CRT], version,
			es ? "#define RIM\n#define SWAP_RED_BLUE\n#define LOOK\n" : "#define RIM\n#define LOOK\n"))
		return false;
	/* (not on a Raspberry Pi: its GPU, V3D or VC4 by its driver's name, takes three frames' time for one of CRT ARCADE's
	   at 1080 lines: tools/pi4) */
	driver = (const char *)glGetString(GL_RENDERER);
	if (!driver || (!strstr(driver, "V3D") && !strstr(driver, "VC4")))
		gl.arcade.number = link_program(version, es ? "#define SWAP_RED_BLUE\n" : "", arcade_vertex_source,
			arcade_source);
	if (gl.arcade.number)
	{
		gl.arcade.picture = glGetUniformLocation(gl.arcade.number, "picture");
		gl.arcade.to_texture = glGetUniformLocation(gl.arcade.number, "to_texture");
		gl.arcade.way = glGetUniformLocation(gl.arcade.number, "way");
		gl.arcade.size = glGetUniformLocation(gl.arcade.number, "size");
		gl.arcade.shown = glGetUniformLocation(gl.arcade.number, "shown");
		gl.arcade.curve = glGetUniformLocation(gl.arcade.number, "curve");
		gl.arcade.spot = glGetUniformLocation(gl.arcade.number, "spot");
		gl.arcade.beams = glGetUniformLocation(gl.arcade.number, "beams");
		gl.arcade.shift = glGetUniformLocation(gl.arcade.number, "shift");
		gl.arcade.glow = glGetUniformLocation(gl.arcade.number, "glow");
		gl.arcade.mask = glGetUniformLocation(gl.arcade.number, "mask");
		gl.arcade.column = glGetUniformLocation(gl.arcade.number, "column");
	}
	gl.swap_red_blue = es;
	gl.ready = true;
	fprintf(stderr, "gl: the picture through the GPU's shader (%s)\n", name);
	return true;
}

bool gl_present_has_arcade(void)
{
	return gl.ready && gl.arcade.number;
}

/* The state of GL's the drawing changes, as it was */
typedef struct gl_state
{
	GLint program, active, texture, buffer, viewport[4], min_filter, mag_filter;
	GLboolean scissor, blend;
	GLint enabled, size, type, normalized, stride, attribute_buffer;
	void *pointer;
	uint32_t others;    /* (the other vertex attributes' arrays that were on, 1 to 31: one bit each) */
	GLuint look;        /* CRT's look on the second texture unit, 0 for none, and that unit's texture */
	GLint look_unit_texture, look_min_filter, look_mag_filter;
} gl_state;

static void keep_state(gl_state *state, GLuint texture, GLuint look)
{
	glGetIntegerv(GL_CURRENT_PROGRAM, &state->program);
	glGetIntegerv(GL_ACTIVE_TEXTURE, &state->active);
	glActiveTexture(GL_TEXTURE0);
	glGetIntegerv(GL_TEXTURE_BINDING_2D, &state->texture);
	glGetIntegerv(GL_ARRAY_BUFFER_BINDING, &state->buffer);
	glGetIntegerv(GL_VIEWPORT, state->viewport);
	state->scissor = glIsEnabled(GL_SCISSOR_TEST);
	state->blend = glIsEnabled(GL_BLEND);
	glGetVertexAttribiv(ATTRIBUTE_CORNER, GL_VERTEX_ATTRIB_ARRAY_ENABLED, &state->enabled);
	glGetVertexAttribiv(ATTRIBUTE_CORNER, GL_VERTEX_ATTRIB_ARRAY_SIZE, &state->size);
	glGetVertexAttribiv(ATTRIBUTE_CORNER, GL_VERTEX_ATTRIB_ARRAY_TYPE, &state->type);
	glGetVertexAttribiv(ATTRIBUTE_CORNER, GL_VERTEX_ATTRIB_ARRAY_NORMALIZED, &state->normalized);
	glGetVertexAttribiv(ATTRIBUTE_CORNER, GL_VERTEX_ATTRIB_ARRAY_STRIDE, &state->stride);
	glGetVertexAttribiv(ATTRIBUTE_CORNER, GL_VERTEX_ATTRIB_ARRAY_BUFFER_BINDING, &state->attribute_buffer);
	glGetVertexAttribPointerv(ATTRIBUTE_CORNER, GL_VERTEX_ATTRIB_ARRAY_POINTER, &state->pointer);
	/* The renderer's own vertex attributes' arrays go off while this draws (SDL's for OpenGL ES leaves its colour's
	   and its texture's corner's on, in its buffer of a few vertices): this draws only from ATTRIBUTE_CORNER, and a
	   GPU's driver reads every array that is on for every vertex drawn, past that buffer's end with the sprites'
	   thousands (NVIDIA's for OpenGL ES read it on the processor, and the game ended when the memory after it was
	   not there). They are put back as they were. */
	state->others = 0;
	{
		GLint most = 0;

		glGetIntegerv(GL_MAX_VERTEX_ATTRIBS, &most);
		for (GLint index = 1; index < most && index < 32; index++)
		{
			GLint on = 0;

			glGetVertexAttribiv((GLuint)index, GL_VERTEX_ATTRIB_ARRAY_ENABLED, &on);
			if (on)
			{
				state->others |= (uint32_t)1 << index;
				glDisableVertexAttribArray((GLuint)index);
			}
		}
	}
	state->look = look;
	if (look)
	{
		glActiveTexture(GL_TEXTURE1);
		glGetIntegerv(GL_TEXTURE_BINDING_2D, &state->look_unit_texture);
		glBindTexture(GL_TEXTURE_2D, look);
		glGetTexParameteriv(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, &state->look_min_filter);
		glGetTexParameteriv(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, &state->look_mag_filter);
		glActiveTexture(GL_TEXTURE0);
	}
	glBindTexture(GL_TEXTURE_2D, texture);
	glGetTexParameteriv(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, &state->min_filter);
	glGetTexParameteriv(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, &state->mag_filter);
}

static void put_state_back(const gl_state *state)
{
	if (state->look)
	{
		glActiveTexture(GL_TEXTURE1);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, state->look_min_filter);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, state->look_mag_filter);
		glBindTexture(GL_TEXTURE_2D, (GLuint)state->look_unit_texture);
		glActiveTexture(GL_TEXTURE0);
	}
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, state->min_filter);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, state->mag_filter);
	glBindTexture(GL_TEXTURE_2D, (GLuint)state->texture);
	glActiveTexture((GLenum)state->active);
	glBindBuffer(GL_ARRAY_BUFFER, (GLuint)state->attribute_buffer);
	glVertexAttribPointer(ATTRIBUTE_CORNER, state->size, (GLenum)state->type, (GLboolean)state->normalized,
		state->stride, state->pointer);
	if (!state->enabled)
		glDisableVertexAttribArray(ATTRIBUTE_CORNER);
	for (GLuint index = 1; index < 32; index++)
		if (state->others & (uint32_t)1 << index)
			glEnableVertexAttribArray(index);
	glBindBuffer(GL_ARRAY_BUFFER, (GLuint)state->buffer);
	if (state->scissor)
		glEnable(GL_SCISSOR_TEST);
	if (state->blend)
		glEnable(GL_BLEND);
	glViewport(state->viewport[0], state->viewport[1], state->viewport[2], state->viewport[3]);
	glUseProgram((GLuint)state->program);
}

/* The texture's GL number, and its texels for each unit of its coordinates */
static GLuint texture_number(SDL_Texture *texture, float *texels_x, float *texels_y)
{
	const SDL_PropertiesID properties = SDL_GetTextureProperties(texture);
	const bool es = gl.swap_red_blue;
	const Sint64 number = SDL_GetNumberProperty(properties,
		es ? SDL_PROP_TEXTURE_OPENGLES2_TEXTURE_NUMBER : SDL_PROP_TEXTURE_OPENGL_TEXTURE_NUMBER, 0);
	const Sint64 target = SDL_GetNumberProperty(properties,
		es ? SDL_PROP_TEXTURE_OPENGLES2_TEXTURE_TARGET_NUMBER : SDL_PROP_TEXTURE_OPENGL_TEXTURE_TARGET_NUMBER, 0);
	const float most_x = es ? 1.0f : SDL_GetFloatProperty(properties, SDL_PROP_TEXTURE_OPENGL_TEX_W_FLOAT, 1.0f);
	const float most_y = es ? 1.0f : SDL_GetFloatProperty(properties, SDL_PROP_TEXTURE_OPENGL_TEX_H_FLOAT, 1.0f);
	float width = 0.0f, height = 0.0f;

	if (target != GL_TEXTURE_2D || !SDL_GetTextureSize(texture, &width, &height) || most_x <= 0.0f || most_y <= 0.0f)
		return 0;    /* (a rectangle texture, GL without textures of any size: a shader of its own) */
	*texels_x = width / most_x;
	*texels_y = height / most_y;
	return (GLuint)number;
}

/* A rectangle of the picture's in the window ('left' to 'right' and 'bottom' to 'top', of its 'to' in pixels, from its
   bottom left) as two triangles' corners into 'into' */
static GLfloat *put_corners(GLfloat *into, const SDL_Rect *to, int left, int right, int bottom, int top)
{
	const GLfloat x0 = 2.0f * (GLfloat)left / (GLfloat)to->w - 1.0f, x1 = 2.0f * (GLfloat)right / (GLfloat)to->w - 1.0f;
	const GLfloat y0 = 2.0f * (GLfloat)bottom / (GLfloat)to->h - 1.0f, y1 = 2.0f * (GLfloat)top / (GLfloat)to->h - 1.0f;
	const GLfloat corners[12] = { x0, y0, x1, y0, x0, y1, x1, y0, x1, y1, x0, y1 };

	memcpy(into, corners, sizeof(corners));
	return into + 12;
}

/* CRT ARCADE over the rectangle whose corners are set */
static void draw_arcade(const SDL_Rect *from, const SDL_Rect *to, bool turned, float texels_x, float texels_y)
{
	const float lines = (float)to->h / (float)from->h;    /* (of the window's, a game row) */
	const bool two = to->h == 2 * from->h;
	/* (the bend makes the rows narrower toward the corners: only where they still have three lines there) */
	const float bend = tube.curve * MOST_CURVE;
	const float curve = lines >= 3.0f * (1.0f + bend * 4.0f / 3.0f) ? bend : 0.0f;

	glUseProgram(gl.arcade.number);
	glUniform1i(gl.arcade.picture, 0);
	glUniform4f(gl.arcade.to_texture, 1.0f / texels_x, 1.0f / texels_y, (GLfloat)from->x / texels_x,
		(GLfloat)from->y / texels_y);
	glUniform2f(gl.arcade.way, turned ? -1.0f : 1.0f, turned ? 1.0f : -1.0f);
	glUniform2f(gl.arcade.size, (GLfloat)from->w, (GLfloat)from->h);
	glUniform2f(gl.arcade.shown, (GLfloat)to->w, (GLfloat)to->h);
	glUniform2f(gl.arcade.curve, curve, curve * 4.0f / 3.0f);
	glUniform1f(gl.arcade.spot, two ? 0.3f : SDL_clamp(0.7f - 0.1f * lines, 0.3f, 0.4f));    /* (0.3 from four lines) */
	glUniform1f(gl.arcade.beams, two ? 1.0f : SDL_clamp(lines - 2.0f, 0.0f, 1.0f));
	glUniform1f(gl.arcade.shift, two ? 0.25f : 0.0f);
	glUniform1f(gl.arcade.glow, tube.glow);
	glUniform1f(gl.arcade.mask, tube.mask);
	glUniform1f(gl.arcade.column, (GLfloat)SDL_max(1, to->h / 1080));    /* (two pixels at 2160 lines: seen as at 1080) */
	glDrawArrays(GL_TRIANGLES, 0, 6);
}

bool gl_present_draw(SDL_Renderer *renderer, SDL_Texture *texture, const SDL_Rect *from, const SDL_Rect *to,
	bool turned, gl_present_look look, SDL_Texture *crt_look)
{
	int out_width = 0, out_height = 0;
	float texels_x = 0.0f, texels_y = 0.0f, look_texels_x = 1.0f, look_texels_y = 1.0f;
	GLuint number, look_number = 0;
	GLfloat corners[5 * 12], *end;    /* the rim's four sides (or all the rectangle), then what is inside them */
	/* (from the window's rows, bottom first, to the picture's, top first; turned, the columns the other way) */
	const float way_x = turned ? -1.0f : 1.0f, way_y = turned ? 1.0f : -1.0f;
	gl_state state;
	float left, first;    /* the framebuffer's column and row where the picture's first ones start */
	int bottom;
	int rim_x, rim_y;     /* half a game pixel of the window's, where the picture's edge is held */
	bool inside;

	if (!gl.ready || (look == GL_PRESENT_ARCADE && !gl.arcade.number) || to->w <= 0 || to->h <= 0 || from->w <= 0 || from->h <= 0)
		return false;
	SDL_FlushRenderer(renderer);
	if (!SDL_GetCurrentRenderOutputSize(renderer, &out_width, &out_height))
		return false;
	number = texture_number(texture, &texels_x, &texels_y);
	if (!number)
		return false;
	if (look == GL_PRESENT_CRT)
	{
		float width = 0.0f, height = 0.0f;

		if (!crt_look || !SDL_GetTextureSize(crt_look, &width, &height) || (int)width != to->w
			|| (int)height != to->h)
			return false;
		look_number = texture_number(crt_look, &look_texels_x, &look_texels_y);
		if (!look_number)
			return false;
	}
	keep_state(&state, number, look_number);
	bottom = out_height - (to->y + to->h);
	left = (float)(turned ? to->x + to->w : to->x);
	first = (float)(turned ? bottom : bottom + to->h);
	rim_x = (to->w + 2 * from->w - 1) / (2 * from->w);
	rim_y = (to->h + 2 * from->h - 1) / (2 * from->h);
	inside = look != GL_PRESENT_ARCADE && to->w > 2 * rim_x && to->h > 2 * rim_y;
	if (inside)
	{
		end = put_corners(corners, to, 0, to->w, 0, rim_y);
		end = put_corners(end, to, 0, to->w, to->h - rim_y, to->h);
		end = put_corners(end, to, 0, rim_x, rim_y, to->h - rim_y);
		end = put_corners(end, to, to->w - rim_x, to->w, rim_y, to->h - rim_y);
		put_corners(end, to, rim_x, to->w - rim_x, rim_y, to->h - rim_y);
	}
	else
		end = put_corners(corners, to, 0, to->w, 0, to->h);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	if (look_number)
	{
		glActiveTexture(GL_TEXTURE1);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
		glActiveTexture(GL_TEXTURE0);
	}
	glDisable(GL_SCISSOR_TEST);
	glDisable(GL_BLEND);
	glViewport(to->x, bottom, to->w, to->h);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glVertexAttribPointer(ATTRIBUTE_CORNER, 2, GL_FLOAT, GL_FALSE, 0, corners);
	glEnableVertexAttribArray(ATTRIBUTE_CORNER);
	if (look == GL_PRESENT_ARCADE)
		draw_arcade(from, to, turned, texels_x, texels_y);
	else for (int part = 0; part <= (int)inside; part++)
	{
		const look_program *const program = part ? &gl.programs[look] : &gl.rims[look];
		const float across = way_x * (float)from->w / (float)to->w, down = way_y * (float)from->h / (float)to->h;
		const float times = (float)SDL_max(1, SDL_min(to->w / from->w, to->h / from->h));
		/* (inside the rim from a corner, -1 to 1, not from the framebuffer's pixels: half the rectangle a unit, from its
		   middle) */
		const float half_x = part ? 0.5f * (float)to->w : 1.0f, half_y = part ? 0.5f * (float)to->h : 1.0f;
		const float middle_x = part ? (float)to->x + half_x : 0.0f, middle_y = part ? (float)bottom + half_y : 0.0f;
		const float more = part ? 0.5f : 0.0f, back = part ? 0.5f * times : 0.0f;

		glUseProgram(program->number);
		glUniform1i(program->picture, 0);
		if (look_number)
		{
			const float look_x = way_x / look_texels_x, look_y = way_y / look_texels_y;

			glUniform1i(program->look, 1);
			glUniform4f(program->to_look, look_x * half_x, look_y * half_y, (middle_x - left) * look_x,
				(middle_y - first) * look_y);
		}
		glUniform4f(program->to_pixel, across * half_x, down * half_y, (middle_x - left) * across + more,
			(middle_y - first) * down + more);
		glUniform4f(program->to_texture, 1.0f / texels_x, 1.0f / texels_y, ((GLfloat)from->x - back) / texels_x,
			((GLfloat)from->y - back) / texels_y);
		glUniform1f(program->times, times);
		if (part)
		{
			glUniform1f(program->least, 0.5f * times - 0.5f);
			glUniform1f(program->most, 0.5f * times + 0.5f);
		}
		else
			glUniform2f(program->last, (GLfloat)from->w - 0.5f, (GLfloat)from->h - 0.5f);
		glDrawArrays(GL_TRIANGLES, part ? 24 : 0, part ? 6 : (GLsizei)((end - corners) / 2));
	}
	put_state_back(&state);
	return true;
}
