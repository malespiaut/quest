/*
edbrush.c file of the Quest Source Code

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

#include "edbrush.h"

#include "brush.h"
#include "edsel.h"
#include "undo.h"


void DeleteBrush(brush_t *b)
{
   B_Unlink(b);
   B_Free(b);
}

