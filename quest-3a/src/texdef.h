#ifndef TEXDEF_H
#define TEXDEF_H

int SetTexture(texdef_t *t,const char *tname);
int InitTexdef(texdef_t *t);

struct brush_normal_align_s;
void InitTexAlign(struct brush_normal_align_s *t);

/* For normal brushes, inits both alignment and texdef. */
struct face_s;
int InitFace(struct face_s *f);


void SetTextureSel(sel_t *s,const char *tname);

void Texdef_MoveSel(sel_t *s,int dir);
void Texdef_ScaleSel(sel_t *s,int dir);

#endif

