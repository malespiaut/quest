#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>

#include <gtk/gtk.h>

#include "quest/fe/main.h"

#include "quest/config.h"
#include "quest/version.h"
#include "quest/fe/quest.h"

#include "fe/signals.h"
#include "fe/gtk/input.h"
#include "fe/gtk/message.h"
#include "fe/gtk/toolbar.h"
#include "fe/gtk/gl/g_3d.h"
#include "fe/gtk/gl/g_texpick.h"


void S_Exit(void)
{
   gtk_main_quit();
}

void S_SetMapName(const char *name)
{
   char buf[256];

   snprintf(buf,sizeof(buf)-1,"Quest - %s",name?name:"untitled");
   gtk_window_set_title(S_menu_window,buf);
}


int main(int argc, char **argv)
{
   InitQuestCore("gtk_gl");
/* TODO: use new system */
#if 0
/* TODO: Load and save
global file  $(prefix)/share/quest/quest.cfg
user file    ~/.quest.cfg
local file   ./quest.cfg
*/
#ifndef ALPHA /* disable while testing so I can change defaults easier */
#define QUEST_INSTALL_PREFIX "/usr/local/"
   Config_Load(QUEST_INSTALL_PREFIX "share/quest.cfg");
   Config_Load("~/.quest.cfg");
   Config_Load("./quest.cfg");
#endif
#endif

   gtk_init(&argc,&argv);


   S_InitSignals();
   S_InitInput();
   S_InitMenu(); /* need this first since all other windows are transient with regard to this  TODO? */
   S_InitMessages();
   S_InitToolbar();
   S_InitViewports();
   S_InitTexturePicker();

   S_NewMessage("Quest-GTK initialized (%s).",QUEST_VERSION);

   InitQuest(argc,argv);
   gtk_main();
   DoneQuest();

   S_DoneViewports();
   S_DoneToolbar();
   S_DoneMessages();
   S_DoneMenu();
   S_DoneInput();

#if 0
   Config_Save("quest.cfg");
#endif
   
   return 0;
}

