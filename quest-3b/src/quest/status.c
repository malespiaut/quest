#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>

#include "defines.h"
#include "types.h"

#include "status.h"

#include "config.h"


config_var_t
   *cv_debug,
   
   *cv_cam_pan_speed,
   *cv_cam_zoom_speed,
   *cv_cam_turn_frames,
   
   *cv_render_flags,
   
   *cv_edit_snap_size,

   *cv_texture_current,

   *cv_texture_align_rotate,
   *cv_texture_align_shiftx,
   *cv_texture_align_shifty,
   *cv_texture_align_scalex,
   *cv_texture_align_scaley

   ;


int
   c_texture_locking;
   

void Status_Init(void)
{
   cv_debug=Cfg_DefVar(NULL,"debug","0","Activate debug mode.");
   
   cv_cam_pan_speed=Cfg_DefVar(NULL,"cam.pan_speed","10","Movement speed in viewports.");
   cv_cam_zoom_speed=Cfg_DefVar(NULL,"cam.zoom_speed","1.1","Zooming speed in viewports.");
   cv_cam_turn_frames=Cfg_DefVar(NULL,"cam.turn_frames","10","Number of frames rendered when turning in axis-aligned mode.");
   
   cv_render_flags=Cfg_DefVar(NULL,"render.flags","0x70e","Flags that control what is rendered.");
   
   cv_edit_snap_size=Cfg_DefVar(NULL,"edit.snap_size","16","The size of the grid everything is snapped to.");

   cv_texture_current=Cfg_DefVar(NULL,"texture.current",DEFAULT_TEXTURE,"The current texture.");

   cv_texture_align_rotate=Cfg_DefVar(NULL,"texture.align.rotate","0","Default alignment properties.");
   cv_texture_align_shiftx=Cfg_DefVar(NULL,"texture.align.shiftx","0","Default alignment properties.");
   cv_texture_align_shifty=Cfg_DefVar(NULL,"texture.align.shifty","0","Default alignment properties.");
   cv_texture_align_scalex=Cfg_DefVar(NULL,"texture.align.scalex","1","Default alignment properties.");
   cv_texture_align_scaley=Cfg_DefVar(NULL,"texture.align.scaley","1","Default alignment properties.");

   c_texture_locking=0;
}

