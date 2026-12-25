/**
 *    Name:        gl_functions.h
 *    Description: the few names, numbers and functions of OpenGL and OpenGL ES the window port's shaders use
 *    Version:     0.1.0
 *    Created:     25-12-2026
 *    Modified:    25-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    GL's functions come from SDL_GL_GetProcAddress, and its names and numbers are written here: nothing is
 *    linked, and no header of GL's or GLES's is needed, on any system. Each file that includes this has its own
 *    pointers to them (static: a system's GL library may have functions of the same names), and loads them
 *    itself: gl_load_functions those of OpenGL 2 and OpenGL ES 2 (gl_present.c), gl_load_functions_3 those of
 *    OpenGL 3.0 and OpenGL ES 3.0 too (gl_mixer.c). SDL's renderer must have its context current: a call to
 *    SDL_FlushRenderer before any of them. OutRunners' port's file, with glGetError.
 */
#ifndef SEGASONIC_GL_FUNCTIONS_H
#define SEGASONIC_GL_FUNCTIONS_H

#include "port_sdl.h"    /* (SDL 3, or SDL 3's names over SDL 2: a handheld's, SEGASONIC_SDL2_LAYER) */

#include <stdbool.h>

#if defined(_WIN32) && !defined(_WIN64)
#define GL_API __stdcall
#else
#define GL_API
#endif

typedef unsigned int GLenum;
typedef unsigned int GLuint;
typedef int GLint;
typedef int GLsizei;
typedef float GLfloat;
typedef unsigned char GLboolean;
typedef unsigned char GLubyte;
typedef char GLchar;

/* (the numbers are the same in OpenGL and OpenGL ES) */
#define GL_FALSE                         0
#define GL_NONE                          0
#define GL_NO_ERROR                      0
#define GL_TRIANGLES                     0x0004
#define GL_TRIANGLE_STRIP                0x0005
#define GL_COLOR                         0x1800
#define GL_UNSIGNED_BYTE                 0x1401
#define GL_UNSIGNED_SHORT                0x1403
#define GL_UNSIGNED_INT                  0x1405
#define GL_FLOAT                         0x1406
#define GL_RGBA                          0x1908
#define GL_RENDERER                      0x1F01
#define GL_VERSION                       0x1F02
#define GL_EXTENSIONS                    0x1F03
#define GL_TEXTURE_2D                    0x0DE1
#define GL_UNPACK_ROW_LENGTH             0x0CF2
#define GL_UNPACK_ALIGNMENT              0x0CF5
#define GL_PACK_ROW_LENGTH               0x0D02
#define GL_PACK_ALIGNMENT                0x0D05
#define GL_NEAREST                       0x2600
#define GL_LINEAR                        0x2601
#define GL_TEXTURE_MAG_FILTER            0x2800
#define GL_TEXTURE_MIN_FILTER            0x2801
#define GL_TEXTURE_BASE_LEVEL            0x813C
#define GL_TEXTURE_MAX_LEVEL             0x813D
#define GL_VIEWPORT                      0x0BA2
#define GL_SCISSOR_TEST                  0x0C11
#define GL_BLEND                         0x0BE2
#define GL_TEXTURE_BINDING_2D            0x8069
#define GL_TEXTURE0                      0x84C0
#define GL_TEXTURE1                      0x84C1
#define GL_ACTIVE_TEXTURE                0x84E0
#define GL_ARRAY_BUFFER                  0x8892
#define GL_ARRAY_BUFFER_BINDING          0x8894
#define GL_VERTEX_ATTRIB_ARRAY_ENABLED   0x8622
#define GL_VERTEX_ATTRIB_ARRAY_SIZE      0x8623
#define GL_VERTEX_ATTRIB_ARRAY_STRIDE    0x8624
#define GL_VERTEX_ATTRIB_ARRAY_TYPE      0x8625
#define GL_VERTEX_ATTRIB_ARRAY_NORMALIZED 0x886A
#define GL_VERTEX_ATTRIB_ARRAY_BUFFER_BINDING 0x889F
#define GL_VERTEX_ATTRIB_ARRAY_POINTER   0x8645
#define GL_MAX_VERTEX_ATTRIBS            0x8869
#define GL_FRAGMENT_SHADER               0x8B30
#define GL_VERTEX_SHADER                 0x8B31
#define GL_COMPILE_STATUS                0x8B81
#define GL_LINK_STATUS                   0x8B82
#define GL_SHADING_LANGUAGE_VERSION      0x8B8C
#define GL_CURRENT_PROGRAM               0x8B8D
/* (OpenGL 3.0, OpenGL ES 3.0) */
#define GL_R8UI                          0x8232
#define GL_R16UI                         0x8234
#define GL_RGBA16UI                      0x8D76
#define GL_RGBA32UI                      0x8D70
#define GL_R32UI                         0x8236
#define GL_RG8UI                         0x8238
#define GL_RG_INTEGER                    0x8228
#define GL_RG16UI                        0x823A
#define GL_COLOR_ATTACHMENT1             0x8CE1
#define GL_COLOR_ATTACHMENT2             0x8CE2
#define GL_MAX_TEXTURE_SIZE              0x0D33
#define GL_MAX_ARRAY_TEXTURE_LAYERS      0x88FF
#define GL_RED_INTEGER                   0x8D94
#define GL_RGBA_INTEGER                  0x8D99
#define GL_TEXTURE_2D_ARRAY              0x8C1A
#define GL_TEXTURE_BINDING_2D_ARRAY      0x8C1D
#define GL_FRAMEBUFFER                   0x8D40
#define GL_READ_FRAMEBUFFER              0x8CA8
#define GL_DRAW_FRAMEBUFFER              0x8CA9
#define GL_DRAW_FRAMEBUFFER_BINDING      0x8CA6
#define GL_READ_FRAMEBUFFER_BINDING      0x8CAA
#define GL_COLOR_ATTACHMENT0             0x8CE0
#define GL_FRAMEBUFFER_COMPLETE          0x8CD5

