#ifndef TEXDEF_H
#define TEXDEF_H

int InitTexdef(texdef_t *t);
struct brush_normal_align_s;
void InitTexAlign(struct brush_normal_align_s *t);

/* For normal brushes, inits both alignment and texdef. */
struct face_s;
int InitFace(struct face_s *f);

#endif

