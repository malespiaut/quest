#ifndef FE__RENDER_H
#define FE__RENDER_H


/* TODO: this and fe/render.h sortof overlap */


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


#define R_UPDATE_SEL     1  /* selection  */
#define R_UPDATE_CURRENT 2  /* current viewport */
#define R_UPDATE_ALL     4  /* all viewports */
void S_R_SetUpdate(unsigned int flags);

void S_R_HandleUpdate(void); /* TODO: bring into generic *Update function? */

void S_R_Map_Free(void);

#endif

