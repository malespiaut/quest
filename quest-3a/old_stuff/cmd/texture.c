#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>

#include "defines.h"
#include "types.h"

#include "cmds.h"

#include "edbrush.h"
#include "edface.h"
#include "message.h"
#include "quest.h"
#include "qui.h"
#include "tex.h"
#include "texpick.h"
#include "undo.h"


static void C_texture_cache_reread(void)
{
   ReadCache(1);
   NewMessage("Cache reread.");
}


static cmd_reg_t cmds[]={
{"texture_cache_reread",C_texture_cache_reread,"Rereads the texture cache."},
};

static void RegCmds(void) __attribute__ ((constructor));
static void RegCmds(void)
{
   Cmd_Register(cmds,sizeof(cmds));
}

