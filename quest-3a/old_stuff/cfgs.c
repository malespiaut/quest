/*
cfgs.c file of the Quest Source Code

Copyright 1997, 1998 Alexander Malmberg
Copyright 1996, Trey Harrison and Chris Carollo

This program is distributed under the GNU General Public License.
See legal.txt for more information.
*/


#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <time.h>

#include "defines.h"
#include "types.h"

#include "cfgs.h"

#include "3d.h"
#include "cmds.h"
#include "error.h"
#include "keyboard.h"
#include "memory.h"
#include "mouse.h"
#include "quest.h"
#include "times.h"


#define AddDef(x,y) {x,#x,y},

def_t key_defs[]=
{
AddDef(KEY_ESCAPE  ,"Escape")
AddDef(KEY_ENTER   ,"Enter")
AddDef(KEY_SPACE   ,"Space")

AddDef(KEY_UP      ,"Up")
AddDef(KEY_DOWN    ,"Down")
AddDef(KEY_LEFT    ,"Left")
AddDef(KEY_RIGHT   ,"Right")

AddDef(KEY_INSERT  ,"Insert")
AddDef(KEY_HOME    ,"Home")
AddDef(KEY_PAGEUP  ,"Page up")
AddDef(KEY_DELETE  ,"Delete")
AddDef(KEY_END     ,"End")
AddDef(KEY_PAGEDOWN,"Page down")
AddDef(KEY_CAPS_LCK,"Caps lock")
AddDef(KEY_TAB     ,"Tab")
AddDef(KEY_BACKSPC ,"Baskspace")

AddDef(KEY_LF_BRACK,"[")
AddDef(KEY_RT_BRACK,"]")
AddDef(KEY_COLON   ,":")
AddDef(KEY_QUOTE   ,"\'")
AddDef(KEY_TILDE   ,"~")
AddDef(KEY_PIPE    ,"|")
AddDef(KEY_COMMA   ,",")
AddDef(KEY_PERIOD  ,".")
AddDef(KEY_Q_MARK  ,"?")

AddDef(KEY_PRINT_SC,"Print screen")
AddDef(KEY_SCR_LOCK,"Scroll lock")
AddDef(KEY_NUM_LOCK,"Num lock")

AddDef(KEY_MINUS   ,"+")
AddDef(KEY_PLUS    ,"-")
AddDef(KEY_E_MINUS ,"Extended +")
AddDef(KEY_E_PLUS  ,"Extended -")
AddDef(KEY_CENTER  ,"Center")

AddDef(KEY_1,"1")
AddDef(KEY_2,"2")
AddDef(KEY_3,"3")
AddDef(KEY_4,"4")
AddDef(KEY_5,"5")
AddDef(KEY_6,"6")
AddDef(KEY_7,"7")
AddDef(KEY_8,"8")
AddDef(KEY_9,"9")
AddDef(KEY_0,"0")

AddDef(KEY_A,"A")
AddDef(KEY_B,"B")
AddDef(KEY_C,"C")
AddDef(KEY_D,"D")
AddDef(KEY_E,"E")
AddDef(KEY_F,"F")
AddDef(KEY_G,"G")
AddDef(KEY_H,"H")
AddDef(KEY_I,"I")
AddDef(KEY_J,"J")
AddDef(KEY_K,"K")
AddDef(KEY_L,"L")
AddDef(KEY_M,"M")
AddDef(KEY_N,"N")
AddDef(KEY_O,"O")
AddDef(KEY_P,"P")
AddDef(KEY_Q,"Q")
AddDef(KEY_R,"R")
AddDef(KEY_S,"S")
AddDef(KEY_T,"T")
AddDef(KEY_U,"U")
AddDef(KEY_V,"V")
AddDef(KEY_W,"W")
AddDef(KEY_X,"X")
AddDef(KEY_Y,"Y")
AddDef(KEY_Z,"Z")

AddDef(KEY_F1 ,"F1")
AddDef(KEY_F2 ,"F2")
AddDef(KEY_F3 ,"F3")
AddDef(KEY_F4 ,"F4")
AddDef(KEY_F5 ,"F5")
AddDef(KEY_F6 ,"F6")
AddDef(KEY_F7 ,"F7")
AddDef(KEY_F8 ,"F8")
AddDef(KEY_F9 ,"F9")
AddDef(KEY_F10,"F10")

{0,0,0}
};
#define NUM_KEYS (sizeof(key_defs)/sizeof(key_defs[0]))

