#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <math.h>

#include "defines.h"
#include "types.h"

#include "cmds.h"

#include "3d.h"
#include "brush.h"
#include "clip.h"
#include "display.h"
#include "edbrush.h"
#include "edvert.h"
#include "error.h"
#include "geom.h"
#include "keyhit.h"
#include "memory.h"
#include "message.h"
#include "mouse.h"
#include "quest.h"
#include "undo.h"


static int SubtractBrushes(brush_t *b1, brush_t *b2)
/* 
   Returns:  0 = succesful
	    -1 = Brushes do not intersect
	    -2 = Error Subtracting
*/
{
	int             i,j,k;
	brush_my_t B;
	brush_my_t B1;
	brush_my_t B2;
	entity_t *EntityRef;
	brush_t *b;
   int axis;
	
	if (b1==b2) return -1;
	
	EntityRef = b1->EntityRef;        
	
	/* The brush we are going to be subtracting from */
	B1.numfaces = b1->num_planes;
	B1.faces = (face_my_t *)Q_malloc(sizeof(face_my_t) * (B1.numfaces));
	if (B1.faces==NULL) return -2;
	
	/* The brush that will represent the intersection of the 2 originals */
   /* Why intersect? The brush we're subtracting with */
	B2.numfaces = b2->num_planes;
	B2.faces = (face_my_t *)Q_malloc(sizeof(face_my_t) * (B2.numfaces));
	if (B2.faces==NULL) return -2;
	
	for (i=0;i<b1->num_planes;i++)
	{
		B1.faces[i].numpts = b1->plane[i].num_verts;
		for (j=0;j<b1->plane[i].num_verts;j++)
		{
			B1.faces[i].pts[j] = b1->verts[b1->plane[i].verts[j]];
		}
      B1.faces[i].tex  = b1->plane[0].tex;

		B1.faces[i].misc = 0;
		B1.faces[i].normal = b1->plane[i].normal;
		B1.faces[i].dist = DotProd(B1.faces[i].normal,b1->verts[b1->plane[i].verts[0]]);
	}
	
	for (i=0;i<b2->num_planes;i++)
	{
      B2.faces[i].tex     = b1->plane[0].tex;
		
		B2.faces[i].misc = 0;
		B2.faces[i].normal = b2->plane[i].normal;
		B2.faces[i].dist = DotProd(B2.faces[i].normal,b2->verts[b2->plane[i].verts[0]]);
	}

	if (!CreateBrushFaces(&B2))
	{
		Q_free(B1.faces);
		return -2;
	}
	if (!BrushesIntersect(&B1,&B2))
	{
		Q_free(B1.faces);
		Q_free(B2.faces);
      NewMessage("Brushes don't intersect!");
		return -1;
	}

	/* get rid of the brush thats about to be split because we are
	   just going to re-add it in piece by piece */
	
	/* At this point, we have added the brushes, we have their intersecting        
	   region defined in B2 */
	/* When splitting with the planes from B2, B1 will contain 1 half,
	   and B the other. B1 will be the front half and B the back. Note
	   that in subtraction, there will never be just a front half. */
   for (axis=0;axis<2;axis++)
   {
   	for (i=0;i<B2.numfaces;i++)
   	{
         if ((fabs(B2.faces[i].normal.x)==1) ||
             (fabs(B2.faces[i].normal.y)==1) ||
             (fabs(B2.faces[i].normal.z)==1))
         {
            if (axis)
               continue;
         }
         else
         {
            if (!axis)
               continue;
         }
   
   		k = SplitBrushWithPlane(&B1,B2.faces[i],&B);
   		if (k==-2) return -2; /*should never happen*/
   		if (k==-1)
   		{
   		}/* Dont need to do anything, there is no split*/
   		if (k==0)
   		{
   			/* Create a new brush and continue working splitting B1 */
   			b=MyBrushIntoMap(&B1,EntityRef,b1->Group);
   			B1=B;
   		}
   	}
   }
	if (B1.faces!=NULL) Q_free(B1.faces);                      
	if (B2.faces!=NULL) Q_free(B2.faces);
	return 0;
}


