#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>

#include "defines.h"
#include "types.h"

#include "cmds.h"

#include "brush.h"
#include "button.h"
#include "edbrush.h"
#include "error.h"
#include "memory.h"
#include "mouse.h"
#include "newgroup.h"
#include "quest.h"
#include "qui.h"
#include "video.h"


static QUI_window_t *w;

static int base_group,active_group;

/* TODO */
static char    group_list[200][50];
static int     group_ref[200];

static int     b_hide_dot[20],b_smart_dot[20];


static void ReDraw(void)
{
   int i,j,k;
   group_t *g;

   /* Clear text area */
   for (i=w->pos.y + 51; i<w->pos.y + 293; i++)
      DrawLine(w->pos.x + 71, i, w->pos.x + 359, i, BG_COLOR);

   /* Clear button area */
   for (i=w->pos.y + 51; i<w->pos.y + 293; i++)
      DrawLine(w->pos.x + 16, i, w->pos.x + 67, i, BG_COLOR);

   /* Draw group list */
   for (i=base_group, j=0; (j<17) && (i<M.num_groups); i++, j++)
      QUI_DrawStr(w->pos.x + 75, w->pos.y + 52 + (j*14),
                  BG_COLOR, (i==active_group) ? 14 : 0,
                  0,FALSE,group_list[i]);

   /* Toggle appropriate buttons and draw colors */
   for (i=base_group, j=0; (i<M.num_groups) && (j<17); i++, j++)
   {
      for (k=0, g=M.GroupHead; (k<group_ref[i]) && (g); k++, g=g->Next) ;

      if ((g->flags & 0x02) != 0)
         ToggleButton(b_hide_dot[j],1);
      else
         ToggleButton(b_hide_dot[j],0);

      if ((g->flags & 0x04) != 0)
         ToggleButton(b_smart_dot[j],1);
      else
         ToggleButton(b_smart_dot[j],0);

      DrawSolidSquare(w->pos.x + 17, w->pos.y + 54 + (j*14), 10, g->color);
   }

   DrawButtons();

   RefreshPart(w->pos.x, w->pos.y, w->pos.x+w->size.x, w->pos.y+w->size.y);
   DrawMouse(mouse.x,mouse.y);
}

static void ReadStruct(void)
{
   int i,j;
   group_t *g;

   for (i=0;i<17;i++)
   {
      if (b_hide_dot[i]!=-1)
         RemoveButton(b_hide_dot[i]);
      if (b_smart_dot[i]!=-1)
         RemoveButton(b_smart_dot[i]);
   }

   /* Update popup structures */
   /* Allocate and sort group list */
   for (g=M.GroupHead, i=0; g; g=g->Next, i++)
   {
      strcpy(group_list[i], g->groupname);
      group_ref[i] = i;
   }
   BubbleSortGroups(group_list, group_ref, M.num_groups);
   base_group = 0;

   if (M.num_groups>17)
      j=17;
   else
      j=M.num_groups;
   for (i=0;i<j;i++)
   {
		b_hide_dot[i]=AddButtonPic(0,0,B_TOGGLE,"button_hidden_toggle");
      if (b_hide_dot[i]==-1)
         HandleError("GroupPupup","Error creating button");
		MoveButton(b_hide_dot[i],w->pos.x+50,w->pos.y+52+(i*14));

		b_smart_dot[i]=AddButtonPic(0,0,B_TOGGLE,"button_hidden_toggle");
      if (b_smart_dot[i]==-1)
         HandleError("GroupPupup","Error creating button");
		MoveButton(b_smart_dot[i],w->pos.x+32,w->pos.y+52+(i*14));
   }
   for (;i<17;i++)
   {
      b_hide_dot[i]=b_smart_dot[i]=-1;
   }
}


