#ifndef CLIP_H
#define CLIP_H

/*
 0 - Line on plane
-1 - Line in front of plane
-2 - Line behind plane
-3 - Line split, v1 in front
-4 - Line split, v2 in front
*/
int SplitLine(vec3_t v1,vec3_t v2,vec3_t *s,plane_t *p);


/*
 0 - Line completely clipped
-1 - Line not clipped (in front of or on plane)
-2 - v1 in front of plane
-3 - v2 in front of plane
*/
int ClipLine(vec3_t *v1,vec3_t *v2,plane_t *p);

#endif

