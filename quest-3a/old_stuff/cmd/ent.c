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
#include "camera.h"
#include "display.h"
#include "edbrush.h"
#include "edent.h"
#include "edentity.h"
#include "edface.h"
#include "edvert.h"
#include "entclass.h"
#include "entity.h"
#include "error.h"
#include "keyhit.h"
#include "memory.h"
#include "message.h"
#include "mouse.h"
#include "popupwin.h"
#include "quest.h"
#include "qui.h"
#include "status.h"
#include "undo.h"


static void C_entity_create(void)
{
   char temp_str[256];
   int dx,dy,dz;

   EntityPicker(temp_str,CLASS_POINT);
   if (temp_str[0]!=0)
   {
      Move(M.display.active_vport, MOVE_FORWARD, &dx, &dy, &dz, 100);
	   dx += M.display.vport[M.display.active_vport].camera_pos.x;
   	dy += M.display.vport[M.display.active_vport].camera_pos.y;
	   dz += M.display.vport[M.display.active_vport].camera_pos.z;

      SUndo(UNDO_NONE,UNDO_NONE);
      AddEntity(temp_str, dx, dy, dz);

      status.edit_mode = ENTITY;
      ClearSelBrushes();
      ClearSelVerts();
      ClearSelEnts();
      ClearSelFaces();
      QUI_RedrawWindow(STATUS_WINDOW);
   }
   Cmd_SetRedraw(2);
}


static void C_entity_delete(void)
{
	entityref_t *e;

   if (!M.display.esel) return;

   SUndo(UNDO_DELETE,UNDO_CHANGE);
	for (e=M.display.esel; e; e=e->Next)
	{
      DeleteEntity(e->Entity);
	}
	ClearSelEnts();
   Cmd_SetRedraw(2);
}

static void C_entity_edit(void)
{
   entity_t **ents;
   int nents;
   entityref_t *e;

	if ((M.display.esel==NULL)) return;

   SUndo(UNDO_CHANGE,UNDO_NONE);

   nents=0;
   ents=NULL;
   for (e=M.display.esel;e;e=e->Next)
   {
      nents++;
      ents=Q_realloc(ents,sizeof(entity_t *)*nents);
      ents[nents-1]=e->Entity;
   }

   EditAnyEntity(nents,ents);

   Q_free(ents);
   Cmd_SetRedraw(2);
}


/* TODO: should these be here? should CopyEntity/PasteEntity be here?
same issues as brush clipboard stuff */
static void C_entity_copy(void)
{
   CopyEntity();
}

static void C_entity_paste(void)
{
   PasteEntity();
   Cmd_SetRedraw(2);
}


static void C_entity_rotate(void)
{
	int    *orig_ang;
	int     d_x;
	int     base_x;
	int     ang;
	int     i;
	char    tempstr[256];
	entityref_t *e;


	if ((M.display.num_eselected == 0)||(M.display.esel==0))
	{
		HandleError("entity_rotate", "No entities selected");
		return;
	}

   SUndo(UNDO_CHANGE,UNDO_NONE);

	NewMessage("Rotate entities.");
	NewMessage("Left-click to place, right-click to abort.");

	orig_ang = (int *)Q_malloc(sizeof(int) * M.display.num_eselected);

	for (e=M.display.esel,i=0; e && (i<M.display.num_eselected); e=e->Next,i++)
	{
      if (GetKeyValue(e->Entity,"angle"))
		   orig_ang[i] = atoi(GetKeyValue(e->Entity, "angle"));
      else
         orig_ang[i]=0;
	}

	d_x = 0;
	base_x = mouse.x;

	while (mouse.button==1) UpdateMouse();

	while ((mouse.button != 1) && (mouse.button != 2))
	{
		GetMousePos();
		if (mouse.moved) d_x += (mouse.prev_x - mouse.x) >> 1;

		SetMousePos(base_x, mouse.y);

		ang = floor((float)d_x / (float)status.angle_snap_size) * status.angle_snap_size;

		/* Update entity rotation amt */
		for (e=M.display.esel,i=0; e && (i<M.display.num_eselected); e=e->Next,i++)
		{
         sprintf(tempstr, "%d", orig_ang[i] + ang);
         SetKeyValue(e->Entity, "angle", tempstr);
		}

		UpdateAllViewports();
	}

	if (mouse.button == 2)
	{
		for (e=M.display.esel,i=0; e && (i<M.display.num_eselected); e=e->Next,i++)
		{
			sprintf(tempstr, "%d", orig_ang[i]);
			SetKeyValue(e->Entity, "angle", tempstr);
		}
	}

   while (mouse.button) UpdateMouse();

	Q_free(orig_ang);

	for (e=M.display.esel; e; e=e->Next)
	{
		while (atoi(GetKeyValue(e->Entity, "angle")) < 0)
		{
			sprintf(tempstr, "%d", atoi(GetKeyValue(e->Entity, "angle")) + 360);
			SetKeyValue(e->Entity, "angle", tempstr);
		}
		while (atoi(GetKeyValue(e->Entity, "angle")) >= 360)
		{
			sprintf(tempstr, "%d", atoi(GetKeyValue(e->Entity, "angle")) - 360);
			SetKeyValue(e->Entity, "angle", tempstr);
		}
	}

	Cmd_SetRedraw(2);
}