static void C_csg_subtract(void)
{
	int numsubtracts=0;
	int k,newnum,newnum2;
	brushref_t *Smashlist;
	brushref_t *Hammerlist;
	brushref_t *b1;
	brushref_t *b2;
	brush_t *b3;
	brush_t *b4;
	brush_t *NewBrushList;
	brush_t *StopBrush=NULL;
   int deleted;

	if (M.display.num_bselected==0)
	{
		HandleError("csg_subtract","No brushes selected");
		return;
	}

	ClearSelVerts();
	Smashlist = M.display.bsel;
	newnum2 = M.display.num_bselected;
	for (b1=M.display.bsel;b1;b1=b1->Next)
	{
/*	TODO	if (!CheckBrush(b1->Brush,FALSE))
		{
			HandleError("csg_subtract","Brushes have errors. Cannot subtract");
			NewMessage("%d subtraction(s) performed.",numsubtracts);
			return;
		}*/
      if (!(b1->Brush->bt->flags&BR_F_CSG))
      {
         HandleError("csg_subtract","Can only use normal brushes when subtracting");
         return;
      }
	}

   SUndo(UNDO_NONE,UNDO_DELETE);

	M.display.bsel=NULL;
	M.display.num_bselected=0;
	UpdateAllViewports();
	NewMessage("Select the subtractor(s). Right click when finished.");
   do
   {
      CheckMoveKeys();
      UpdateMap();
		UpdateMouse();
	} while (mouse.button!=2);

   while (mouse.button==2) UpdateMouse();
	
	if (M.display.num_bselected==0)
	{
		NewMessage("csg_subtract: No subtractor. Aborted");
		M.display.bsel = Smashlist;
		M.display.num_bselected = newnum2;
		ClearSelBrushes();
		return;
	}
	for (b1=M.display.bsel;b1;b1=b1->Next)
	{
/*	CHECK	if (!CheckBrush(b1->Brush,FALSE))
		{
			HandleError("csg_subtract","Brushes have errors. Cannot subtract");
			NewMessage("%d subtraction(s) performed.",numsubtracts);
			return;
		}*/
      
      if (!(b1->Brush->bt->flags&BR_F_CSG))
      {
         HandleError("csg_subtract","Can only use normal brushes when subtracting");
         return;
      }
      
		for (b2=Smashlist;b2;b2=b2->Next)
		{
			if (b2->Brush==b1->Brush)
			{
				HandleError("csg_subtract","Cannot have the same brush in 'from' and 'with' lists");
				NewMessage("%d subtraction(s) performed.",numsubtracts);
				return;
			}
		}
	}
	Hammerlist = M.display.bsel;
	newnum = M.display.num_bselected;

   M.display.bsel=Smashlist;
	M.display.num_bselected=newnum2;

	M.display.bsel=NULL;
	M.display.num_bselected=0;

	NewBrushList=NULL;
	for (b1=Smashlist; b1; b1=b1->Next)
	{
      deleted=0;
		for (b2=Hammerlist;b2;b2=b2->Next)
		{
			if (NewBrushList!=NULL)
			{
				for (b3=NewBrushList; b3; b3=b4)
				{
					k = SubtractBrushes(b3,b2->Brush);
					if (k==-2)
					{
						HandleError("csg_subtract","Error subtracting");
						NewMessage("%d subtraction(s) performed.",numsubtracts);
						ClearSelBrushes();
						M.display.bsel=Hammerlist;
						ClearSelBrushes();
						M.display.bsel=Smashlist;
						ClearSelBrushes();
						return;
					}                  
					if (b3==StopBrush)
					{
						b4=NULL;
						StopBrush=M.BrushHead;
					}
					else
					{
					   b4=b3->Last;
               }
					if (k==0)
					{
						numsubtracts++;
						if (NewBrushList==b3) NewBrushList=b3->Last;
						DeleteABrush(b3);
					}
				}
			}
			else
			{
				if (b1->Brush==M.BrushHead)
				   NewBrushList=M.BrushHead->Next;
				else
				   NewBrushList=M.BrushHead;
				k = SubtractBrushes(b1->Brush,b2->Brush);
				if (k==-2)
				{
					HandleError("csg_subtract","Error subtracting");
					NewMessage("%d subtraction(s) performed.",numsubtracts);
					ClearSelBrushes();
					M.display.bsel=Hammerlist;
					ClearSelBrushes();
					M.display.bsel=Smashlist;
					ClearSelBrushes();
					return;
				}
				if (k==0)
				{
					numsubtracts++;
					DeleteABrush(b1->Brush);
               deleted=1;
					NewBrushList=NewBrushList->Last;
					StopBrush=M.BrushHead;
				}
				else
				{
				   NewBrushList=NULL;
            }
			}
		}

      for (b3=NewBrushList;b3;b3=b4)
      {
		   if (b3==StopBrush)
		   {
			   b4=NULL;
		   }
		   else
		   {
		      b4=b3->Last;
         }
         AddDBrush(b3);
      }

      if (!deleted)
         AddDBrush(b1->Brush);
		NewBrushList=NULL;
	}

	/* clear out old lists*/
	M.display.bsel=Smashlist;
	ClearSelBrushes();
	M.display.bsel=Hammerlist;
	M.display.num_bselected=newnum;
	NewMessage("%d subtraction(s) performed.",numsubtracts);

   Cmd_SetRedraw(2);
}


static cmd_reg_t csg_sub_cmds[]={
{"csg_subtract",C_csg_subtract,"CSG subtract."},
};

static void RegCmds(void) __attribute__ ((constructor));
static void RegCmds(void)
{
   Cmd_Register(csg_sub_cmds,sizeof(csg_sub_cmds));
}

