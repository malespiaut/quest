#ifndef GTK__GL__G_3D_ALL_H
#define GTK__GL__G_3D_ALL_H


#include "../../gl/gl_rend.h"

typedef struct
{
   gl_viewport_t v;

   int num;
   
   struct _GtkWindow *win;
   struct _GtkGLArea *gla;
} g_viewport_t;


extern g_viewport_t *S_cur_gvport;
extern gl_viewport_t *S_GL_vport;

#endif

