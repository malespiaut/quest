#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>

#include "defines.h"
#include "types.h"

#include "cmds.h"

#include "brush.h"
#include "editface.h"
#include "edvert.h"
#include "game.h"
#include "quest.h"
#include "undo.h"


static void C_face_select_all_verts(void)
{
	int      j;
	fsel_t  *f;
	brush_t *b;
	plane_t *p;

	ClearSelVerts();

	for (f=M.display.fsel; f; f=f->Next)
	{
		b = f->Brush;
		p = &b->plane[f->facenum];
		for (j=0; j<p->num_verts; j++)
		{
         AddSelectVert(b,p->verts[j]);
		}
	}
	Cmd_SetRedraw(2);
}

/* TODO: move EditFace() to own file */
static void C_face_edit(void)
{
   SUndo(UNDO_NONE,UNDO_CHANGE);
   EditFace();
   Cmd_SetRedraw(2);
}

/* TODO: have games add this command themselves? */
static void C_face_flags(void)
{
   SUndo(UNDO_NONE,UNDO_CHANGE);
   if (Game.tex.settexdef)
      Game.tex.settexdef();
}


static void C_face_next(void)
{
   if (M.display.num_fselected!=1)
      return;
   M.display.fsel->facenum++;
   if (M.display.fsel->facenum>=M.display.fsel->Brush->num_planes)
      M.display.fsel->facenum=0;
   Cmd_SetRedraw(2);
}

static void C_face_prev(void)
{
   if (M.display.num_fselected!=1)
      return;
   M.display.fsel->facenum--;
   if (M.display.fsel->facenum<0)
      M.display.fsel->facenum=M.display.fsel->Brush->num_planes-1;
   Cmd_SetRedraw(2);
}


static cmd_reg_t face_cmds[]={
{"face_select_all_verts",C_face_select_all_verts,"Select all vertices on all selected faces."},

/* TODO: these two work on faces and brushes, shouldn't be here. Should
probably make a parameter passing system so lists can be passed to commands.
If a function is marked as accepting a list of faces, it can be given
a list of the selected faces, or a list of all selected faces on all
selected brushes.
*/
{"face_edit",C_face_edit,"Edit texture alignment information for selected faces/brushes."},
{"face_flags",C_face_flags,"Edit face flags for selected faces/brushes."},

{"face_next",C_face_next,"Select next face on current brush."},
{"face_prev",C_face_prev,"Select previous face on current brush."},
};

static void RegCmds(void) __attribute__ ((constructor));
static void RegCmds(void)
{
   Cmd_Register(face_cmds,sizeof(face_cmds));
}

