#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>

#include "defines.h"
#include "types.h"

#include "plugin.h"

#include "hook.h"
#include "s_error.h"


plugin_t **plugins;
int num_plugins;


void Plugin_Register(plugin_t *p)
{
/*   printf("Plugin_Register: %p (%p '%s' '%s')\n",
      p,p->init,p->name,p->desc);*/

   plugins=realloc(plugins,sizeof(plugin_t *)*(num_plugins+1));
   plugins[num_plugins]=p;
   p->active=0;
   num_plugins++;
}


plugin_t *Plugin_Lookup(const char *name)
{
   int i;
   plugin_t **p;

   for (i=0,p=plugins;i<num_plugins;i++,p++)
      if (!strcmp(name,(*p)->s.name)) return *p;
   return NULL;
}


void Plugin_Activate(plugin_t *p)
{
   if (p->active) return;
   if (p->f.init)
   {
      if (!p->f.init())
         return;
   }
   p->active=1;
}

void Plugin_Deactivate(plugin_t *p)
{
   if (!p->active) return;
   if (p->f.done)
   {
      if (!p->f.done())
         return;
   }
   Hook_Call(hk_plugin_remove,p);
   p->active=0;
}


static void Plugin_ActivateBasic(void)
{
   int i;
   plugin_t **p;

   for (i=0,p=plugins;i<num_plugins;i++,p++)
   {
      if (!strncmp((*p)->s.name,"basic/",6)) Plugin_Activate(*p);
   }
}


void Plugin_Init(void)
{
/* TODO  use configuration settings to do this */
   Plugin_ActivateBasic();
   Plugin_Activate(Plugin_Lookup("games/quake"));
}

