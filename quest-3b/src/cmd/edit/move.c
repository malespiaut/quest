#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>

#include "defines.h"
#include "types.h"

#include "qfunc.h"

#include "camera.h"
#include "config.h"
#include "error.h"
#include "quest.h"
#include "status.h"
#include "transform.h"
#include "fe/3d.h"
#include "fe/message.h"


static void C_edit_move(qatom_t l)
{
	vec3_t delta;
	int dir=QINT(QLIST(&l,0));

	if (!M.sel.vsel && !M.sel.esel && !M.sel.bsel && !M.sel.fsel)
	{
		S_NewMessage("edit.move: Nothing selected!");
		return;
	}

	Move90(S_cur_vport,dir,&delta,cv_edit_snap_size->i);

	TransformMove(delta,&M.sel);
}
static func_t F_edit_move=
{"edit.move",FUNC_VOID,{fva:C_edit_move},NULL,"i",0,
{"Moves the current selection.",
"This command moves the current selection in some "
"direction. The distance moved is controlled by edit.snap_size."
"\n\n"
"If any vertices are selected, they will be moved. If no vertices are "
"selected, all vertices of all selected brushes and faces are moved. "
"If any entities are selected, they will also be moved. If they have "
"an origin field, it will be updated. If an entity has any brushes attached, "
"they will also be moved. If a brush is part of a selected entity, and is "
"selected itself, the entire brush will be moved even if only some of its "
"vertices are selected."}
};

static func_t *funcs[]={&F_edit_move};

#include "plugin.h"
PLUGIN_HEAD

static plugin_t plugin=
{{Init},{"edit.move","Fundamental selection movement commands."}};

PLUGIN_FOOT_FUNCS

