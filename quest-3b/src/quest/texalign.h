#ifndef TEXALIGN_H
#define TEXALIGN_H

int TextureAxisFromPlane(vec3_t pnorm,vec3_t *norm,vec3_t *xv,vec3_t *yv);
struct brush_normal_align_s;
void MakeVectors(scalar_t vecs[2][3],struct brush_normal_align_s *t);

/* Allocates and calculates the texv field of a face */
void CalcTexv(struct brush_s *b,int facenum);

#endif

