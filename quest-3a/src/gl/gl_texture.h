#ifndef GL__TEXTURE_H
#define GL__TEXTURE_H


typedef struct
{
   texture_t tex;
   int num;
   
   int load;
   /*
     0=have name
     1=have size
     2=have data (i.e. everything)
    -1=error
   */
} gl_texture_t;

gl_texture_t *S_GL_LoadTexture(const char *name);

void S_GL_Texture_Done(void);

void S_GL_GetTexs(gl_texture_t ***ptex,int *pnum_tex);
int S_GL_WantLoad(gl_texture_t *t,int level);

#endif

