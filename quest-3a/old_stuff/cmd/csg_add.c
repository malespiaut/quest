#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>

#include "defines.h"
#include "types.h"

#include "cmds.h"

#include "brush.h"
#include "clip.h"
#include "edbrush.h"
#include "edvert.h"
#include "error.h"
#include "geom.h"
#include "memory.h"
#include "quest.h"
#include "undo.h"


static void AddBrushes(brush_t *b1, brush_t *b2)
{
	int             i,j;
	brush_my_t A;
	brush_my_t B;
	brush_my_t C;
	brush_t *b;
	entity_t *EntityRef;

   if (!(b1->bt->flags&b2->bt->flags&BR_F_CSG))
   {
      HandleError("Brush Intersection","Can only use normal brushes for CSG operations!");
      return;
   }

	EntityRef = b1->EntityRef;

	ClearSelVerts();

	A.numfaces = b1->num_planes;
	A.faces = (face_my_t *)Q_malloc(sizeof(face_my_t) * (A.numfaces));
	
	B.numfaces = b2->num_planes;
	B.faces = (face_my_t *)Q_malloc(sizeof(face_my_t) * (B.numfaces));
	
	C.numfaces = b1->num_planes + b2->num_planes;
	C.faces = (face_my_t *)Q_malloc(sizeof(face_my_t) * (C.numfaces));

   if (!A.faces || !B.faces || !C.faces)
   {
      Q_free(A.faces);
      Q_free(B.faces);
      Q_free(C.faces);
      HandleError("Brush Intersection","Out of memory!");
      return;
   }
	
	for (i=0;i<b1->num_planes;i++)
	{
		A.faces[i].numpts = b1->plane[i].num_verts;
		for (j=0;j<b1->plane[i].num_verts;j++)
		{
			A.faces[i].pts[j] = b1->verts[b1->plane[i].verts[j]];
		}
		
      A.faces[i].tex  = b1->plane[i].tex;
		
		A.faces[i].misc = 0;
		A.faces[i].normal = b1->plane[i].normal;
		A.faces[i].dist = DotProd(A.faces[i].normal,b1->verts[b1->plane[i].verts[0]]);
	
      C.faces[i].tex  = b1->plane[i].tex;
		
		C.faces[i].misc = 0;
		C.faces[i].normal = b1->plane[i].normal;
		C.faces[i].dist = DotProd(C.faces[i].normal,b1->verts[b1->plane[i].verts[0]]);
	}
	
	for (i=0;i<b2->num_planes;i++)
	{
		B.faces[i].numpts = b2->plane[i].num_verts;
		for (j=0;j<b2->plane[i].num_verts;j++)
		{
			B.faces[i].pts[j] = b2->verts[b2->plane[i].verts[j]];
		}
		
      B.faces[i].tex  = b2->plane[i].tex;
		
		B.faces[i].misc = 0;
		B.faces[i].normal = b2->plane[i].normal;
		B.faces[i].dist = DotProd(B.faces[i].normal,b2->verts[b2->plane[i].verts[0]]);
		
      C.faces[i+b1->num_planes].tex  = b2->plane[i].tex;
		
		C.faces[i+b1->num_planes].misc = 0;
		C.faces[i+b1->num_planes].normal = b2->plane[i].normal;
		C.faces[i+b1->num_planes].dist = DotProd(C.faces[i+b1->num_planes].normal,b2->verts[b2->plane[i].verts[0]]);
	}
	
	if (!BrushesIntersect(&A,&B))
	{
		Q_free(A.faces);
		Q_free(B.faces);
		Q_free(C.faces);
		HandleError("Brush Intersection","Brushes do not intersect!");
		return;
	}
	
	Q_free(A.faces);
	Q_free(B.faces);
	
	if (!CreateBrushFaces(&C))
	{
      HandleError("Brush Intersection","Can't create new brush!");
		return;
	}

   ClearSelBrushes();

	b=MyBrushIntoMap(&C,EntityRef,b1->Group);
   if (b)
   {
      SUndo(UNDO_NONE,UNDO_NONE);
      AddDBrush(b);

      AddSelBrush(b,0);
   }
}


static void C_csg_intersect(void)
{
   if (M.display.num_bselected!=2)
   {
  	   HandleError("csg_intersect","Must have exactly 2 brushes selected!");
      return;
   }

   AddBrushes(M.display.bsel->Brush,M.display.bsel->Next->Brush);

   Cmd_SetRedraw(2);
}

static const char[]=
"This does a CSG intersection of two selected brushes (which must
intersect), i.e. it creates a new brush that covers the space where
the two brushes intersect.
";


static cmd_reg_t csg_add_cmds[]={
{"csg_intersect",C_csg_intersect,"Intersect two selected brushes."},
};

static void RegCmds(void) __attribute__ ((constructor));
static void RegCmds(void)
{
   Cmd_Register(csg_add_cmds,sizeof(csg_add_cmds));
}

