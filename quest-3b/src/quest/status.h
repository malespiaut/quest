#ifndef STATUS_H
#define STATUS_H

extern struct config_var_s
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

extern int
   c_texture_locking;

void Status_Init(void);
   
#endif