static void C_move_entity_left    (void) { MoveSelEnt(MOVE_LEFT    ,1); Cmd_SetRedraw(2); }
static void C_move_entity_right   (void) { MoveSelEnt(MOVE_RIGHT   ,1); Cmd_SetRedraw(2); }
static void C_move_entity_up      (void) { MoveSelEnt(MOVE_UP      ,1); Cmd_SetRedraw(2); }
static void C_move_entity_down    (void) { MoveSelEnt(MOVE_DOWN    ,1); Cmd_SetRedraw(2); }
static void C_move_entity_forward (void) { MoveSelEnt(MOVE_FORWARD ,1); Cmd_SetRedraw(2); }
static void C_move_entity_backward(void) { MoveSelEnt(MOVE_BACKWARD,1); Cmd_SetRedraw(2); }


static void C_model_create(void)
{
   char        classname[256];
   entity_t   *e;
	brushref_t *br;

	if (M.display.num_bselected == 0)
	{
		HandleError("model_create", "At least one brush must be selected.");
		return;
	}
   EntityPicker(classname,CLASS_MODEL);
   if (!classname[0]) return;

   e = (entity_t *)Q_malloc(sizeof(entity_t));
   if (!e)
   {
   	HandleError("model_create", "Unable to malloc() entity.");
   	return;
   }
   memset(e,0,sizeof(entity_t));
   InitEntity(e);

   if (M.EntityHead != NULL)
   	M.EntityHead->Last=e;
   e->Next = M.EntityHead;
   e->Last = NULL;
   M.EntityHead = e;
   M.num_entities++;

   SUndo(UNDO_NONE,UNDO_CHANGE);
   AddDEntity(e);
   
   SetKeyValue(e, "classname", classname);

   SetEntityDefaults(e);
   
   /* Assign the brushes to the entity */
   for (br=M.display.bsel; br; br=br->Next)
   {
   	br->Brush->EntityRef = M.EntityHead;
   }
   
   ClearSelBrushes();
   Cmd_SetRedraw(2);
}

static void C_model_add_brush(void)
{
	brushref_t  *b;
	entity_t    *e;

	if (!M.display.num_bselected)
	{
		HandleError("model_add_brush", "At least one brush must be selected.");
		return;
	}

   if (M.display.num_eselected!=1)
   {
		HandleError("model_add_brush", "Exactly one model specified.");
		return;
	}

   SUndo(UNDO_NONE,UNDO_CHANGE);

   e=M.display.esel->Entity;

	for (b=M.display.bsel;b;b=b->Next)
	{
		b->Brush->EntityRef = e;
	}

	ClearSelBrushes();

	Cmd_SetRedraw(2);
}


