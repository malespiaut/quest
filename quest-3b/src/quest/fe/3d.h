#ifndef FE__3D_H
#define FE__3D_H


extern struct viewport_s *S_cur_vport;


void S_UpdateCurViewport(void);
void S_UpdateAllViewports(void);

/* Calls func for each viewport */
void S_R_ForEachViewport(void (*func)(struct viewport_s *));


#endif

