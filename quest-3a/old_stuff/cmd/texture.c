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

static void C_texture_pick(void)
{
   char temp_str[256];
   brushref_t *b;
   fsel_t *f;

   TexturePicker(texturename, temp_str);
   if (temp_str[0] != 0)
   {
      strcpy(texturename, temp_str);

      if (M.display.num_bselected || M.display.num_fselected)
         SUndo(UNDO_NONE,UNDO_CHANGE);

      for (b=M.display.bsel; b; b=b->Next)
         ApplyTexture(b->Brush, texturename);
      for (f=M.display.fsel; f; f=f->Next)
         ApplyFaceTexture(f, texturename);
      if (M.display.num_bselected || M.display.num_fselected)
         NewMessage("%s applied to all selected brushes.",texturename);
      else
         NewMessage("%s selected as active texture.",texturename);
      QUI_RedrawWindow(STATUS_WINDOW);
   }
   Cmd_SetRedraw(2);
}


static cmd_reg_t cmds[]={
{"texture_cache_reread",C_texture_cache_reread,"Rereads the texture cache."},
{"texture_pick",C_texture_pick,"Allows you to select a texture for the selected brushes/faces."},
};

static void RegCmds(void) __attribute__ ((constructor));
static void RegCmds(void)
{
   Cmd_Register(cmds,sizeof(cmds));
}