static void C_group_popup(void)
{
	unsigned char *temp_buf;

	group_t      *newg;
	group_t      *g;
	brush_t      *b;
	brushref_t   *bsel;
	entityref_t  *esel;
   entity_t     *e;

	char    new_group_name[50];

	int     i, j, k;

	int     b_ok,b_create,b_add,b_remove,b_delete;
	int     b_tiny_up,b_tiny_down;
   int     bp;


   active_group=-1;

	/* Set up window Position */
	w = &Q.window[POP_WINDOW_1 + Q.num_popups];

	w->size.x = 400;
	w->size.y = 350;
	w->pos.x = (video.ScreenWidth - w->size.x) / 2;
	w->pos.y = (video.ScreenHeight - w->size.y) / 2;

	/* Set up some buttons */
   PushButtons();
	b_ok     = AddButtonText(0,0,B_ENTER|B_ESCAPE,"OK");
	b_create = AddButtonText(0,0,0,"Create");
	b_delete = AddButtonText(0,0,0,"Delete");
	b_add    = AddButtonText(0,0,0,"Add");
	b_remove = AddButtonText(0,0,0,"Remove");

	MoveButton(b_ok, w->pos.x + 50, w->pos.y + w->size.y - 30);
	MoveButton(b_create,button[b_ok].x    +button[b_ok].sx + 5, w->pos.y + w->size.y - 30);
	MoveButton(b_delete,button[b_create].x+button[b_create].sx + 5, w->pos.y + w->size.y - 30);
	MoveButton(b_add,   button[b_delete].x+button[b_delete].sx + 5, w->pos.y + w->size.y - 30);
	MoveButton(b_remove,button[b_add].x   +button[b_add].sx + 5, w->pos.y + w->size.y - 30);

   for (i=0;i<17;i++)
   {
      b_smart_dot[i]=b_hide_dot[i]=-1;
   }

   ReadStruct();

	/* Set up scrolling buttons */
	b_tiny_up    =AddButtonPic(0,0,B_RAPID,"button_tiny_up");
	b_tiny_down  =AddButtonPic(0,0,B_RAPID,"button_tiny_down");
	MoveButton(b_tiny_up,w->pos.x+w->size.x-30,w->pos.y+52);
	MoveButton(b_tiny_down,w->pos.x+w->size.x-30,w->pos.y+w->size.y-70);

   /* Actually draw the window */
	QUI_PopUpWindow(POP_WINDOW_1 + Q.num_popups, "Grouping", &temp_buf);
	Q.num_popups++;

	/* Box Group selection area & Titles */
	QUI_DrawStr(w->pos.x + 75, w->pos.y + 33, BG_COLOR, 14,0,0,"Name");
	QUI_DrawStr(w->pos.x + 17, w->pos.y + 33, BG_COLOR, 14,0,0,"C");
	QUI_DrawStr(w->pos.x + 35, w->pos.y + 33, BG_COLOR, 14,0,0,"S");
	QUI_DrawStr(w->pos.x + 53, w->pos.y + 33, BG_COLOR, 14,0,0,"H");

   QUI_Frame(w->pos.x+70,w->pos.y+50,w->pos.x+360,w->pos.y+294);

   ReDraw();

	while (1)
	{
      UpdateMouse();
      bp=UpdateButtons();
		/* Check for left-click */
		if (bp!=-1)
		{
         if (bp==b_ok)
            break;

			if (bp==b_create)
         {
				if ((M.display.num_bselected==0) && (M.display.num_eselected==0))
            {
					HandleError("Grouping", "Nothing selected to group.");
            }
				else
				{
					GetGroupName(new_group_name);
					if (strlen(new_group_name) != 0)
					{
						/* Allocate new group */
						newg = (group_t *)Q_malloc(sizeof(group_t));
						newg->Last = NULL;
						newg->Next = M.GroupHead;
						M.GroupHead->Last = newg;
						M.GroupHead = newg;
						strcpy(newg->groupname, new_group_name);
						newg->color = 15;
						newg->flags = 0;
						M.num_groups++;

                  ReadStruct();
                  ReDraw();

						/* Apply new group to all selected brushes and entities */
						for (bsel=M.display.bsel; bsel; bsel=bsel->Next)
							bsel->Brush->Group = newg;
						for (esel=M.display.esel; esel; esel=esel->Next)
							esel->Entity->Group = newg;
					}
				}
			}

         if (bp==b_delete)
         {
				if (active_group == -1)
            {
					HandleError("Grouping", "No group selected.");
            }
				else
				if (strcmp(group_list[active_group], "World") == 0)
            {
					HandleError("Grouping", "Cannot delete World!");
            }
				else
				{
					/* Find group selected */
					for (k=0, g=M.GroupHead; (k<group_ref[active_group]) && (g); k++, g=g->Next);
					if (g != NULL)
					{
						/* Move all brushes into M.WorldGroup */
						for (b=M.BrushHead; b; b=b->Next)
						{
							if (b->Group == g)
								b->Group = M.WorldGroup;
						}
                  /* Entities too. */
						for (e=M.EntityHead; e; e=e->Next)
						{
							if (e->Group == g)
								e->Group = M.WorldGroup;
						}
						/* Actually remove group */
						if (g->Last != NULL)  g->Last->Next = g->Next;
						if (g->Next != NULL)  g->Next->Last = g->Last;
						if (g == M.GroupHead)   M.GroupHead = g->Next;
						Q_free(g);
						M.num_groups--;

                  ReadStruct();
                  ReDraw();
					}
				}
			}

         if (bp==b_add)
         {
				if (active_group == -1)
            {
					HandleError("Grouping", "No group selected.");
            }
				else
				{
					/* Find group selected */
					for (k=0, g=M.GroupHead; (k<group_ref[active_group]) && (g); k++, g=g->Next);
					if ((M.display.num_bselected == 0) &&
					    (M.display.num_eselected == 0))
               {
						HandleError("Grouping", "Nothing selected to add.");
               }
					else
					{
						for (bsel=M.display.bsel; bsel; bsel=bsel->Next)
							bsel->Brush->Group = g;
						for (esel=M.display.esel; esel; esel=esel->Next)
							esel->Entity->Group = g;
					}
				}
			}

         if (bp==b_remove)
         {
				if ((M.display.num_bselected == 0) && (M.display.num_eselected == 0))
            {
               HandleError("Grouping", "Nothing selected to remove.");
            }
				else
				{
					/* Move all selected brushes and entities into M.WorldGroup */
					for (bsel=M.display.bsel; bsel; bsel=bsel->Next)
						bsel->Brush->Group = M.WorldGroup;
					for (esel=M.display.esel; esel; esel=esel->Next)
						esel->Entity->Group = M.WorldGroup;
				}
			}

         if (bp==b_tiny_up)
         {
            if (base_group > 0)
               base_group--;
            ReDraw();
			}

         if (bp==b_tiny_down)
         {
				if ((base_group+17) < M.num_groups)
				   base_group++;
            ReDraw();
			}

         for (i=0;i<17;i++)
         {
            if (bp==b_hide_dot[i])
            {
               k=group_ref[i+base_group];
   				for (j=0,g=M.GroupHead;(j<k) && (g); j++, g=g->Next);
   				if (g!=NULL)
   				{
   					g->flags^=0x02;
   					ToggleButton(b_hide_dot[i],(button[b_hide_dot[i]].on)?0:1);
                  RefreshButton(b_hide_dot[i]);
   				}
            }
            if (bp==b_smart_dot[i])
            {
               k=group_ref[i+base_group];
   				for (j=0,g=M.GroupHead;(j<k) && (g); j++, g=g->Next);
   				if (g!=NULL)
   				{
   					g->flags^=0x04;
   					ToggleButton(b_smart_dot[i],(button[b_smart_dot[i]].on)?0:1);
                  RefreshButton(b_smart_dot[i]);
   				}
            }
         }
      }
      else // Didn't click on a button
      if (mouse.button&1)
      {
			/* Check for click in group area */
			if (InBox(w->pos.x + 70, w->pos.y + 50, w->pos.x + 360, w->pos.y + 294))
			{
				/* Find which group they clicked on */
				for (i=base_group, j=0; (j<17) && (i<M.num_groups); i++, j++)
				{
					if (InBox(w->pos.x + 70, w->pos.y + 52 + j*14, w->pos.x + 360, w->pos.y + 66 + j*14))
						active_group = i;
				}
				/* Draw group list */
				for (i=base_group, j=0; (j<17) && (i<M.num_groups); i++, j++)
					QUI_DrawStr(w->pos.x + 75, w->pos.y + 52 + (j*14),
					            BG_COLOR, (i==active_group) ? 14 : 0,
					            0,FALSE,group_list[i]);
				RefreshPart(w->pos.x, w->pos.y, w->pos.x+w->size.x, w->pos.y+w->size.y);
			}

			/* Check for click in color area */
			if (InBox(w->pos.x + 16, w->pos.y + 52, w->pos.x + 30, w->pos.y + 294))
			{
				j = ((mouse.y - w->pos.y - 52) / 14) + base_group;
				k = group_ref[j];
				for (i=0, g=M.GroupHead; (i<k) && (g); i++, g=g->Next);
				if (g != NULL)
				{
					g->color = (g->color + 16) % 176;
					DrawSolidSquare(w->pos.x + 17, w->pos.y + 54 + ((j-base_group)*14), 10, g->color);
				}
				RefreshPart(w->pos.x, w->pos.y, w->pos.x+w->size.x, w->pos.y+w->size.y);
				while (mouse.button == 1)
					UpdateMouse();
			}
		}
	}

	/* Pop down the window */
	Q.num_popups--;
	QUI_PopDownWindow(POP_WINDOW_1 + Q.num_popups, &temp_buf);

	/* Clean up buttons */
	for (i=0; i<17; i++)
	{
		if (b_hide_dot[i]!=-1)
		   RemoveButton(b_hide_dot[i]);
		if (b_smart_dot[i]!=-1)
		   RemoveButton(b_smart_dot[i]);
	}
	RemoveButton(b_ok);
	RemoveButton(b_create);
	RemoveButton(b_delete);
	RemoveButton(b_add);
	RemoveButton(b_remove);
	RemoveButton(b_tiny_up);
	RemoveButton(b_tiny_down);
   PopButtons();

   {
      brushref_t *b,*bn;

      for (b=M.display.bsel;b;b=bn)
      {
         bn=b->Next;

         if (b->Brush->Group)
            if (b->Brush->Group->flags&0x02)
               RemoveSelBrush(b);
      }
   }

	RefreshPart(w->pos.x, w->pos.y, w->pos.x+w->size.x, w->pos.y+w->size.y);

	Cmd_SetRedraw(2);
}


static cmd_reg_t cmds[]={
{"group_popup",C_group_popup,"Brings up the group edit dialog."},
};

static void RegCmds(void) __attribute__ ((constructor));
static void RegCmds(void)
{
   Cmd_Register(cmds,sizeof(cmds));
}

