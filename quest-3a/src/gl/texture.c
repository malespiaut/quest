#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <math.h>

#include <GL/gl.h>
#include <GL/glu.h>

#include "defines.h"
#include "types.h"

#include "s_texture.h"
#include "gl_texture.h"

#include "memory.h"
#include "s_error.h"


static gl_texture_t **tex;
static int num_tex;


static unsigned char palette[768];


gl_texture_t *S_GL_LoadTexture(const char *name)
{
   int l,h,m;
   int i;

   if (!num_tex) return NULL;

   for (l=0,h=num_tex-1;l<h;)
   {
      m=(l+h)/2;
      if (!(i=stricmp(name,tex[m]->tex.name)))
         return tex[m];

      if (i<0) h=m-1; else l=m+1;
   }
   if (!stricmp(name,tex[l]->tex.name))
      return tex[l];
   return NULL;
}


static int InsertTexture(const char *name,gl_texture_t *t)
{
   int l,h,m;
   int i;

   gl_texture_t **tt;

   if (num_tex)
   {
      for (l=0,h=num_tex-1;l<h;)
      {
         m=(l+h)/2;
         if (!(i=stricmp(name,tex[m]->tex.name)))
            return 0;

         if (i<0) h=m-1; else l=m+1;
      }
      i=stricmp(name,tex[l]->tex.name);
      if (!i) return 0;
      if (i>0) l++;
   }
   else
      l=0;

   tt=Q_realloc(tex,sizeof(gl_texture_t *)*(num_tex+1));
   if (!tt) return 0;
   tex=tt;

   for (h=num_tex;h>l;h--)
      tex[h]=tex[h-1];
   tex[h]=t;
   num_tex++;

   return 1;
}


texture_t *S_T_Load(const char *name)
{
   gl_texture_t *t;

   t=S_GL_LoadTexture(name);
   if (t)
      return &t->tex;
   else
      return NULL;
}


void S_T_Init(int cache)
{
   S_T_Clear();
   memset(palette,0,sizeof(palette));
}

void S_T_Clear(void)
{
   int i;
   for (i=0;i<num_tex;i++)
   {
      glDeleteTextures(1,&(tex[i]->num));
      Q_free(tex[i]);
   }
   Q_free(tex);
   num_tex=0;
}

void S_GL_Texture_Done(void)
{
   S_T_Clear();
}


void S_T_SetPalette(unsigned char *pal)
{
   memcpy(palette,pal,sizeof(palette));

#if 1
/* Some simple gamma adjustments */
   { /* TODO */
      float f;
      int i;

      for (i=0;i<768;i++)
      {
         f=pow(palette[i]/255.0,0.85)*255.0;
         if (f<0) f=0;
         if (f>255) f=255;
         palette[i]=f;
      }
   }
#endif
}

/* If pal is NULL, use default palette. g is private data for the game. */
int S_T_AddTexture8(const char *name,int width,int height,unsigned char *data,unsigned char *ppal,void *g)
{
   unsigned char *pal;
   unsigned char *buf;
   int i;
   unsigned char *c,*d;

   if (ppal)
      pal=ppal;
   else
      pal=palette;

   buf=Q_malloc(3*width*height);
   if (!buf)
      return 0;

   for (i=width*height,c=data,d=buf;i;i--)
   {
      *d++=pal[*c *3+0];
      *d++=pal[*c *3+1];
      *d++=pal[*c *3+2];
      c++;
   }

   i=S_T_AddTexture24(name,width,height,buf,g);
   Q_free(buf);
   return i;
}

int S_T_AddTexture24(const char *name,int width,int height,unsigned char *data,void *g)
{
   gl_texture_t *t;

#ifndef NOT_ALPHA
   return 1;
#endif

   if (S_GL_LoadTexture(name))
      return 0;

   t=Q_malloc(sizeof(gl_texture_t));
   if (!t)
      return 0;
   memset(t,0,sizeof(gl_texture_t));
   strcpy(t->tex.name,name);
   t->tex.width=width;
   t->tex.height=height;
   t->tex.g=g;

   glGenTextures(1,&t->num);

   glBindTexture(GL_TEXTURE_2D,t->num);
   printf("."); fflush(stdout);
//   gluBuild2DMipmaps(GL_TEXTURE_2D,3,width,height,GL_RGB,GL_UNSIGNED_BYTE,data);
   glTexImage2D(GL_TEXTURE_2D,0,3,width,height,0,GL_RGB,GL_UNSIGNED_BYTE,data);
   printf(":"); fflush(stdout);
      
   glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);
   glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);
/*   glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR_MIPMAP_LINEAR);
   glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);*/

   glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_REPEAT);
   glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_REPEAT);
      
   glBindTexture(GL_TEXTURE_2D,0);

   return InsertTexture(name,t);
}