static void C_model_link(void)
{
	entityref_t *e;

	entityref_t *tlist_e;
	int          num_tlist_e;

	char         targetname[256];


	if (!M.display.num_eselected)
	{
      HandleError("model_link","No entities selected!");
		return;
	}

	/* Copy all selected to temp lists */
	tlist_e = M.display.esel;
	num_tlist_e = M.display.num_eselected;

	M.display.esel = NULL;
	M.display.num_eselected = 0;

	UpdateAllViewports();

	NewMessage("Select the targets. Right click when finished.");
	do
	{
		CheckMoveKeys();
		UpdateMap();
		UpdateMouse();
//		ClearKeys();
	} while (mouse.button != 2);

   while (mouse.button) UpdateMouse();

	if (!M.display.num_eselected)
	{
		HandleError("model_link", "No targets selected.");
		M.display.esel = tlist_e;
		M.display.num_eselected = num_tlist_e;
		return;
	}

	/* Check if they're trying to link from worldspawn */
	for (e=tlist_e; e; e=e->Next)
		if (e->Entity==M.WorldSpawn)
			NewMessage("Warning! Linking from worldspawn!");

   /* Check if they're trying to link to worldspawn */
	for (e=M.display.esel; e; e=e->Next)
		if (e->Entity==M.WorldSpawn)
			NewMessage("Warning! Linking to worldspawn!");

   targetname[0]=0;
   for (e=tlist_e;e;e=e->Next)
   {
      if (GetKeyValue(e->Entity,"target"))
      {
         if (targetname[0])
         {
            if (strcmp(targetname,GetKeyValue(e->Entity,"target")))
            {
               HandleError("model_link","Entities have different 'target' keys!");
               ClearSelEnts();
         		M.display.esel = tlist_e;
         		M.display.num_eselected = num_tlist_e;
         		return;
            }
         }
         else
         {
            strcpy(targetname,GetKeyValue(e->Entity,"target"));
         }
      }
   }
   for (e=M.display.esel;e;e=e->Next)
   {
      if (GetKeyValue(e->Entity,"targetname"))
      {
         if (targetname[0])
         {
            if (strcmp(targetname,GetKeyValue(e->Entity,"targetname")))
            {
               HandleError("model_link","Entities have different 'targetname' keys!");
               ClearSelEnts();
         		M.display.esel = tlist_e;
         		M.display.num_eselected = num_tlist_e;
         		return;
            }
         }
         else
         {
            strcpy(targetname,GetKeyValue(e->Entity,"targetname"));
         }
      }
   }

   if (!targetname[0])
   { /* TODO: should GetFreeTarget() be in entity.c ? */
      sprintf(targetname,"t%i",GetFreeTarget());
   }

	for (e=tlist_e;e;e=e->Next)
		SetKeyValue(e->Entity,"target",targetname);
	for (e=M.display.esel;e;e=e->Next)
		SetKeyValue(e->Entity,"targetname",targetname);

	NewMessage("Link Created.");

	ClearSelEnts();
	M.display.esel = tlist_e;
	M.display.num_eselected = num_tlist_e;

	Cmd_SetRedraw(2);
}


static cmd_reg_t ent_cmds[]={
{"entity_create",C_entity_create,"Create a new entity."},
{"entity_delete",C_entity_delete,"Delete the selected entities."},
{"entity_edit",C_entity_edit,"Edit the selected entities."},
{"entity_copy",C_entity_copy,"Copy the selected entities to the clipboard."},
{"entity_paste",C_entity_paste,"Paste entities from clipboard."},
{"entity_rotate",C_entity_rotate,"Change angles of selected entities."},

{"move_entity_left"    ,C_move_entity_left    ,"Move selected entities left."},
{"move_entity_right"   ,C_move_entity_right   ,"Move selected entities right."},
{"move_entity_up"      ,C_move_entity_up      ,"Move selected entities up."},
{"move_entity_down"    ,C_move_entity_down    ,"Move selected entities down."},
{"move_entity_forward" ,C_move_entity_forward ,"Move selected entities forwards."},
{"move_entity_backward",C_move_entity_backward,"Move selected entities backwards."},

{"model_create",C_model_create,"Create a new model."},
{"model_add_brush",C_model_add_brush,"Add a brush to a model."},
{"model_link",C_model_link,"Create a link between entities."},
};

static void RegCmds(void) __attribute__ ((constructor));
static void RegCmds(void)
{
   Cmd_Register(ent_cmds,sizeof(ent_cmds));
}

