#ifndef S_TEXTURE_H
#define S_TEXTURE_H


typedef struct
{
   char name[MAX_TEXTURE_NAME];
   int width,height;
   int cached;
   void *g; /* When freeing textures, this is Q_free:d if it's not NULL */
} texture_t;


extern int S_tex_use_cache;


texture_t *S_T_Load(const char *name);
texture_t *S_T_LoadSize(const char *name);

int S_T_Cache(const char *name);
int S_T_Uncache(const char *name);


void S_T_Init(int cache,void (*df)(void *tex,texture_t *t));
void S_T_Clear(void);

void S_T_ClearCache(void);

void S_T_SetPalette(unsigned char *pal);

int S_T_AddTexture(const char *name,int width,int height,void *g);

/* If pal is NULL, use default palette. g is private data for the game. */
int S_T_AddTexture8(const char *name,int width,int height,unsigned char *data,unsigned char *pal,void *g);
int S_T_AddTexture24(const char *name,int width,int height,unsigned char *data,void *g);

int S_T_AddData8(void *tex,int width,int height,unsigned char *data,unsigned char *pal);
int S_T_AddData24(void *tex,int width,int height,unsigned char *data);

#endif

