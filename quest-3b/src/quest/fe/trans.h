#ifndef FE__TRANS_H
#define FE__TRANS_H

/* Translate to and from screen coordinates and 3d coordinates */
int S_R_Trans_Vert(vec3_t v,vec3_t *sv);
int S_R_Trans_SVert(vec3_t sv,vec3_t *v);

/* Return an origin and a vector for tracing 'into' the screen from spos */
int S_R_GetVector(vec3_t spos,vec3_t *org,vec3_t *dir);

/* Return position of mouse in viewport */
int S_R_GetMousePos(vec3_t *spos);

int S_R_IsNear(vec3_t sv1,vec3_t sv2);
int S_R_IsInBox(vec3_t sv,vec3_t min,vec3_t max);


/* Return 1 if the the prefered mode of selection is solid-based, or 0 if
wireframe. */
int S_R_PreferSolid(void);

#endif