/* OpenGL 2, OpenGL ES 2 */
#define GL_FUNCTIONS(F) \
	F(void, glActiveTexture, (GLenum texture)) \
	F(void, glAttachShader, (GLuint program, GLuint shader)) \
	F(void, glBindAttribLocation, (GLuint program, GLuint index, const GLchar *name)) \
	F(void, glBindBuffer, (GLenum target, GLuint buffer)) \
	F(void, glBindTexture, (GLenum target, GLuint texture)) \
	F(void, glCompileShader, (GLuint shader)) \
	F(GLuint, glCreateProgram, (void)) \
	F(GLuint, glCreateShader, (GLenum type)) \
	F(void, glDeleteShader, (GLuint shader)) \
	F(void, glDisable, (GLenum cap)) \
	F(void, glDisableVertexAttribArray, (GLuint index)) \
	F(void, glDrawArrays, (GLenum mode, GLint first, GLsizei count)) \
	F(void, glEnable, (GLenum cap)) \
	F(void, glEnableVertexAttribArray, (GLuint index)) \
	F(void, glGetIntegerv, (GLenum name, GLint *values)) \
	F(void, glGetProgramInfoLog, (GLuint program, GLsizei size, GLsizei *length, GLchar *log)) \
	F(void, glGetProgramiv, (GLuint program, GLenum name, GLint *value)) \
	F(void, glGetShaderInfoLog, (GLuint shader, GLsizei size, GLsizei *length, GLchar *log)) \
	F(void, glGetShaderiv, (GLuint shader, GLenum name, GLint *value)) \
	F(GLenum, glGetError, (void)) \
	F(const GLubyte *, glGetString, (GLenum name)) \
	F(void, glGetTexParameteriv, (GLenum target, GLenum name, GLint *value)) \
	F(GLint, glGetUniformLocation, (GLuint program, const GLchar *name)) \
	F(void, glGetVertexAttribiv, (GLuint index, GLenum name, GLint *value)) \
	F(void, glGetVertexAttribPointerv, (GLuint index, GLenum name, void **pointer)) \
	F(GLboolean, glIsEnabled, (GLenum cap)) \
	F(void, glLinkProgram, (GLuint program)) \
	F(void, glShaderSource, (GLuint shader, GLsizei count, const GLchar *const *source, const GLint *length)) \
	F(void, glTexParameteri, (GLenum target, GLenum name, GLint value)) \
	F(void, glUniform1f, (GLint location, GLfloat value)) \
	F(void, glUniform1i, (GLint location, GLint value)) \
	F(void, glUniform2f, (GLint location, GLfloat x, GLfloat y)) \
	F(void, glUniform2i, (GLint location, GLint x, GLint y)) \
	F(void, glUniform3i, (GLint location, GLint x, GLint y, GLint z)) \
	F(void, glUniform3iv, (GLint location, GLsizei count, const GLint *values)) \
	F(void, glUniform4f, (GLint location, GLfloat x, GLfloat y, GLfloat z, GLfloat w)) \
	F(void, glUseProgram, (GLuint program)) \
	F(void, glVertexAttribPointer, (GLuint index, GLint size, GLenum type, GLboolean normalized, GLsizei stride, \
		const void *pointer)) \
	F(void, glViewport, (GLint x, GLint y, GLsizei width, GLsizei height))