def_t k_flags[]=
{
#define KF_CTRL   0x0100
#define KF_ALT    0x0200
#define KF_SHIFT  0x0400

{KF_CTRL  ,"KEY_CTRL"  ,"Ctrl"},
{KF_ALT   ,"KEY_ALT"   ,"Alt"},
{KF_SHIFT ,"KEY_SHIFT" ,"Shift"},

#define KF_REPEAT 0x0800
{KF_REPEAT,"KEY_REPEAT","Repeat if held down"},

{0,0,0}
};
#define NUM_K_FLAGS (sizeof(k_flags)/sizeof(k_flags[0]))
#define FLAG_SHIFT (8)

def_t modes[NUM_MODES]=
{
   {MODE_MOVE  ,"MOVE"  ,"Movement keys"},
   {MODE_COMMON,"COMMON","Common keys"},

   {MODE_BRUSH ,"BRUSH" ,"Brush mode keys"},
   {MODE_FACE  ,"FACE"  ,"Face mode keys"},
   {MODE_ENTITY,"ENTITY","Entity mode keys"},
   {MODE_MODEL ,"MODEL" ,"Model mode keys"}
};

int FindDef(def_t *defs,char *name)
{
   int i;

   for (i=0;defs[i].name;i++)
   {
      if (!strcmp(defs[i].name,name))
         return defs[i].num;
   }
   Abort("FindDef","Unknown identifier %s!",name);
}

const char *GetDefName(def_t *defs,int v)
{
   int i;

   for (i=0;defs[i].name;i++)
   {
      if (defs[i].num==v)
         return defs[i].desc;
   }
   return "Unknown definition!";
}

typedef struct
{
   int n_defs;
   int *keys;
   char **cmds;
} cfg_t;

cfg_t cfgs[NUM_MODES];

void AddCfg(int mode,int key,const char *cmd)
{
   cfg_t *c;

   c=&cfgs[mode];

   c->keys=Q_realloc(c->keys,(c->n_defs+1)*sizeof(int));
   c->cmds=Q_realloc(c->cmds,(c->n_defs+1)*sizeof(int));
   if (!c->keys || !c->cmds)
      Abort("AddCfg","Out of memory!");

   c->keys[c->n_defs]=key;
   c->cmds[c->n_defs]=Q_strdup(cmd);
   if (!c->cmds[c->n_defs])
      Abort("AddCfg","Out of memory!");

   c->n_defs++;
}

static int flag_mask;

/* TODO: need to do this some better way someday */

static int rep_cmds[NUM_MODES];
static int rep_cmd;
static int lasttick=-1;

static int CheckKey(int key,int wait)
{
   if (((key>>FLAG_SHIFT)&~(KF_REPEAT>>FLAG_SHIFT))!=flag_mask)
      return 0;

   if (!TestKey(key&0xff))
      return 0;

   if (key&KF_REPEAT)
   {
      rep_cmd=1;
      if (lasttick==-1)
      {
         lasttick=GetTick();
         return 1;
      }
      else
      {
         if (GetTick()<lasttick+5)
            return 0;
         else
            return 1;
      }
   }
   else
   {
      if (wait)
         while (TestKey(key&0xff)) UpdateMouse();
   }

   return 1;
}

void CheckCfg(int mode)
{
   cfg_t *c;
   int i;

   flag_mask=0;

   if (TestKey(KEY_CONTROL))
      flag_mask|=KF_CTRL>>FLAG_SHIFT;

   if (TestKey(KEY_ALT))
      flag_mask|=KF_ALT>>FLAG_SHIFT;

   if (TestKey(KEY_RT_SHIFT))
      flag_mask|=KF_SHIFT>>FLAG_SHIFT;

   if (TestKey(KEY_LF_SHIFT))
      flag_mask|=KF_SHIFT>>FLAG_SHIFT;

   rep_cmd=0;

   c=&cfgs[mode];
   for (i=0;i<c->n_defs;i++)
   {
      if (CheckKey(c->keys[i],mode!=MODE_MOVE))
      {
         Cmd_Run(c->cmds[i]);

// the ExecCmd might have taken a long time, so recheck the flags
         flag_mask=0;
      
         if (TestKey(KEY_CONTROL))
            flag_mask|=KF_CTRL>>FLAG_SHIFT;
      
         if (TestKey(KEY_ALT))
            flag_mask|=KF_ALT>>FLAG_SHIFT;
      
         if (TestKey(KEY_RT_SHIFT))
            flag_mask|=KF_SHIFT>>FLAG_SHIFT;
      
         if (TestKey(KEY_LF_SHIFT))
            flag_mask|=KF_SHIFT>>FLAG_SHIFT;
      }
   }

   Cmd_HandleRedraw();

   if (rep_cmds[mode] && !rep_cmd)
      lasttick=-1;
   rep_cmds[mode]=rep_cmd;
}

