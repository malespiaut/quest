#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>

#include "defines.h"
#include "types.h"

#include "texdef.h"

#include "brush.h"
#include "config.h"
#include "game.h"
#include "status.h"


int InitTexdef(texdef_t *t)
{
   strcpy(t->name,cv_texture_current->s);
   return G_Texdef_Init(t);
}


void InitTexAlign(brush_normal_align_t *t)
{
   t->rotate=cv_texture_align_rotate->f;
   t->shift.x=cv_texture_align_shiftx->f;
   t->shift.y=cv_texture_align_shifty->f;
   t->scale.x=cv_texture_align_scalex->f;
   t->scale.y=cv_texture_align_scaley->f;
}

int InitFace(face_t *f)
{
   InitTexAlign(&f->a);
   return InitTexdef(&f->tex);
}

