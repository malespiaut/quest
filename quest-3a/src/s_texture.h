#ifndef S_TEXTURE_H
#define S_TEXTURE_H


typedef struct
{
   char name[MAX_TEXTURE_NAME];
   int width,height;
   void *g;
} texture_t;


texture_t *S_T_Load(const char *name);


void S_T_Init(int cache);
void S_T_Clear(void);

void S_T_SetPalette(unsigned char *pal);

/* If pal is NULL, use default palette. g is private data for the game. */
int S_T_AddTexture8(const char *name,int width,int height,unsigned char *data,unsigned char *pal,void *g);
int S_T_AddTexture24(const char *name,int width,int height,unsigned char *data,void *g);

#endif

