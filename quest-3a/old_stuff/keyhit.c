/*
keyhit.c file of the Quest Source Code

Copyright 1997, 1998 Alexander Malmberg
Copyright 1996, Trey Harrison and Chris Carollo

This program is distributed under the GNU General Public License.
See legal.txt for more information.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#include "defines.h"
#include "types.h"

#include "keyhit.h"

#include "cfgs.h"
#include "status.h"


void CheckKeyHit(void)
{
   CheckCfg(MODE_MOVE);
   CheckCfg(MODE_COMMON);

   switch (status.edit_mode)
   {
      case BRUSH:
         CheckCfg(MODE_BRUSH);
         break;
      case FACE:
         CheckCfg(MODE_FACE);
         break;
      case ENTITY:
         CheckCfg(MODE_ENTITY);
         break;
      case MODEL:
         CheckCfg(MODE_MODEL);
         break;
   }
}

void CheckMoveKeys(void)
{
   CheckCfg(MODE_MOVE);
}

