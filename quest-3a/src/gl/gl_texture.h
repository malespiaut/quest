#ifndef GL__TEXTURE_H
#define GL__TEXTURE_H


typedef struct
{ /* TODO: how do we free tex.g? */
   texture_t tex;
   int num;
} gl_texture_t;

gl_texture_t *S_GL_LoadTexture(const char *name);

void S_GL_Texture_Done(void);

#endif

