#ifndef TEXCAT_H
#define TEXCAT_H

typedef struct
{
	char *name;
	int flags;
#define TC_DONT_FREE_NAMES   1
	int num_names;
	char **names;
} tex_category_t;

extern int num_tex_category;
extern tex_category_t **tex_category;


void TC_Reset(void);


void TC_Filter(int group_num,int numt,const char **names,int size,unsigned char *keep);


tex_category_t *TC_New(const char *name,int flags);
void TC_AddName(tex_category_t *tc,char *name);

#endif

