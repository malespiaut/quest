#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <math.h>

#include "defines.h"
#include "types.h"

#include "trace.h"

#include "brush.h"
#include "clip.h"
#include "geom.h"
#include "quest.h"



void Trace(vec3_t org,vec3_t dir,scalar_t len,int flags,
   void (*func)(scalar_t dist,int type,void *v,int face))
{
   vec3_t s,e;
   vec3_t d;
   vec3_t a;

   brush_t *b;
   int i,j;

	entity_t *ent;

   scalar_t f,g,h;

   s=org;
   d=dir;

   e.x=s.x+d.x*len;
   e.y=s.y+d.y*len;
   e.z=s.z+d.z*len;

/* We trace from s to e, direction is d */

   if (flags&TRACE_FACE)
   {
      for (b=M.VBrushHead;b;b=b->VNext)
      {
/* TODO: handle curves */
         if (b->bt->type==BRUSH_NORMAL)
         {
            for (i=0;i<b->num_faces;i++)
            {
               f=DotProd(s,b->faces[i]->normal)-b->faces[i]->dist;
               g=DotProd(e,b->faces[i]->normal)-b->faces[i]->dist;
   
               if ((f<0 && g<0) || (f>0 && g>0))
                  continue;
   
               g=DotProd(d,b->faces[i]->normal);
               if (fabs(g)<0.0001)
                  continue;
   
               h=-f/g;
   
               a.x=s.x+d.x*h;
               a.y=s.y+d.y*h;
               a.z=s.z+d.z*h;
   
               /* now make sure a is actually in the face by checking it
                against the planes of the other faces in the brush */
               for (j=0;j<b->num_faces;j++)
               {
                  if (i==j)
                     continue;
   
                  f=DotProd(a,b->faces[j]->normal)-b->faces[j]->dist;
                  if (f>0) break;
               }
   
               if (j!=b->num_faces)
                  continue;
   
               func(h,TRACE_FACE,b,i);
            }
         }
      }
		for (ent=M.VEntityHead;ent;ent=ent->VNext)
		{
			plane_t p;
			vec3_t v1,v2;

			v1=s;
			v2=e;

			p.n.x=1;
			p.n.y=0;
			p.n.z=0;
			p.dist=ent->min.x;
			if (!ClipLine(&v1,&v2,&p)) continue;
			p.n.x=-1;
			p.dist=-ent->max.x;
			if (!ClipLine(&v1,&v2,&p)) continue;

			p.n.x=0;
			p.n.y=1;
			p.dist=ent->min.y;
			if (!ClipLine(&v1,&v2,&p)) continue;
			p.n.y=-1;
			p.dist=-ent->max.y;
			if (!ClipLine(&v1,&v2,&p)) continue;

			p.n.y=0;
			p.n.z=1;
			p.dist=ent->min.z;
			if (!ClipLine(&v1,&v2,&p)) continue;
			p.n.z=-1;
			p.dist=-ent->max.z;
			if (!ClipLine(&v1,&v2,&p)) continue;

			h=DotProd(ent->center,d)-DotProd(s,d);
			func(h,TRACE_ENTITY,ent,-1);
		}
   }
}

