#ifndef GL__TEXTURE_H
#define GL__TEXTURE_H


typedef struct
{ /* TODO: how do we free tex.g? */
   texture_t tex;
   int num;
   
   int load;
   /*
     0=have name
     1=have size
     2=have data (i.e. everything)
   */
} gl_texture_t;

gl_texture_t *S_GL_LoadTexture(const char *name);

void S_GL_Texture_Done(void);

#endif

