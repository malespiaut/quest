/*
tool.c file of the Quest Source Code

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

#include "tool.h"

#include "button.h"
#include "cmds.h"
#include "qui.h"


static int b_turn_left,b_turn_right;
static int b_look_up,b_look_down;
static int b_brush,b_move,b_split,b_copy,b_texture;


/*
  TODO: Make these customizable
*/
void UpdateTool(void)
{
   int bp;

   bp=UpdateButtons();

   if (bp==-1)
      return;

   /* Hit an editing button */
   if (bp==b_brush)
      Cmd_Run("brush_create_cube");

   if (bp==b_copy)
      Cmd_Run("brush_copy");

   if (bp==b_texture)
      Cmd_Run("texture_select");

   if (bp==b_move)
      Cmd_Run("brush_mirror");

   if (bp==b_split)
      Cmd_Run("face_split");

   if (bp==b_turn_left)
      Cmd_Run("rot_left");

   if (bp==b_turn_right)
      Cmd_Run("rot_right");

   if (bp==b_look_up)
      Cmd_Run("rot_up");

   if (bp==b_look_down)
      Cmd_Run("rot_down");
} 

void InitTool(void)
{
   QUI_window_t *w;

	w = &Q.window[TOOL_WINDOW];

   b_turn_left= AddButtonPic(w->pos.x+3, w->pos.y+33,0,"button_turn_left");
   b_turn_right=AddButtonPic(w->pos.x+33,w->pos.y+33,0,"button_turn_right");
   b_look_up=   AddButtonPic(w->pos.x+63,w->pos.y+33,0,"button_look_up");
   b_look_down= AddButtonPic(w->pos.x+93,w->pos.y+33,0,"button_look_down");
   
   b_brush=  AddButtonPic(w->pos.x+3,  w->pos.y+5,0,"button_brush");
   b_move=   AddButtonPic(w->pos.x+33, w->pos.y+5,0,"button_move");
   b_split=  AddButtonPic(w->pos.x+63, w->pos.y+5,0,"button_split");
   b_copy=   AddButtonPic(w->pos.x+93, w->pos.y+5,0,"button_copy");
   b_texture=AddButtonPic(w->pos.x+123,w->pos.y+5,0,"button_texture");

   MoveButton(b_turn_left, w->pos.x+3, w->pos.y+33);
   MoveButton(b_turn_right,w->pos.x+33,w->pos.y+33);
   MoveButton(b_look_up,   w->pos.x+63,w->pos.y+33);
   MoveButton(b_look_down, w->pos.x+93,w->pos.y+33);

   MoveButton(b_brush,  w->pos.x+3,  w->pos.y+5);
   MoveButton(b_move,   w->pos.x+33, w->pos.y+5);
   MoveButton(b_split,  w->pos.x+63, w->pos.y+5);
   MoveButton(b_copy,   w->pos.x+93, w->pos.y+5);
   MoveButton(b_texture,w->pos.x+123,w->pos.y+5);

   DrawButtons();

/*   QUI_AddButton("button_forward", w->pos.x+93, w->pos.y+63);
   QUI_AddButton("button_left", w->pos.x+3, w->pos.y+90);
   QUI_AddButton("button_down", w->pos.x+33, w->pos.y+90);
   QUI_AddButton("button_right", w->pos.x+63, w->pos.y+90);
   QUI_AddButton("button_up", w->pos.x+93, w->pos.y+63);
   QUI_AddButton("button_backward", w->pos.x+93, w->pos.y+90);*/
}

