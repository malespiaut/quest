#ifndef EDSEL_H
#define EDSEL_H

vsel_t *FindSelVert(struct brush_s *b,int num);
fsel_t *FindSelFace(struct brush_s *b,int num);
bsel_t *FindSelBrush(struct brush_s *b);
esel_t *FindSelEnt(entity_t *e);

void AddSelVert(struct brush_s *b,int num);
void AddSelFace(struct brush_s *b,int num);
void AddSelBrush(struct brush_s *b);
void AddSelEnt(entity_t *e);

void RemoveSelVert(vsel_t *vs);
void RemoveSelFace(fsel_t *fs);
void RemoveSelBrush(bsel_t *bs);
void RemoveSelEnt(esel_t *es);

void ClearSelVerts(void);
void ClearSelFaces(void);
void ClearSelBrushes(void);
void ClearSelEnts(void);

void ClearSelAll(void);

#endif

