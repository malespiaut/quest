#ifndef GAME_H
#define GAME_H

/* returns 0 on failure */
int G_LoadMap(const char *fname);
int G_SaveMap(const char *fname);

struct texdef_s;
int G_Texdef_Init(struct texdef_s *t);
void G_Texdef_Free(struct texdef_s *t);
int G_Texdef_Copy(struct texdef_s *dst,const struct texdef_s *src);

#endif

