#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>

#include "defines.h"
#include "types.h"

#include "cmds.h"

#include "cmds.h"

#include "camera.h"
#include "edprim.h"
#include "error.h"
#include "memory.h"
#include "qui.h"
#include "quest.h"
//#include "undo.h"


static void CreateBrush(int type)
{
#define MAX_KEYS 4
typedef struct
{
   int typenum;
   int num;
   const char *name;
   const char *(keys[MAX_KEYS]);
   const char *(def_val[MAX_KEYS]);
} prim_type_t;
static prim_type_t prims[]=
{

/*
These MUST match the order of parameters to the actual functions
above.
*/
{NPRISM,4,"Prism",
  {"Sides","Radius","Height","Eccentricity"},
  {"12"   ,"64"    ,"64"    ,"1.0"}
},

{PYRAMID,4,"Pyramid",
  {"Sides","Radius","Height","Eccentricity"},
  {"4"    ,"64"    ,"64"    ,"1.0"}
},

{DODEC,2,"Dodecahedron",
  {"Radius","Eccentricity"},
  {"100"   ,"1.0"}
},

{ICOS,2,"Icosahedron",
  {"Length of edge","Eccentricity"},
  {"100"           ,"1.0"}
},

{BUCKY,2,"Buckyball",
  {"Radius","Eccentricity"},
  {"100"   ,"1.0"}
},

{TORUS,4,"Torus",
  {"Minor Sides","Minor Radius","Major Sides","Major Radius"},
  {"10"         ,"20"          ,"8"          ,"100"}
},

{0}
};

	int i;
	const char **keys;
	char **values;
	float a[MAX_KEYS];
	int dx, dy, dz;

   prim_type_t *p;

   for (p=prims;p->typenum;p++)
      if (p->typenum==type)
         break;
   if (!p->typenum)
   {
      HandleError("CreateBrush","Unknown brush type %i!",type);
      return;
   }

	Move(M.display.active_vport, MOVE_FORWARD, &dx, &dy, &dz, 100);

	keys = p->keys;
	values = (char **)Q_malloc(sizeof(char *) * p->num);

	if (!values)
	{
		HandleError("CreateBrush","Out of memory!");
		return;
	}

	for (i=0; i<p->num; i++)
	{
		values[i] = (char *)Q_malloc(sizeof(char) * 10);
		if (!values[i])
		{
			HandleError("CreateBrush","Out of memory!");
			return;
		}

      strcpy(values[i],p->def_val[i]);
	}

	if (QUI_PopEntity(p->name,(char **)keys, values, p->num))
	{
      for (i=0;i<p->num;i++)
         a[i]=atof(values[i]);

		SUndo(UNDO_NONE,UNDO_NONE);
		AddBrush(type,
				M.display.vport[M.display.active_vport].camera_pos.x + dx,
				M.display.vport[M.display.active_vport].camera_pos.y + dy,
				M.display.vport[M.display.active_vport].camera_pos.z + dz,
				a[0], a[1], a[2], a[3]
				);
	}

	for (i=0; i<p->num; i++)
	{
		Q_free(values[i]);
	}
	Q_free(values);
}


static void C_brush_create_prism  (void) { CreateBrush(NPRISM ); Cmd_SetRedraw(2); }
static void C_brush_create_pyramid(void) { CreateBrush(PYRAMID); Cmd_SetRedraw(2); }
static void C_brush_create_dodec  (void) { CreateBrush(DODEC  ); Cmd_SetRedraw(2); }
static void C_brush_create_icos   (void) { CreateBrush(ICOS   ); Cmd_SetRedraw(2); }
static void C_brush_create_bucky  (void) { CreateBrush(BUCKY  ); Cmd_SetRedraw(2); }
static void C_brush_create_torus  (void) { CreateBrush(TORUS  ); Cmd_SetRedraw(2); }

static cmd_reg_t prim_cmds[]={
{"brush_create_prism"  ,C_brush_create_prism  ,"Create a prism."        },
{"brush_create_pyramid",C_brush_create_pyramid,"Create a pyramid."      },
{"brush_create_dodec"  ,C_brush_create_dodec  ,"Create a dodecahedron." },
{"brush_create_icos"   ,C_brush_create_icos   ,"Create an icosahedron." },
{"brush_create_bucky"  ,C_brush_create_bucky  ,"Create a buckyball."    },
{"brush_create_torus"  ,C_brush_create_torus  ,"Create a torus."        },
};

static void RegCmds(void) __attribute__ ((constructor));
static void RegCmds(void)
{
   Cmd_Register(prim_cmds,sizeof(prim_cmds));
}