/* OpenGL 3.0, OpenGL ES 3.0 */
#define GL_FUNCTIONS_3(F) \
	F(void, glBindFramebuffer, (GLenum target, GLuint framebuffer)) \
	F(GLenum, glCheckFramebufferStatus, (GLenum target)) \
	F(void, glFramebufferTexture2D, (GLenum target, GLenum attachment, GLenum texture_target, GLuint texture, \
		GLint level)) \
	F(void, glFramebufferTextureLayer, (GLenum target, GLenum attachment, GLuint texture, GLint level, GLint layer)) \
	F(void, glDrawBuffers, (GLsizei count, const GLenum *buffers)) \
	F(void, glClearBufferuiv, (GLenum buffer, GLint draw_buffer, const GLuint *value)) \
	F(void, glGenFramebuffers, (GLsizei count, GLuint *framebuffers)) \
	F(void, glGenTextures, (GLsizei count, GLuint *textures)) \
	F(void, glPixelStorei, (GLenum name, GLint value)) \
	F(void, glReadPixels, (GLint x, GLint y, GLsizei width, GLsizei height, GLenum format, GLenum type, \
		void *pixels)) \
	F(void, glTexImage3D, (GLenum target, GLint level, GLint internal_format, GLsizei width, GLsizei height, \
		GLsizei depth, GLint border, GLenum format, GLenum type, const void *pixels)) \
	F(void, glTexSubImage3D, (GLenum target, GLint level, GLint x, GLint y, GLint z, GLsizei width, \
		GLsizei height, GLsizei depth, GLenum format, GLenum type, const void *pixels))

#define GL_DECLARE(result, name, parameters) static result (GL_API *name) parameters;
GL_FUNCTIONS(GL_DECLARE)
GL_FUNCTIONS_3(GL_DECLARE)
#undef GL_DECLARE

#define GL_LOAD(result, name, parameters) \
	loaded = (*(void **)&name = (void *)SDL_GL_GetProcAddress(#name)) != NULL && loaded;

static inline bool gl_load_functions(void)
{
	bool loaded = true;

	GL_FUNCTIONS(GL_LOAD)
	return loaded;
}

static inline bool gl_load_functions_3(void)
{
	bool loaded = gl_load_functions();

	GL_FUNCTIONS_3(GL_LOAD)
	return loaded;
}

#undef GL_LOAD

#endif
