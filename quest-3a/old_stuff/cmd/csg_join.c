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


/*
----------------------------------------------
 This function takes two brushes and attempts to create a single
 convex brush that is the union of the two.
----------------------------------------------
 originally by Gyro Gearloose
*/

static void C_csg_join(void)
{
	int     i,j,k,l;
	brush_my_t A;
	brush_my_t B;
	brush_my_t C;
	entity_t *EntityRef;
	face_my_t Face1,Face2;
	int totalback;
   brush_t *b;

   brush_t *b1,*b2;


   if (M.display.num_bselected!=2)
   {
      HandleError("csg_join","Must have exactly 2 brushes selected!");
      return;
   }

   b1=M.display.bsel->Brush;
   b2=M.display.bsel->Next->Brush;

   if (!(b1->bt->flags&b2->bt->flags&BR_F_CSG))
   {
      HandleError("csg_join","Can only join normal brushes");
      return;
   }

	EntityRef = b1->EntityRef;

	ClearSelVerts();

	A.numfaces = b1->num_planes;
	A.faces = (face_my_t *)Q_malloc(sizeof(face_my_t) * (A.numfaces));
	
	B.numfaces = b2->num_planes;
	B.faces = (face_my_t *)Q_malloc(sizeof(face_my_t) * (B.numfaces));

	C.numfaces = 0;
	C.faces = NULL;

	for (i=0;i<b1->num_planes;i++)
	{
		A.faces[i].numpts = b1->plane[i].num_verts;
		for (j=0;j<b1->plane[i].num_verts;j++)
		{
			A.faces[i].pts[j] = b1->verts[b1->plane[i].verts[j]];
		}
      A.faces[i].tex=b1->plane[i].tex;
		A.faces[i].misc = 0;
		A.faces[i].normal = b1->plane[i].normal;
		A.faces[i].dist = DotProd(A.faces[i].normal,b1->verts[b1->plane[i].verts[0]]);
	}
	for (i=0;i<b2->num_planes;i++)
	{
		B.faces[i].numpts = b2->plane[i].num_verts;
		for (j=0;j<b2->plane[i].num_verts;j++)
		{
			B.faces[i].pts[j] = b2->verts[b2->plane[i].verts[j]];
		}
      B.faces[i].tex=b2->plane[i].tex;
		B.faces[i].misc = 0;
		B.faces[i].normal = b2->plane[i].normal;
		B.faces[i].dist = DotProd(B.faces[i].normal,b2->verts[b2->plane[i].verts[0]]);
	}

	// For each face of b1 and b2, we must ask whether or not to make it
	// a face of C.  One way that might work could be to treat each face
	// of a brush as a plane and attempt to split the faces of the other
	// brush with it.  Only if all the other faces are coplanar or entirely
	// behind the plane should we add it to C.  Coplanars of one should be
	// kept, and coplanars of the other should be tossed.

	for (i=0; i<A.numfaces; i++)
	{
		totalback = 0;
		for (j=0; j<B.numfaces; j++)
		{
			k = DivideFaceByPlane(B.faces[j],A.faces[i],&Face1,&Face2,FALSE);
			// Count face if it's coplanar or behind this plane of b1
			if ((k!=-1) && (k!=-4))
            break;
		}
		if (j == B.numfaces)
		{
			// Add this plane of A to C
			l = C.numfaces;
			C.numfaces++;
			C.faces = (face_my_t *)Q_realloc(C.faces, sizeof(face_my_t) * C.numfaces);

         C.faces[l].tex=b1->plane[i].tex;
			C.faces[l].misc = 0;
			C.faces[l].normal = b1->plane[i].normal;
			C.faces[l].dist = DotProd(C.faces[l].normal,b1->verts[b1->plane[i].verts[0]]);
		}
	}
	
	for (i=0; i<B.numfaces; i++)
	{
		totalback = 0;
		for (j=0; j<A.numfaces; j++)
		{
			k = DivideFaceByPlane(A.faces[j],B.faces[i],&Face1,&Face2,FALSE);
			// Count face if it's coplanar or behind this plane of b2
			if ((k!=-1) && (k=-4))
            break;
		}
		if (j == A.numfaces)
		{
			// Add this plane of B to C
			l = C.numfaces;
			C.numfaces++;
			C.faces = (face_my_t *)Q_realloc(C.faces, sizeof(face_my_t) * C.numfaces);

         C.faces[l].tex=b2->plane[i].tex;
			C.faces[l].misc = 0;
			C.faces[l].normal = b2->plane[i].normal;
			C.faces[l].dist = DotProd(C.faces[l].normal,b2->verts[b2->plane[i].verts[0]]);
		}
	}

	if (!CreateBrushFaces(&C))
	{
      HandleError("csg_join","Unable to create new brush!");
		return;
	}

	ClearSelBrushes();
	b=MyBrushIntoMap(&C,EntityRef,b1->Group);

   SUndo(UNDO_NONE,UNDO_NONE);
   AddDBrush(b);

   AddSelBrush(b,0);
   
	Cmd_SetRedraw(2);
}

static cmd_reg_t csg_join_cmds[]={
{"csg_join",C_csg_join,"CSG join."},
};

static void RegCmds(void) __attribute__ ((constructor));
static void RegCmds(void)
{
   Cmd_Register(csg_join_cmds,sizeof(csg_join_cmds));
}

