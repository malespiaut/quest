#ifndef Q3_JPG_H
#define Q3_JPG_H

#if 0
#define COUNT_TEXEL
void count_texel(int x,int y);
#endif

extern struct config_var_s
   *cv_quake3_scale_above,
   *cv_quake3_scale_below;
   
void quake3_load_jpg(const char *name,void *tex,const texture_t *t);
void quake3_load_jpg_size(const char *name,void *tex,const texture_t *t);

#endif

