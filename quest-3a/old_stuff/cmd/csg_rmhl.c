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
#include "memory.h"
#include "newgroup.h"
#include "quest.h"
#include "status.h"
#include "undo.h"


static void CSG_MakeHollow(brush_t *b)
{
   plane_t *p;
   int i,j;
   brush_t *temp;
   brush_my_t t;

   for (i=0;i<b->num_planes;i++)
   {
      t.numfaces=b->num_planes+1;
      t.faces=Q_malloc(sizeof(face_my_t)*t.numfaces);
      if (!t.faces)
      {
         HandleError("CSG_MakeHollow","Out of memory!");
         return;
      }
      for (j=0;j<b->num_planes;j++)
      {
         t.faces[j].misc=0;
         t.faces[j].numpts=0;
         t.faces[j].normal=b->plane[j].normal;
         t.faces[j].dist  =b->plane[j].dist;
         t.faces[j].tex   =b->plane[j].tex;
      }
      p=&b->plane[i];

// new plane
      t.faces[j].misc=0;
      t.faces[j].numpts=0;

      t.faces[j].normal.x=-p->normal.x;
      t.faces[j].normal.y=-p->normal.y;
      t.faces[j].normal.z=-p->normal.z;
      t.faces[j].dist    =-p->dist+status.snap_size;
      t.faces[j].tex=p->tex;

      temp=B_New(BR_NORMAL);
      if (!temp)
      {
         Q_free(t.faces);
         HandleError("CSG_MakeHollow","Out of memory!");
         return;
      }
      if (!BuildBrush(&t,temp))
      {
         HandleError("CSG_MakeHollow","Error building brush!");
         return;
      }
      
      AddDBrush(temp);

      temp->EntityRef=M.WorldSpawn;
      temp->Group=FindVisGroup(M.WorldGroup);
      B_Link(temp);
   }
}

static void C_csg_hollow(void)
{
   brushref_t *b;

   if (!M.display.num_bselected)
   {
      HandleError("csg_hollow","No brushes selected!");
      return;
   }
   ClearSelVerts();

   SUndo(UNDO_NONE,UNDO_DELETE);

	for (b=M.display.bsel;b;b=b->Next)
	{
      if (!(b->Brush->bt->flags&BR_F_CSG))
      {
         HandleError("csg_hollow","Can only use normal brushes");
      }
      else
/*	TODO	if (!CheckBrush(b->Brush,FALSE))
		{
         HandleError("csg_hollow","Brushes have errors!");
      }
      else*/
      {
         CSG_MakeHollow(b->Brush);
         DeleteABrush(b->Brush);
      }
   }

   ClearSelBrushes();

   Cmd_SetRedraw(2);
}


static void CSG_MakeRoom(brush_t *b)
{
   plane_t *p;
   int i,j;
   brush_t *temp;
   brush_my_t t;

   for (i=0;i<b->num_planes;i++)
   {
      t.numfaces=b->num_planes*2;
      t.faces=Q_malloc(sizeof(face_my_t)*t.numfaces);
      if (!t.faces)
      {
         HandleError("CSG_MakeRoom","Out of memory!");
         return;
      }
      for (j=0;j<b->num_planes;j++)
      {
         t.faces[j].misc=0;
         t.faces[j].numpts=0;
         t.faces[j].normal=b->plane[j].normal;
         t.faces[j].dist  =b->plane[j].dist;
         t.faces[j].tex   =b->plane[j].tex;
      }
// add new planes
      for (;j<t.numfaces;j++)
      {
         p=&b->plane[j-b->num_planes];
   
         t.faces[j].misc=0;
         t.faces[j].numpts=0;

         t.faces[j].normal.x=p->normal.x;
         t.faces[j].normal.y=p->normal.y;
         t.faces[j].normal.z=p->normal.z;
         t.faces[j].dist    =p->dist-status.snap_size;
         if (j-b->num_planes==i)
         {
            t.faces[j].normal.x=-t.faces[j].normal.x;
            t.faces[j].normal.y=-t.faces[j].normal.y;
            t.faces[j].normal.z=-t.faces[j].normal.z;
            t.faces[j].dist    =-t.faces[j].dist;
         }
         t.faces[j].tex=p->tex;
      }

// create final brush
      temp=B_New(BR_NORMAL);
      if (!temp)
      {
         Q_free(t.faces);
         HandleError("CSG_MakeRoom","Out of memory!");
         return;
      }
      if (!BuildBrush(&t,temp))
      {
         HandleError("CSG_MakeRoom","Error building brush!");
         return;
      }

      AddDBrush(temp);
      temp->EntityRef=M.WorldSpawn;
      temp->Group=FindVisGroup(M.WorldGroup);
      B_Link(temp);
   }
}

static void C_csg_room(void)
{
   brushref_t *b;
   if (!M.display.num_bselected)
   {
      HandleError("csg_room","No brushes selected!");
      return;
   }
   ClearSelVerts();

   SUndo(UNDO_NONE,UNDO_DELETE);

	for (b=M.display.bsel;b;b=b->Next)
	{
      if (!(b->Brush->bt->flags&BR_F_CSG))
      {
         HandleError("csg_room","Can only use normal brushes");
      }
      else
/*	TODO	if (!CheckBrush(b->Brush,FALSE))
		{
			HandleError("csg_room","Brushes have errors!");
      }
      else*/
      {
         CSG_MakeRoom(b->Brush);
         DeleteABrush(b->Brush);
      }
   }

   ClearSelBrushes();

   Cmd_SetRedraw(2);
}


static cmd_reg_t csg_make_cmds[]={
{"csg_hollow",C_csg_hollow,"CSG make hollow."},
{"csg_room",C_csg_room,"CSG make room."},
};

static void RegCmds(void) __attribute__ ((constructor));
static void RegCmds(void)
{
   Cmd_Register(csg_make_cmds,sizeof(csg_make_cmds));
}

