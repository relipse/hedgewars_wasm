// Changed December 2026 for github.com/relipse/hedgewars_wasm.
// Included before every engine file: the calls that would wait or need a
// second thread go to port/web.c instead of SDL.
#pragma once
#define SDL_Delay web_Delay
#define SDL_CreateThread web_CreateThread
#define SDL_DetachThread web_DetachThread
#define SDL_CreateSemaphore web_CreateSemaphore
#define SDL_DestroySemaphore web_DestroySemaphore
#define SDL_SemWait web_SemWait
#define SDL_SemPost web_SemPost
// The mouse is the page's, which lends it to the game (WebMouse)
#define SDL_SetRelativeMouseMode web_SetRelativeMouseMode
#define SDL_ShowCursor web_ShowCursor
#define SDL_WarpMouseInWindow web_WarpMouseInWindow
// Old OpenGL calls, and those that must wait for them: see gl1.c
#define glDrawArrays k_DrawArrays
#define glBindTexture k_BindTexture
#define glEnable k_Enable
#define glDisable k_Disable
#define glEnableClientState k_EnableClientState
#define glDisableClientState k_DisableClientState
#define glVertexPointer k_VertexPointer
#define glTexCoordPointer k_TexCoordPointer
#define glColorPointer k_ColorPointer
#define glColor4ub k_Color4ub
#define glTexEnvi k_TexEnvi
#define glHint k_Hint
#define glLineWidth k_LineWidth
#define glBlendFunc k_BlendFunc
#define glColorMask k_ColorMask
#define glClear k_Clear
#define glViewport k_Viewport
#define glTexImage2D k_TexImage2D
#define glTexParameteri k_TexParameteri
#define glDeleteTextures k_DeleteTextures
#define glReadPixels k_ReadPixels
#define glMatrixMode k_MatrixMode
#define glLoadIdentity k_LoadIdentity
#define glPushMatrix k_PushMatrix
#define glPopMatrix k_PopMatrix
#define glTranslatef k_Translatef
#define glScalef k_Scalef
#define glRotatef k_Rotatef
#define glBindFramebufferEXT k_BindFramebuffer
#define glDeleteFramebuffersEXT glDeleteFramebuffers
#define glDeleteRenderbuffersEXT glDeleteRenderbuffers
#define glFramebufferTexture2DEXT glFramebufferTexture2D
#define glFramebufferRenderbufferEXT glFramebufferRenderbuffer
#define glRenderbufferStorageEXT glRenderbufferStorage
#define glBindRenderbufferEXT glBindRenderbuffer
#define glGenRenderbuffersEXT glGenRenderbuffers
#define glGenFramebuffersEXT glGenFramebuffers
#define SDL_GL_SwapWindow web_Swap
#ifndef GL1_NAMES
#define GL1_NAMES
#include <GLES3/gl3.h>
#define GL_FRAMEBUFFER_EXT GL_FRAMEBUFFER
#define GL_RENDERBUFFER_EXT GL_RENDERBUFFER
#define GL_DEPTH_ATTACHMENT_EXT GL_DEPTH_ATTACHMENT
#define GL_COLOR_ATTACHMENT0_EXT GL_COLOR_ATTACHMENT0
#define GL_MODELVIEW 0x1700
#define GL_PROJECTION 0x1701
#define GL_PERSPECTIVE_CORRECTION_HINT 0x0C50
#define GL_VERTEX_ARRAY 0x8074
#define GL_COLOR_ARRAY 0x8076
#define GL_TEXTURE_COORD_ARRAY 0x8078
#define GL_TEXTURE_ENV 0x2300
#define GL_TEXTURE_ENV_MODE 0x2200
#define GL_ADD 0x0104
#define GL_MODULATE 0x2100
void k_EnableClientState(GLenum), k_DisableClientState(GLenum), k_MatrixMode(GLenum), k_LoadIdentity(void), k_PushMatrix(void), k_PopMatrix(void);
void k_VertexPointer(GLint, GLenum, GLsizei, const void *), k_TexCoordPointer(GLint, GLenum, GLsizei, const void *), k_ColorPointer(GLint, GLenum, GLsizei, const void *);
void k_Color4ub(GLubyte, GLubyte, GLubyte, GLubyte), k_TexEnvi(GLenum, GLenum, GLint);
void k_Translatef(GLfloat, GLfloat, GLfloat), k_Scalef(GLfloat, GLfloat, GLfloat), k_Rotatef(GLfloat, GLfloat, GLfloat, GLfloat), k_BindFramebuffer(GLenum, GLuint);
#endif
