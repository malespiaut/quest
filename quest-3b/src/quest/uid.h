/*
uid.h file of the Quest Source Code

Copyright 1997, 1998 Alexander Malmberg
Copyright 1996, Trey Harrison and Chris Carollo

This program is distributed under the GNU General Public License.
See legal.txt for more information.
*/

#ifndef UID_H
#define UID_H

map_uid_t GetBrushUID(void);
map_uid_t GetEntityUID(void);
map_uid_t GetGroupUID(void);

struct entity_s *UID_Entity(map_uid_t u);
struct brush_s *UID_Brush(map_uid_t u);
struct group_s *UID_Group(map_uid_t u);

#endif

