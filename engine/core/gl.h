#pragma once
// Minimal GL 3.3 core loader (only the functions the engine calls) and the off-screen target.
#include <SDL3/SDL_opengl.h>
#include "ore_api.h"

#define ORE_GL_FUNCS(X)                                                                                              \
  X(PFNGLGENFRAMEBUFFERSPROC, glGenFramebuffers) X(PFNGLBINDFRAMEBUFFERPROC, glBindFramebuffer)                      \
  X(PFNGLFRAMEBUFFERTEXTURE2DPROC, glFramebufferTexture2D) X(PFNGLGENRENDERBUFFERSPROC, glGenRenderbuffers)          \
  X(PFNGLBINDRENDERBUFFERPROC, glBindRenderbuffer) X(PFNGLRENDERBUFFERSTORAGEPROC, glRenderbufferStorage)            \
  X(PFNGLFRAMEBUFFERRENDERBUFFERPROC, glFramebufferRenderbuffer)                                                     \
  X(PFNGLCHECKFRAMEBUFFERSTATUSPROC, glCheckFramebufferStatus) X(PFNGLCREATESHADERPROC, glCreateShader)              \
  X(PFNGLSHADERSOURCEPROC, glShaderSource) X(PFNGLCOMPILESHADERPROC, glCompileShader)                                \
  X(PFNGLGETSHADERIVPROC, glGetShaderiv) X(PFNGLGETSHADERINFOLOGPROC, glGetShaderInfoLog)                            \
  X(PFNGLCREATEPROGRAMPROC, glCreateProgram) X(PFNGLATTACHSHADERPROC, glAttachShader)                                \
  X(PFNGLLINKPROGRAMPROC, glLinkProgram) X(PFNGLGETPROGRAMIVPROC, glGetProgramiv)                                    \
  X(PFNGLGETPROGRAMINFOLOGPROC, glGetProgramInfoLog) X(PFNGLUSEPROGRAMPROC, glUseProgram)                            \
  X(PFNGLGETUNIFORMLOCATIONPROC, glGetUniformLocation) X(PFNGLUNIFORMMATRIX4FVPROC, glUniformMatrix4fv)              \
  X(PFNGLUNIFORM3FVPROC, glUniform3fv) X(PFNGLUNIFORM2FPROC, glUniform2f)                                            \
  X(PFNGLGENVERTEXARRAYSPROC, glGenVertexArrays) X(PFNGLBINDVERTEXARRAYPROC, glBindVertexArray)                      \
  X(PFNGLGENBUFFERSPROC, glGenBuffers) X(PFNGLBINDBUFFERPROC, glBindBuffer) X(PFNGLBUFFERDATAPROC, glBufferData)     \
  X(PFNGLVERTEXATTRIBPOINTERPROC, glVertexAttribPointer)                                                             \
  X(PFNGLENABLEVERTEXATTRIBARRAYPROC, glEnableVertexAttribArray) X(PFNGLUNIFORM1FPROC, glUniform1f)                  \
  X(PFNGLUNIFORM1IPROC, glUniform1i) X(PFNGLUNIFORM4FVPROC, glUniform4fv) X(PFNGLUNIFORM2FVPROC, glUniform2fv)         X(PFNGLDELETEBUFFERSPROC, glDeleteBuffers) X(PFNGLDELETEVERTEXARRAYSPROC, glDeleteVertexArrays)                      X(PFNGLGETVERTEXATTRIBIVPROC, glGetVertexAttribiv) X(PFNGLDELETEFRAMEBUFFERSPROC, glDeleteFramebuffers) X(PFNGLDELETERENDERBUFFERSPROC, glDeleteRenderbuffers)   X(PFNGLFENCESYNCPROC, glFenceSync) X(PFNGLCLIENTWAITSYNCPROC, glClientWaitSync) X(PFNGLDELETESYNCPROC, glDeleteSync)    X(PFNGLMAPBUFFERRANGEPROC, glMapBufferRange) X(PFNGLUNMAPBUFFERPROC, glUnmapBuffer)

#define X(type, name) extern ORE_API type name;
ORE_GL_FUNCS(X)
#undef X

extern PFNGLTEXIMAGE3DPROC gl_tex_image_3d; // glTexImage3D (SDL_opengl.h already declares that name as a GL 1.2 function)
extern ORE_API PFNGLACTIVETEXTUREPROC gl_active_texture;
bool gl_load(); // after the context is current

// Off-screen colour + depth target the worker draws into and reads back.
struct Target { GLuint fbo, tex, depth; };
Target target_create(int w, int h);
