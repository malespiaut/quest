#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <math.h>

#include "defines.h"
#include "types.h"

#include "edprim.h"

#include "brush.h"
#include "camera.h"
#include "map.h"
#include "memory.h"
#include "group.h"
#include "quest.h"
#include "s_error.h"
#include "s_texture.h"
#include "texdef.h"


#define GR ((sqrt(5) + 1) / 2)
#define GA (3 * PI / 10)
#define GR_2 (GR / 2)


/*
Used below to add edges using tables.
*/
#define ADDEDGES(num) \
   edge_t *e; \
   int *j; \
   for (i=num,e=b->edges,j=edges;i;i--,e++) \
   { \
      e->startvertex=*j++; \
      e->endvertex=*j++; \
   }


static brush_t *AllocBrush(int nverts,int nedges,int nfaces)
{
   brush_t *b;

	b = B_New(BRUSH_NORMAL);
	if (!b)
	{
		S_Error("Add Brush","Out of memory!");
		return NULL;
	}

	b->num_verts = nverts;
	b->num_edges = nedges;
	b->num_faces = nfaces;

	b->verts  = (vec3_t *)Q_malloc(sizeof(vec3_t) * b->num_verts);
	if (!b->verts)
	{
		S_Error("Add Brush","Out of memory!");
		return NULL;
	}

	b->edges = (edge_t *)Q_malloc(sizeof(edge_t) * b->num_edges);
	if (!b->edges)
	{
		S_Error("Add Brush","Out of memory!");
		return NULL;
	}

	b->faces = (face_t *)Q_malloc(sizeof(face_t) * b->num_faces);
	if (!b->faces)
	{
		S_Error("Add Brush","Out of memory!");
		return NULL;
	}
   memset(b->faces,0,sizeof(face_t)*b->num_faces);

   return b;
}


static brush_t *AddBrush_Cube(int x,int y,int z,int xsize,int ysize,int zsize)
{
	brush_t *b;
   face_t *f;
	int nsides, i;

	nsides = 4;

   b=AllocBrush(8,12,6);
   if (!b) return NULL;

   x=SnapPointToGrid(x);
   y=SnapPointToGrid(y);
   z=SnapPointToGrid(z);

	for (i=0; i<b->num_faces; i++)
	{
		b->faces[i].verts = (int *)Q_malloc(sizeof(int) * nsides);
		b->faces[i].num_verts = nsides;
		if (!b->faces[i].verts)
		{
			S_Error("Add Brush", "Out of memory!");
			return NULL;
		}
	}

   xsize/=2;
   ysize/=2;
   zsize/=2;

	b->verts[0].x = x - xsize;
	b->verts[0].y = y - ysize;
	b->verts[0].z = z + zsize;
	b->verts[1].x = x - xsize;
	b->verts[1].y = y + ysize;
	b->verts[1].z = z + zsize;
	b->verts[2].x = x + xsize;
	b->verts[2].y = y + ysize;
	b->verts[2].z = z + zsize;
	b->verts[3].x = x + xsize;
	b->verts[3].y = y - ysize;
	b->verts[3].z = z + zsize;
	b->verts[4].x = x - xsize;
	b->verts[4].y = y - ysize;
	b->verts[4].z = z - zsize;
	b->verts[5].x = x - xsize;
	b->verts[5].y = y + ysize;
	b->verts[5].z = z - zsize;
	b->verts[6].x = x + xsize;
	b->verts[6].y = y + ysize;
	b->verts[6].z = z - zsize;
	b->verts[7].x = x + xsize;
	b->verts[7].y = y - ysize;
	b->verts[7].z = z - zsize;


   {
static int edges[12*2]=
{0,1, 1,2, 2,3, 3,0, 4,5, 5,6, 6,7, 7,4, 0,4, 1,5, 2,6, 3,7};
      ADDEDGES(12)
   }

#define Cplane(a, i, j, k, l) \
	{ \
		f->verts[0] = i; \
		f->verts[1] = j; \
      f->verts[2] = k; \
      f->verts[3] = l; \
      f++; \
	}
   f=b->faces;
   Cplane(0, 0,1,2,3);
   Cplane(1, 4,0,3,7);
   Cplane(2, 7,3,2,6);
   Cplane(3, 6,2,1,5);
   Cplane(4, 1,0,4,5);
   Cplane(5, 4,7,6,5);


   for (i=0; i<b->num_faces; i++)
   {
		if (!InitFace(&b->faces[i]))
         return NULL;
   }

	b->Entity = M.WorldSpawn;
	b->Group = FindVisGroup(M.WorldGroup);

   B_Link(b);

	return b;
}


brush_t *AddBrush(int type,int x,int y,int z,float info1,float info2,float info3,float info4)
{
   texture_t *tex;

	switch (type)
	{
		case PRIM_TEXRECT:
			/* Make sure there is a texture to use, first */
			tex = S_T_Load(texturename);
			if (tex)
			{
				info1 = tex->width;
				info2 = tex->width;
				info3 = tex->height;
			}
			else
			{
				info1=info2=info3=64;
			}
      case PRIM_CUBE:
			return AddBrush_Cube(x,y,z,info1,info2,info3);
	}
	S_Error("Add Brush","Unknown brush type %i!",type);
	return NULL;
}

