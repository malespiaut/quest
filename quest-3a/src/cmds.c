#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <setjmp.h>

#include "defines.h"
#include "types.h"

#include "cmds.h"

#include "s_3d.h"
#include "s_error.h"
#include "s_input.h"
#include "s_menu.h"
#include "undo.h"

/* For help-mode */
/* TODO: implement help-mode as a start-of-command hook? */
#include "s_message.h"
#include "s_gui.h"

#include "s_sys.h"

/*
TODO: rewrite to use hook based system. Commands are named hooks. Cmd_Run
is just a wrapper for external command calls, and turns them into the correct
hook calls. Keep hook list sorted for speed.
*/

static cmd_reg_t *cmds=NULL;
static int num_cmds=0;


cmd_reg_t *Cmd_Lookup(const char *name)
{
   cmd_reg_t *c;
   int i;

   if (!name) return NULL;
   for (i=0,c=cmds;i<num_cmds;i++,c++)
      if (!strcmp(name,c->name))
         return c;
   return NULL;
}


static int help_mode;

static int in_command;
static int cur_filter;

void Cmd_Run(const char *name)
{
   cmd_reg_t *c;

   c=Cmd_Lookup(name);
   if (!c)
   {
      S_Error("Cmd_Run","No such command: '%s'",name);
      return;
   }

   if (help_mode)
   {
      S_GUI_HelpCmd(c);
      help_mode=0;
      return;
   }

   if (!in_command)
   {
      in_command++;
      if (!(c->f.flags&CMD_NOUNDO))
      {
         if (c->f.undo_name)
            Undo_Start(c->f.undo_name,1,0);
         else
            Undo_Start(name,0,0);
      }
      else
      {
         Undo_Start(NULL,0,1);
      }
      c->func();
      Undo_Done();
      Cmd_HandleRedraw();
      in_command--;
      return;
   }

   in_command++;
   if (cur_filter && !(c->f.flags&cur_filter))
      return;
   if (c->f.flags&CMD_NOUNDO)
      return;
   c->func();
   Cmd_HandleRedraw();
   in_command--;
}


void Cmd_Push(int filter)
{
   QASSERT(in_command==1);
   cur_filter=filter;
}

void Cmd_Pop(void)
{
   QASSERT(in_command==1);
   cur_filter=0;
}


static void C_help_mode(void)
{
   help_mode=1;
   S_NewMessage("Help-mode activated, select a command to get help on it.");
}

static cmd_reg_t cmd_help_mode[]={
{"help_mode",C_help_mode,{"Help/Help-mode","control+h"},{},
"Activates help-mode.",
"This command activates help-mode. When you activate the next command (by "
"e.g pressing a key, clicking somewhere, selecting something from the "
"menu, or whatever), instead of running it a help box will be brought "
"up with information about the command, including what key and what "
"menu item activates it, and a description of what it does and how to "
"use it. After you have selected one command, everything goes back to "
"normal."
},
};


void Cmd_Register(cmd_reg_t *cmd,int size)
{
   int i;

   {
static int init;
      if (!init)
      {
         init=1;
         Cmd_Register(cmd_help_mode,sizeof(cmd_help_mode));
      }
   }
   
   size/=sizeof(cmd_reg_t);
   cmds=realloc(cmds,sizeof(cmd_reg_t)*(num_cmds+size));
   if (!cmds) S_Abort("Cmd_Register","Out of memory!");
   memcpy(&cmds[num_cmds],cmd,size*sizeof(cmd_reg_t));
   num_cmds+=size;

   for (i=0;i<size;i++,cmd++)
   {
      if (cmd->d.key)
         S_Key_Bind(cmd->d.key,cmd->name);
      if (cmd->d.menu)
      {
         char buf[128];
         const char *c;
         char *d;
         struct S_Menu *m;

         m=S_RootMenu;
         for (c=cmd->d.menu;*c;)
         {
            for (d=buf;*c && *c!='/';) *d++=*c++;
            *d=0;
            if (*c=='/')
            {
               m=S_Menu_Submenu(m,buf);
               c++;
            }
         }
         S_Menu_AddItem(m,buf,cmd->name,0);
      }
   }
}


/* TODO: move command helper functions to different file? */

static int redraw;

void Cmd_SetRedraw(int i)
{
   if (i>redraw) redraw=i;
}

void Cmd_HandleRedraw(void)
{
   if (redraw==1)
      S_UpdateCurViewport();
   if (redraw==2)
      S_UpdateAllViewports();

   redraw=0;
}


/* TODO: handle better */
void Cmd_Abort(const char *proc,const char *format, ...)
{
   char buf[256];
   va_list args;

   va_start(args,format);
   vsnprintf(buf,sizeof(buf)-1,format,args);
   va_end(args);

   S_Abort("Cmd_Abort","%s: %s",proc,buf);
}

