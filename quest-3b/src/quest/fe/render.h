#ifndef FE__RENDER_H
#define FE__RENDER_H


extern int /* TODO */
	S_R_size_brush,
	S_R_size_face,
	S_R_size_entity;

void S_R_EntityUpdate(entity_t *e);
void S_R_EntityFree(entity_t *e);

void S_R_BrushUpdate(struct brush_s *b);
void S_R_BrushFree(struct brush_s *b);

struct face_s;
void S_R_FaceUpdate(struct face_s *f);
void S_R_FaceFree(struct face_s *f);


/* Called by the functions in edsel.c when the selection has changed. */
void S_R_SelUpdate(void);

void S_R_Map_Free(void);

#endif

