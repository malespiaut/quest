/*
edvert.c file of the Quest Source Code

Copyright 1997, 1998 Alexander Malmberg
Copyright 1996, Trey Harrison and Chris Carollo

This program is distributed under the GNU General Public License.
See legal.txt for more information.
*/

#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>

#include "defines.h"
#include "types.h"

#include "edvert.h"

#include "brush.h"
#include "camera.h"
#include "config.h"
#include "map.h"
#include "memory.h"
#include "quest.h"
#include "s_3d.h"
#include "s_error.h"
#include "undo.h"


void MoveSelVert(int dir)
{
	vec3_t d;
	vsel_t *v;

	Move90(S_cur_vport, dir, &d, Cfg_Int("edit.snap_size"));
	for (v=M.sel.vsel; v; v=v->Next)
	{ /* TODO: call for each bsel and fsel instead */
      U_BrushModify(v->Brush);
      v->Brush->verts[v->num].x += d.x;
      v->Brush->verts[v->num].y += d.y;
      v->Brush->verts[v->num].z += d.z;
	}
}

