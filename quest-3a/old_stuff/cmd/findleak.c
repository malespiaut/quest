#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>

#include "defines.h"
#include "types.h"

#include "cmds.h"

#include "bspleak.h"


static void C_find_leak(void)
{
   FindLeak();
   Cmd_SetRedraw(2);
}

static cmd_reg_t cmds[]={
{"find_leak",C_find_leak,"Search for a leak in the map."},
};

static void RegCmds(void) __attribute__ ((constructor));
static void RegCmds(void)
{
   Cmd_Register(cmds,sizeof(cmds));
}

