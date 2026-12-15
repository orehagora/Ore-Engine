#include "gl.h"
#include "log.h"
#include <SDL3/SDL_video.h>

#define X(type, name) type name;
ORE_GL_FUNCS(X)
#undef X
PFNGLTEXIMAGE3DPROC gl_tex_image_3d;
PFNGLACTIVETEXTUREPROC gl_active_texture;

bool gl_load() {
  bool ok = (gl_tex_image_3d = (PFNGLTEXIMAGE3DPROC)SDL_GL_GetProcAddress("glTexImage3D")) != nullptr;
  ok &= (gl_active_texture = (PFNGLACTIVETEXTUREPROC)SDL_GL_GetProcAddress("glActiveTexture")) != nullptr;
#define X(type, name) ok &= (name = (type)SDL_GL_GetProcAddress(#name)) != nullptr;
  ORE_GL_FUNCS(X)
#undef X
  return ok;
}

Target target_create(int w, int h) {
  Target t;
  glGenTextures(1, &t.tex);
  glBindTexture(GL_TEXTURE_2D, t.tex);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
  glGenRenderbuffers(1, &t.depth);
  glBindRenderbuffer(GL_RENDERBUFFER, t.depth);
  glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, w, h);
  glGenFramebuffers(1, &t.fbo);
  glBindFramebuffer(GL_FRAMEBUFFER, t.fbo);
  glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, t.tex, 0);
  glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, t.depth);
  if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) log_line("framebuffer incomplete");
  return t;
}
