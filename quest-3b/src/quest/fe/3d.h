#ifndef FE__3D_H
#define FE__3D_H

/* TODO: this and fe/render.h sortof overlap */


extern struct viewport_s *S_cur_vport;


void S_UpdateCurViewport(void);
void S_UpdateAllViewports(void);

/* Calls func for each viewport */
void S_R_ForEachViewport(void (*func)(struct viewport_s *));


#endif

