/*
undo.h file of the Quest Source Code

Copyright 1997, 1998 Alexander Malmberg
Copyright 1996, Trey Harrison and Chris Carollo

This program is distributed under the GNU General Public License.
See legal.txt for more information.
*/

#ifndef UNDO_H
#define UNDO_H


/*
These must be called every time real map objects are touched. _ALL_
functions that touch map objects must call these, including
utility functions. The caller of a function should not have to worry
about wrapping it with calls to U_xxxModify().

Calling these several times with the same object will be handled
properly. Calling these with objects that aren't in the real map
lists is OK, the calls will be ignored.

Remember to call the U_xxxModify() functions _before_ actually modifying the
object.

The U_xxxAdd and U_xxxDelete functions are called automatically by the x_Link
and x_Unlink functions. Since nobody else is supposed to link or unlink objects,
nobody else should need to call them.

*/

void U_BrushAdd(struct brush_s *b);
void U_BrushModify(struct brush_s *b);
void U_BrushDelete(struct brush_s *b);

void U_EntityAdd(struct entity_s *e);
void U_EntityModify(struct entity_s *e);
void U_EntityDelete(struct entity_s *e);

void U_GroupAdd(struct group_s *g);
void U_GroupModify(struct group_s *g);
void U_GroupDelete(struct group_s *g);


void Undo_Start(const char *name,int combine,int noundo);
void Undo_Done(void);

/* Goes over the undo information and updates everything that needs updating,
e.g. CalcBrushCenter and reallocing renderer fields. Called automatically by
Undo_Done, but also needs to be called in interactive commands if changes
are to be visible. */
void Undo_Update(void);

void Undo_Clear(void);

void Undo_Init(void);

#endif

