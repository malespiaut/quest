/*
newgroup.c file of the Quest Source Code

Copyright 1997, 1998 Alexander Malmberg
Copyright 1996, Trey Harrison and Chris Carollo

This program is distributed under the GNU General Public License.
See legal.txt for more information.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "defines.h"
#include "types.h"

#include "group.h"

#include "memory.h"
#include "quest.h"
#include "s_error.h"
#include "s_message.h"
#include "uid.h"
#include "undo.h"


/* TODO: handle group colors properly
have a MAX_COLORS thing, color starts at 0 and can be cycled through MAX_COLORS-1.
System dependent stuff keeps track of converting color number to real color, define
somewhere what colors the different numbers 'should' be.
*/


group_t *G_New(void)
{
   group_t *g;

   g=Q_malloc(sizeof(group_t));
   if (!g) return NULL;
   memset(g,0,sizeof(group_t));
   return g;
}

void G_FreeC(group_t *g)
{ /* Nothing to do, no fields are allocated */
   QASSERT(!g->real || (!g->Next && !g->Last));
}

void G_Free(group_t *g)
{
   G_FreeC(g);
   Q_free(g);
}

void G_Link(group_t *g)
{
   QASSERT(!g->Next && !g->Last);

   if (M.GroupHead!=NULL) M.GroupHead->Last = g;
   g->Next = M.GroupHead;
   g->Last = NULL;
   M.GroupHead = g;
   g->real=1;

   g->uid=GetGroupUID();

   M.num_groups++;

   U_GroupAdd(g);
}

void G_Unlink(group_t *g)
{
   QASSERT(g->Next || g->Last || g==M.GroupHead);
   QASSERT(g->real);

   U_GroupDelete(g);

   M.num_groups--;
   
   if (g->Next != NULL) g->Next->Last = g->Last;
   if (g->Last != NULL) g->Last->Next = g->Next;
   if (g==M.GroupHead) M.GroupHead=g->Next;

   g->Next=NULL;
   g->Last=NULL;
   g->real=0;
}

group_t *G_Duplicate(group_t *dest,group_t *src)
{
   if (!dest)
   {
      dest=Q_malloc(sizeof(group_t));
      if (!dest) return NULL;
   }
   memset(dest,0,sizeof(group_t));
   
   strcpy(dest->groupname,src->groupname);
   dest->color=src->color;
   dest->flags=src->flags;

   return dest;
}


int G_Size(ARG_UNUSED(group_t *g))
{
   return 0;
}

void G_Update(ARG_UNUSED(group_t *g))
{
}


map_uid_t CreateGroup(const char *groupname)
{
	group_t *g;

	for (g=M.GroupHead; g; g=g->Next)
		if (strcmp(g->groupname, groupname) == 0)
			return g->uid;

   g=G_New();
   strcpy(g->groupname,groupname);
   G_Link(g);

	return g->uid;
}


void RemoveGroup(const char *groupname)
{
	group_t *g;

	for (g=M.GroupHead; g; g=g->Next)
	{
		if (strcmp(g->groupname, groupname) == 0)
		{
         G_Unlink(g);
         G_Free(g);
			return;
		}
	}
   S_Error("RemoveGroup", "Unable to find group '%s'",groupname);
}


map_uid_t FindVisGroup(map_uid_t first)
{
   group_t *g;

   if (first && UID_Group(first))
   {
      if (!(UID_Group(first)->flags&GROUP_HIDDEN))
         return first;
   }

   for (g=M.GroupHead;g;g=g->Next)
   {
      if (!(g->flags&0x02))
         return g->uid;
   }

   S_NewMessage("Warning: Can't find any visible group!");
   if (first)
      return first;

   if (M.WorldGroup)
      return M.WorldGroup;

   if (M.GroupHead)
      return M.GroupHead->uid;

   /* TODO: handle this in all places that call this, no groups should be an ok situation */
   S_Error("FindVisGroup","No group found!");
   return 0;
}

