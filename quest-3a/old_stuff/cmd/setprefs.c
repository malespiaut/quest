#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>

#include "defines.h"
#include "types.h"

#include "cmds.h"


/* TODO: make this work again */

static void C_set_prefs(void)
{
	int    i,j;
	char **keys;
	char **values;
   int n_keys;
   cfgvar_t *c;

   n_keys=0;
   for (i=0,c=cfgvars;i<NUM_VARS;i++,c++)
   {
      if (c->flags&EDIT)
         n_keys++;
   }

	keys = (char **)Q_malloc(sizeof(char *) * n_keys);
	values = (char **)Q_malloc(sizeof(char *) * n_keys);

	if (!keys || !values)
   {
      HandleError("set_prefs","Out of memory!");
      return;
   }

   j=0;
   c=cfgvars;
	for (i=0; i<n_keys; i++)
	{
		keys[i] = (char *)Q_malloc(sizeof(char) * 64);
		values[i] = (char *)Q_malloc(sizeof(char) * 64);

   	if (!keys[i] || !values[i])
      {
         HandleError("set_prefs","Out of memory!");
         return;
      }

      for (;j<NUM_VARS;j++,c++)
      {
         if (c->flags&EDIT)
         {
            strcpy(keys[i],c->nname);

            switch (c->type)
            {
            case INT:
               sprintf(values[i],"%i",*(int *)c->data);
               break;
            case FLT:
               sprintf(values[i],"%2.2f",*(float *)c->data);
               break;
            case STR:
               sprintf(values[i],"%s",(char *)c->data);
               break;
            }
            c++;
            break;
         }
      }
	}

	if (QUI_PopEntity("Preferences", keys, values,n_keys))
   {
      j=0;
      c=cfgvars;
   	for (i=0; i<n_keys; i++)
   	{
         for (;j<NUM_VARS;j++,c++)
         {
            if (c->flags&EDIT)
            {
               switch (c->type)
               {
               case INT:
                  sscanf(values[i],"%i",(int *)c->data);
                  break;
               case FLT:
                  sscanf(values[i],"%f",(float *)c->data);
                  break;
               case STR:
                  sscanf(values[i],"%s",(char *)c->data);
                  break;
               }
               c++;
               break;
            }
         }
   	}
   }

	for (i=0; i<n_keys; i++)
	{
		Q_free(keys[i]);
		Q_free(values[i]);
	}
	Q_free(keys);
	Q_free(values);

	SetMouseSensitivity(mouse_sens_x,mouse_sens_y);
	SetPal(PAL_QUEST);
	if ((!status.pop_menu) && (!MenuShowing))
		PopUpMenuWin();

   SetMouseSensitivity(mouse_sens_x,mouse_sens_y);
   SetPal(PAL_QUEST);
   Cmd_SetRedraw(2);
}

static cmd_reg_t cmds[]={
{"set_prefs",C_set_prefs,"Set preferences."},
};

static void RegCmds(void) __attribute__ ((constructor));
static void RegCmds(void)
{
   Cmd_Register(cmds,sizeof(cmds));
}

