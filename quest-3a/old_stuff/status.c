/*
status.c file of the Quest Source Code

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

#include "status.h"


typedef struct
{
   char    game_str[512];

   char    tex_str[512];

   char    class_dir[512];

	int     snap_size;
	int     angle_snap_size;

} status_t;


/* TODO: keep things like this? */
status_t   status;     /* Status of Quest variables*/

