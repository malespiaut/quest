#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>

#include "defines.h"
#include "types.h"

#include "cmds.h"

#include "brush.h"
#include "quest.h"
#include "s_message.h"
#include "undo.h"


static void C_add_brush(void)
{
	bsel_t *b;
	entity_t *e;

	if (!M.sel.num_bselected)
	{
		S_NewMessage("entity.add_brush: At least one brush must be selected.");
		return;
	}

   if (M.sel.num_eselected!=1)
   {
		S_NewMessage("entity.add_brush: Exactly one entity must be selected.");
		return;
	}

   e=M.sel.esel->Entity;
	for (b=M.sel.bsel;b;b=b->Next)
   {
      U_BrushModify(b->Brush);
		b->Brush->Entity = e->uid;
   }

	Cmd_SetRedraw(2);
}


static cmd_reg_t cmds[]={
{"entity.add_brush",C_add_brush,{"Entity/Add brush"},{},"Add the selected brushes to the selected entity."},
};

static void Init(void)
{
   Cmd_Register(cmds,sizeof(cmds));
}

#include "plugin.h"

static plugin_t plugin=
{Init,"basic/entity","Basic entity commands."};

static void Register(void) __attribute__ ((constructor));
static void Register(void)
{
   Plugin_Register(&plugin);
}

