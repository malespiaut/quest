#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>

#include "defines.h"
#include "types.h"

#include "cmds.h"

#include "camera.h"
#include "edprim.h"
#include "edsel.h"
#include "memory.h"
#include "quest.h"
#include "s_3d.h"
#include "s_error.h"
#include "s_gui.h"


static void C_brush_create_cube(void)
{
   vec3_t d;
   struct brush_s *b;

   Move(S_cur_vport, MOVE_FORWARD, &d, 100);
   b=AddBrush(PRIM_TEXRECT,
      S_cur_vport->camera_pos.x + d.x,
      S_cur_vport->camera_pos.y + d.y,
      S_cur_vport->camera_pos.z + d.z,
      32,
      32,
      32,
      0);
   if (b)
   {
      ClearSelAll();
      AddSelBrush(b);
   }
   Cmd_SetRedraw(2);
}


/* Create a room made of six wall brushes */
static void C_brush_create_room(void)
{
	int    i;
	char **keys;
	char **values;
	int    x, y, z, t;
	vec3_t d;
   struct brush_s *b;

	Move(S_cur_vport, MOVE_FORWARD, &d, 100);

	keys = (char **)Q_malloc(sizeof(char *) * 4);
	values = (char **)Q_malloc(sizeof(char *) * 4);
	if (!keys || !values)
	{
		S_Error("brush_create_room","Out of memory!");
		return;
	}

	for (i=0; i<4; i++)
	{
		keys[i] = (char *)Q_malloc(sizeof(char) * 30);
		values[i] = (char *)Q_malloc(sizeof(char) * 10);
		if (!keys[i] || !values[i])
		{
			S_Error("brush_create_room","Out of memory!");
			return;
		}
	}

	strcpy(keys[0], "X size");
	strcpy(keys[1], "Y size");
	strcpy(keys[2], "Z size");
	strcpy(keys[3], "Wall thickness");
	sprintf(values[0], "256");
	sprintf(values[1], "256");
	sprintf(values[2], "256");
	sprintf(values[3], "16");

	if (S_GUI_PopEntity("Create Room", keys, values, 4))
	{
		x = atoi(values[0]);
		y = atoi(values[1]);
		z = atoi(values[2]);
		t = atoi(values[3]);

      ClearSelAll();

		b=AddBrush(PRIM_CUBE,
				S_cur_vport->camera_pos.x + d.x + ((x + t)>>1),
				S_cur_vport->camera_pos.y + d.y,
				S_cur_vport->camera_pos.z + d.z,
				t, y, z, 1
						);
      if (b) AddSelBrush(b);
      
		b=AddBrush(PRIM_CUBE,
				S_cur_vport->camera_pos.x + d.x - ((x + t)>>1),
				S_cur_vport->camera_pos.y + d.y,
				S_cur_vport->camera_pos.z + d.z,
				t, y, z, 1
						);
      if (b) AddSelBrush(b);
      
		b=AddBrush(PRIM_CUBE,
				S_cur_vport->camera_pos.x + d.x,
				S_cur_vport->camera_pos.y + d.y + ((y + t)>>1),
				S_cur_vport->camera_pos.z + d.z,
				x, t, z, 1
						);
      if (b) AddSelBrush(b);
      
		b=AddBrush(PRIM_CUBE,
				S_cur_vport->camera_pos.x + d.x,
				S_cur_vport->camera_pos.y + d.y - ((y + t)>>1),
				S_cur_vport->camera_pos.z + d.z,
				x, t, z, 1
						);
      if (b) AddSelBrush(b);
      
		b=AddBrush(PRIM_CUBE,
				S_cur_vport->camera_pos.x + d.x,
				S_cur_vport->camera_pos.y + d.y,
				S_cur_vport->camera_pos.z + d.z + ((z + t)>>1),
				x, y, t, 1
						);
      if (b) AddSelBrush(b);
      
		b=AddBrush(PRIM_CUBE,
				S_cur_vport->camera_pos.x + d.x,
				S_cur_vport->camera_pos.y + d.y,
				S_cur_vport->camera_pos.z + d.z - ((z + t)>>1),
				x, y, t, 1
						);
      if (b) AddSelBrush(b);
	}

	for (i=0; i<4; i++)
	{
		Q_free(keys[i]);
		Q_free(values[i]);
	}
	Q_free(keys);
	Q_free(values);

   Cmd_SetRedraw(2);
}


static cmd_reg_t cbrush_cmds[]={
{"brush.create.cube",C_brush_create_cube,{"Brush/Create/Cube"   },{},"Create a cube."},
{"brush.create.room",C_brush_create_room,{"Brush/Create/Room..."},{},"Create a room."},
};

static void Init(void)
{
   Cmd_Register(cbrush_cmds,sizeof(cbrush_cmds));
}


#include "plugin.h"

static plugin_t cbrush=
{Init,"basic/cbrush","Brush creation (cube, room)."};

static void Register(void) __attribute__ ((constructor));
static void Register(void)
{
   Plugin_Register(&cbrush);
}

