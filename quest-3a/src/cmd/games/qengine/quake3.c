#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>

#include "defines.h"
#include "types.h"


#include "qmap.h"

#include "s_texture.h"
#include "q3_jpg.h"
#include "game_reg.h"

#include "config.h"
#include "map.h"
#include "memory.h"
#include "s_dir.h"
#include "s_error.h"
#include "s_message.h"
#include "s_types.h"
#include "texcat.h"
#include "token.h"


/*
Total texels:
54330809 : 192
  207mb  276mb
  155mb  207mb
  103mb  138mb

10559784 : 160
   40mb   53mb
   30mb   40mb
   20mb   26mb

 9905081 : 128
          50mb

 3455180 :  96
   13mb   17mb
    9mb   13mb
    6mb    8mb
*/


static config_var_t
   *cv_texture_path,
   *cv_shader_path,
   *cv_entity_path;
   

typedef struct G_texdef_s
{
   unsigned int contents,flags,value;
} G_q3_texdef_t;


static int QT_Init(texdef_t *t)
{
   if (!t->g)
   {
      t->g=Q_malloc(sizeof(G_q3_texdef_t));
      if (!t->g) return 0;
   }
   memset(t->g,0,sizeof(G_q3_texdef_t));
   return 1;
}

static void QT_Free(texdef_t *t)
{
   if (t->g)
   {
      Q_free(t->g);
      t->g=NULL;
   }
}

static int QT_Copy(texdef_t *dst,const texdef_t *src)
{
   if (!src->g) return 1;
   if (!dst->g)
   {
      dst->g=Q_malloc(sizeof(G_q3_texdef_t));
      if (!dst->g) return 0;
   }
   *(dst->g)=*(src->g);
   return 1;
}


static int Q3_LoadTexInfo(texdef_t *t)
{
   if (!t->g)
   {
      t->g=Q_malloc(sizeof(G_q3_texdef_t));
      if (!t->g) return ERROR_NOMEM;
   }
   memset(t->g,0,sizeof(G_q3_texdef_t));

   if (TokenAvailable(0))
   {
      GETTOKEN(0,TOKEN_NUMBER);
      t->g->contents=atoi(token);

      GETTOKEN(0,TOKEN_NUMBER);
      t->g->flags=atoi(token);

      GETTOKEN(0,TOKEN_NUMBER);
      t->g->value=atoi(token);
   }

   return ERROR_NO;
}

static void Q3_SaveTexInfo(texdef_t *tex,FILE *fp)
{
   if (tex->g->contents ||
       tex->g->flags ||
       tex->g->value)
   {
      fprintf(fp," %i %i %i",
         tex->g->contents,
         tex->g->flags,
         tex->g->value);
   }
}

static game_reg_t G_Quake3=
{
   "Quake 3",
   {
      QMap_Load,
      QMap_Save
   },
   {
      QT_Init,
      QT_Free,
      QT_Copy
   },
};


#if TODO
static void Q3_ModifyFlags(void)
{
static const char *q3_contents[32]=
{
NULL           ,NULL           ,NULL           ,NULL           ,// 00000001
NULL           ,NULL           ,NULL           ,NULL           ,// 00000010
NULL           ,NULL           ,NULL           ,NULL           ,// 00000100
NULL           ,NULL           ,NULL           ,NULL           ,// 00001000
NULL           ,NULL           ,NULL           ,NULL           ,// 00010000
NULL           ,NULL           ,NULL           ,NULL           ,// 00100000
NULL           ,NULL           ,NULL           ,"Detail"       ,// 01000000
NULL           ,NULL           ,NULL           ,NULL           ,// 10000000
};
static const char *q3_flags[32]=
{
NULL           ,NULL           ,NULL           ,NULL           ,// 00000001
NULL           ,NULL           ,NULL           ,NULL           ,// 00000010
NULL           ,NULL           ,NULL           ,NULL           ,// 00000100
NULL           ,NULL           ,NULL           ,NULL           ,// 00001000
NULL           ,NULL           ,NULL           ,NULL           ,// 00010000
NULL           ,NULL           ,NULL           ,NULL           ,// 00100000
NULL           ,NULL           ,NULL           ,NULL           ,// 01000000
NULL           ,NULL           ,NULL           ,NULL           ,// 10000000
};

   Quake2Flags_ModifyFlags(q3_contents,q3_flags);
}
#endif

#if TODO
static int Q3_TexSort(const char *t1,const char *t2)
{
   return strcmp(t1,t2);
}


static int er,eg,eb;

static int Dith(int r,int g,int b)
{
   int best;
//   unsigned char *c;

   r+=er;
   g+=eg;
   b+=eb;

   if (r<0) r=0;
   if (g<0) g=0;
   if (b<0) b=0;
   if (r>63) r=63;
   if (g>63) g=63;
   if (b>63) b=63;

   best=((r>>3)<<2)+
        ((g>>3)<<5)+
        ((b>>4)<<0);

//   c=&texture_pal[best*3];
//   er=r-c[0];
//   eg=g-c[1];
//   eb=b-c[2];

   er=r&7;
   eg=g&7;
   eb=b&15;

   return best;
}
#endif


#if 0
static void AddTName(char *name,int nl,int ofs)
{
   tex_name_t *t;
   int i;

   for (i=0;i<n_tnames;i++)
   {
      if (!strcmp(tnames[i].filename,name))
         return;
   }

   tnames=Q_realloc(tnames,sizeof(tex_name_t)*(n_tnames+1));
   if (!tnames)
      Abort("Q3_Init","Out of memory!");
   t=&tnames[n_tnames];
   memset(t,0,sizeof(tex_name_t));
   n_tnames++;

   strcpy(t->filename,name);
   strcpy(t->name,&name[strlen("textures/")]);
   t->name[strlen(t->name)-4]=0;
//   printf("t->name='%s' t->filename='%s'\n",t->name,t->filename);
   
   t->location=nl;
   t->ofs=ofs;
}


/*
This array will contain one entry for each actual .tga and .jpg file.
The tnames structure the rest of the code will use has entries for
shaders instead. They will also have pointers to this array so this
code knows where to find the actual texture.
*/
static tex_name_t *real_tn;
static int n_real_tn;


/* Used internally to keep track of shader information (not yet, though). */


static int Q3_TexBSPFlags(texdef_t *t)
{
   int i;
   tex_name_t *tn;
   q3_tn_int_t *sh;
   
   for (i=n_tnames,tn=tnames;i;i--,tn++)
      if (!stricmp(t->name,tn->name))
         break;

   if (!i) return 0;
   if (!tn->x) return 0;
   sh=(q3_tn_int_t *)tn->x;

   if (sh->flags&SHADER_SKY)       return TEX_FULLBRIGHT;

   i=0;
   if (sh->flags&SHADER_NODRAW)    i|=TEX_NODRAW;
   if (sh->flags&
       (SHADER_WATER|SHADER_SLIME|SHADER_LAVA|SHADER_FOG
       |SHADER_NOTSOLID|SHADER_TRANS)
      )
      i|=TEX_FULLBRIGHT|TEX_NONSOLID;

   return i;
}

static void Q3_TextureDesc(char *dest,const texture_t *t)
{
   int i;
   tex_name_t *tn;
   q3_tn_int_t *sh;
   
   for (i=n_tnames,tn=tnames;i;i--,tn++)
      if (!stricmp(t->name,tn->name))
         break;
   if (!tn)
   {
      sprintf(dest,"unknown");
      return;
   }
   if (!tn->x)
   {
      sprintf(dest,"raw image");
      return;
   }
   sh=(q3_tn_int_t *)tn->x;

   i=sprintf(dest,"shader ");
   
   if (sh->light)
      i+=sprintf(&dest[i],"light=%i ",sh->light);
   if (sh->flags&SHADER_SKY)
      i+=sprintf(&dest[i],"sky ");
   if (sh->flags&SHADER_WATER)
      i+=sprintf(&dest[i],"water ");
   if (sh->flags&SHADER_LAVA)
      i+=sprintf(&dest[i],"lava ");
   if (sh->flags&SHADER_SLIME)
      i+=sprintf(&dest[i],"slime ");
   if (sh->flags&SHADER_FOG)
      i+=sprintf(&dest[i],"fog ");
   if (sh->flags&SHADER_TRANS)
      i+=sprintf(&dest[i],"trans ");
   if (sh->flags&SHADER_NODRAW)
      i+=sprintf(&dest[i],"nodraw ");
   if (sh->flags&SHADER_NOTSOLID)
      i+=sprintf(&dest[i],"notsolid ");

   if (dest[0])
      dest[strlen(dest)-1]=0;
}
#endif


typedef struct
{
   s_u8 id_len  __attribute__ ((packed));
   s_u8 cm_type  __attribute__ ((packed));
   s_u8 image_type  __attribute__ ((packed));

   s_u16 cm_start  __attribute__ ((packed));
   s_u16 cm_len  __attribute__ ((packed));
   s_u8 cm_size  __attribute__ ((packed));

   s_u16 org_x  __attribute__ ((packed));
   s_u16 org_y  __attribute__ ((packed));
   s_u16 width  __attribute__ ((packed));
   s_u16 height  __attribute__ ((packed));
   s_u8 bpp  __attribute__ ((packed));

   s_u8 flags  __attribute__ ((packed));
} tga_header_t __attribute__ ((packed));

static void load_tex_tga(const char *name,void *tex,texture_t *t)
{ /* TODO: scaling could be optimized */
   FILE *f;
   int baseofs;
   unsigned char *data,*d;

   int sx,sy;
   int dsx,dsy;
   int scale;

   int i,j,k;
   int x,y;
   int c[3];
   
   tga_header_t h;


   f=fopen(name,"rb");
   if (!f)
   {
      S_NewMessage("quake3.load_tga: Can't open '%s'!",name);
      return;
   }

   baseofs=0;

   fseek(f,baseofs,SEEK_SET);
   fread(&h,1,sizeof(tga_header_t),f);

   sx=h.width;
   sy=h.height;

   dsx=sx;
   dsy=sy;

   scale=0;
   if (dsx>32 && dsy>32) dsx/=2,dsy/=2,scale++;
   while (scale<3 && (dsx>127 || dsy>127))
      dsx/=2,dsy/=2,scale++;

#ifdef COUNT_TEXEL
   count_texel(dsx,dsy);
   fclose(f);
   return;
#endif

   fseek(f,baseofs+sizeof(tga_header_t)+h.id_len,SEEK_SET);

   data=Q_malloc(dsx*dsy*3);
   if (!data)
   {
      fclose(f);
      S_NewMessage("quake3.load_tga: Out of memory, can't load '%s'!",name);
      return;
   }
   memset(data,0,dsx*dsy*3);

   switch (h.image_type)
   {
   case 2:
      if (h.bpp!=32 && h.bpp!=24)
      {
         Q_free(data);
         fclose(f);
         S_NewMessage("quake3.load_tga: Unsupported .tga: type=%i and bpp=%i",h.image_type,h.bpp);
         return;
      }
   
      for (i=0;i<h.width*h.height;i++)
      {
         y=i/h.width;
         x=i-y*h.width;
         y=h.height-y-1;

         x>>=scale;
         y>>=scale;

         c[2]=fgetc(f);
         c[1]=fgetc(f);
         c[0]=fgetc(f);
         
         if (h.bpp==32)
            fgetc(f);

         if (x<0 || x>=dsx || y<0 || y>=dsy)
            continue;
         
         d=&data[3* (x+ dsx*y ) ];

         *d++ +=c[0]>>(2*scale);
         *d++ +=c[1]>>(2*scale);
         *d++ +=c[2]>>(2*scale);
      }
      break;

   case 10:
      if (h.bpp!=32 && h.bpp!=24)
      {
         Q_free(data);
         fclose(f);
         S_NewMessage("quake3.load_tga: Unsupported .tga: type=%i and bpp=%i",h.image_type,h.bpp);
         return;
      }
      
      for (i=0;i<h.width*h.height;)
      {
         j=((k=fgetc(f))&127)+1;
         if (k&128)
         {
            c[2]=fgetc(f)>>(2*scale);
            c[1]=fgetc(f)>>(2*scale);
            c[0]=fgetc(f)>>(2*scale);
            if (h.bpp==32)
               fgetc(f);
               
            while (j--)
            {
               y=i/h.width;
               x=i-y*h.width;
               y=h.height-y-1;
      
               x>>=scale;
               y>>=scale;

               i++;
               
               if (x<0 || x>=dsx || y<0 || y>=dsy)
                  continue;
               
               d=&data[3* (x+ dsx*y ) ];
               
               *d++ +=c[0];
               *d++ +=c[1];
               *d++ +=c[2];
            }
         }
         else
         {
            while (j--)
            {
               c[2]=fgetc(f)>>(2*scale);
               c[1]=fgetc(f)>>(2*scale);
               c[0]=fgetc(f)>>(2*scale);
               if (h.bpp==32)
                  fgetc(f);

               y=i/h.width;
               x=i-y*h.width;
               y=h.height-y-1;
      
               x>>=scale;
               y>>=scale;

               i++;
               if (x<0 || x>=dsx || y<0 || y>=dsy)
                  continue;
               d=&data[3* (x+ dsx*y ) ];
               
               *d++ +=c[0];
               *d++ +=c[1];
               *d++ +=c[2];
            }
         }
      }
      break;

   default:
      Q_free(data);
      fclose(f);
      S_NewMessage("quake3.load_tga: Unsupported .tga: type=%i and bpp=%i",h.image_type,h.bpp);
      return;
   }

   S_T_AddData24(tex,sx,sy,dsx,dsy,data);

   Q_free(data);
   fclose(f);
}

#if 0
static int Q3_LoadTexture(tex_name_t *tn)
{
   tex_name_t *real;
   texture_t *t;
   
   
   if (tn->location==-1)
   {
//      HandleError("Q3_LoadTexture","Can't find .tga file for shader '%s'!",tn->name);
      return 0;
   }

   real=&real_tn[tn->location];
   if (real->tex)
   {
      tn->tex=Q_malloc(sizeof(texture_t));
      if (!tn->tex)
      {
         HandleError("Q3_LoadTexture","Out of memory!");
         return 0;
      }
      *(tn->tex)=*(real->tex);
      strcpy(tn->tex->name,tn->name);
      return 1;
   }

   if (!stricmp(&real->filename[strlen(real->filename)-4],".jpg"))
      t=Q3_LoadJPG(real,tn);
   else
      t=Q3_LoadTGA(real,tn);

   if (!t)
      return 0;

//   fprintf(stderr,"Loaded %s  %ix%i  %ix%i\n",t->name,t->rsx,t->rsy,t->dsx,t->dsy);

   tn->tex=real->tex=t;

   return 1;
}


static void AddShader(char *name,int ref,q3_tn_int_t *sh)
{
   tex_name_t *t;
   int i;

   strlwr(name);
   for (i=0;i<n_tnames;i++)
   {
      if (!stricmp(tnames[i].name,name))
         return;
   }

   tnames=Q_realloc(tnames,sizeof(tex_name_t)*(n_tnames+1));
   if (!tnames)
      Abort("Q3_AddShader","Out of memory!");
   t=&tnames[n_tnames];
   memset(t,0,sizeof(tex_name_t));
   n_tnames++;

   strcpy(t->name,name);
   t->ofs=-1;
   t->location=ref;

   if (sh)
   {
      t->x=Q_malloc(sizeof(q3_tn_int_t));
      if (!t->x)
         Abort("Q3_AddShader","Out of memory!");
      memcpy(t->x,sh,sizeof(q3_tn_int_t));
   }
}


static int LookupImage(const char *iname)
{
   const char *in;
   int len;
   int i;
   tex_name_t *r;

   if (strncmp(iname,"textures/",9))
      return -1;

   in=iname+9;
   len=strlen(in);
   if (!stricmp(&in[len-4],".tga"))
      len-=4;

   for (i=0,r=real_tn;i<n_real_tn;i++,r++)
      if (!r->name[len] && !strnicmp(r->name,in,len))
         return i;

   return -1;
}


static void MakeShaders(void)
{
   int i,j;
   int old_num;
   tex_name_t *rt;

   old_num=n_tnames;
   for (i=0,rt=real_tn;i<n_real_tn;i++,rt++)
   {
      for (j=0;j<old_num;j++)
      {
         if (!stricmp(tnames[j].name,rt->name))
            break;
      }
      if (j<old_num)
         continue;

      AddShader(rt->name,rt-real_tn,NULL);
   }
}
#endif


#if TODO
static int Q3_GetTexCat(char *name)
{
   char *c;
   int i,j;
   category_t *t;

   c=strchr(name,'/');
   if (!c) return -1;
   j=c-name+1;

   for (i=0,t=tcategories;i<n_tcategories;i++,t++)
   {
      if (!strnicmp(&t->name[2],name,j)) return i;
   }

   HandleError("Q3_GetTexCat","!!c but can't find category");
   return -1;
}
#endif


static char base_tex_dir[MAX_PATH];

typedef struct
{
   char name[MAX_PATH];
   int type; /* 0 if .tga, 1 if .jpg */
   int used;
} tex_file_t;

static tex_file_t *tex_files;
static int num_tex_files;


typedef struct
{
   int real; /* 0 if not a shader */
   int disp_file;
   int light; /* 0 if no light */
   int flags;
#define SHADER_SKY         1
#define SHADER_LAVA        2
#define SHADER_WATER       4
#define SHADER_SLIME       8
#define SHADER_TRANS      16
#define SHADER_NODRAW     32
#define SHADER_NOTSOLID   64
#define SHADER_FOG       128
} shader_t;


static void load_tex(void *tex,texture_t *t)
{
   shader_t *s;
   tex_file_t *tf;
   char name[MAX_PATH];
   
   s=t->g;
   tf=&tex_files[s->disp_file];
   strcpy(name,base_tex_dir);
   strcat(name,tf->name);
   switch (tf->type)
   {
   case 0:
      strcat(name,".tga");
      load_tex_tga(name,tex,t);
      break;
   case 1:
      strcat(name,".jpg");
      quake3_load_jpg(name,tex,t);
      break;
   default:
      S_NewMessage("Can't load '%s'!",t->name);
      break;
   }
}


static int tex_file_cmp(const void *v1,const void *v2)
{
   const tex_file_t *t1=v1;
   const tex_file_t *t2=v2;
   return stricmp(t1->name,t2->name);
}

static void AddTexFile(const char *name,int type)
{
   tex_file_t *t;

   t=Q_realloc(tex_files,sizeof(tex_file_t)*(num_tex_files+1));
   if (!t)
   {
      S_Error("games.quake3","Out of memory!");
      return;
   }
   tex_files=t;
   t=&tex_files[num_tex_files++];
   strcpy(t->name,&name[strlen(base_tex_dir)]);
   t->name[strlen(t->name)-4]=0;
   t->type=type;
   t->used=0;
}

static void AddDir_r(const char *dirname)
{
   struct S_directory_s *dir;
   S_filedir_t f;
   char buf[MAX_PATH];

   strcpy(buf,dirname);
   strcat(buf,"*");
   dir=S_Dir_Open(buf,FILE_DIREC);
   if (!dir)
   {
      S_NewMessage("games.quake3: Can't open directory '%s'!",dirname);
      return;
   }
   while (S_Dir_Read(dir,&f))
   {
      if (f.name[0]=='.') continue;
      strcpy(buf,dirname);
      strcat(buf,f.name);
      strcat(buf,"/");
      AddDir_r(buf);
   }
   S_Dir_Close(dir);
   
   strcpy(buf,dirname);
   strcat(buf,"*.jpg");
   dir=S_Dir_Open(buf,FILE_NORMAL);
   if (!dir)
   {
      S_NewMessage("games.quake3: Can't open directory '%s'!",dirname);
      return;
   }
   while (S_Dir_Read(dir,&f))
   {
      strcpy(buf,dirname);
      strcat(buf,f.name);
      AddTexFile(buf,1);
   }
   S_Dir_Close(dir);

   strcpy(buf,dirname);
   strcat(buf,"*.tga");
   dir=S_Dir_Open(buf,FILE_NORMAL);
   if (!dir)
   {
      S_NewMessage("games.quake3: Can't open directory '%s'!",dirname);
      return;
   }
   while (S_Dir_Read(dir,&f))
   {
      strcpy(buf,dirname);
      strcat(buf,f.name);
      AddTexFile(buf,0);
   }
   S_Dir_Close(dir);
}


static int LookupFile(char *name)
{
   char *n;
   int i;

   if (strncmp(name,"textures/",9)) return -1;
   n=&name[9];
   if (!strncmp(&n[strlen(n)-4],".jpg",4) || !strncmp(&n[strlen(n)-4],".tga",4))
      n[strlen(n)-4]=0;
   for (i=0;i<num_tex_files;i++)
   {
      if (!stricmp(tex_files[i].name,n))
      {
         tex_files[i].used++;
         return i;
      }
   }
   return -1;
}


static void LoadShaderFile(const char *fname)
{
   char name[256];
   int brace_level;
   int i;

   int disp_file;
   int disp_i;

   shader_t sh;
   shader_t *shader;
   

   if (!TokenFile(fname,TOKEN_C|TOKEN_ALLNAME,NULL))
   {
      S_Error("games.quake3.load_shader","Can't open '%s'!",fname);
      return;
   }

   while (TokenGet(1,-1))
   {
      disp_file=disp_i=-1;
      
      strcpy(name,token);
      i=LookupFile(token);
      if (i!=-1)
      {
         disp_i=1;
         disp_file=i;
      }

      TokenGet(1,-1);
      if (strcmp(token,"{"))
      {
         S_Error("games.quake3.load_shader","In '%s' line %i: Expected '{', got '%s'!",
            fname,token_linenum,
            token);
         TokenDone();
         return;
      }

      brace_level=1;
      memset(&sh,0,sizeof(sh));
      do
      {
         TokenGet(1,-1);
         if (!strcmp(token,"{"))
            brace_level++;
         else
         if (!strcmp(token,"}"))
            brace_level--;

/* general shader information */
         else
         if (!strcmp(token,"surfaceparm"))
         {
            TokenGet(1,-1);
            if (!strcmp(token,"fog"))
               sh.flags|=SHADER_FOG;
            else
            if (!strcmp(token,"nodraw"))
               sh.flags|=SHADER_NODRAW;
            else
            if (!strcmp(token,"nonsolid"))
               sh.flags|=SHADER_NOTSOLID;
            else
            if (!strcmp(token,"trans"))
               sh.flags|=SHADER_TRANS;
               
            else
            if (!strcmp(token,"lava"))
               sh.flags|=SHADER_LAVA;
            else
            if (!strcmp(token,"slime"))
               sh.flags|=SHADER_SLIME;
            else
            if (!strcmp(token,"water"))
               sh.flags|=SHADER_WATER;
            else
            if (!strcmp(token,"sky"))
               sh.flags|=SHADER_SKY;
         }
         else
         if (!strcmp(token,"q3map_surfacelight"))
         {
            TokenGet(1,-1);
            sh.light=atof(token);
         }

         else
         if (!strcmp(token,"qer_editorimage"))
         {
            TokenGet(1,-1);
            i=LookupFile(token);
            if (i!=-1 && disp_i<2)
            {
               disp_i=2;
               disp_file=i;
            }
         }

         else
         if (!strcmp(token,"map"))
         {
            TokenGet(1,-1);
            if (token[0]!='$')
            {
               i=LookupFile(token);
               if (i!=-1 && disp_i<0)
               {
                  disp_i=0;
                  disp_file=i;
               }
            }
         }

         else
         {
            while (TokenAvailable(0))
               TokenGet(0,TOKEN_ALLNAME);
         }
            
      } while (brace_level);

      if (disp_file==-1)
         continue;

      sh.disp_file=disp_file;
      tex_files[disp_file].used+=100;
      
      sh.real=1;

      shader=Q_malloc(sizeof(shader_t));
      if (!shader)
      {
         S_Error("games.quake3.load_shader","Out of memory!");
         TokenDone();
         return;
      }
      *shader=sh;

      if (!strnicmp(name,"textures/",9))
         S_T_AddTexture(&name[9],-1,-1,shader);
      else
         S_T_AddTexture(name,-1,-1,shader);
   }

   TokenDone();
}

static void LoadShaders(void)
{
   struct S_directory_s *d;
   S_filedir_t f;
   char name[256];
   int len;

   len=strrchr(cv_shader_path->s,'/')-cv_shader_path->s+1;
   strcpy(name,cv_shader_path->s);
   
   d=S_Dir_Open(cv_shader_path->s,FILE_NORMAL);
   if (!d)
   {
      S_NewMessage("games.quake3: Can't find .shader files!");
      return;
   }

   while (S_Dir_Read(d,&f))
   {
      strcpy(&name[len],f.name);
      LoadShaderFile(name);
   }

   S_Dir_Close(d);
}


#ifdef COUNT_TEXEL
static int total_texel;
void count_texel(int x,int y)
{
   total_texel+=x*y;
}
#endif


#include "plugin.h"

PLUGIN_HEAD

static int Done(void);

static plugin_t plugin=
{{Init,Done},{"games/quake3","Game plugin for Quake 3 and games/mods based on it."}};

static int Init(void)
{
   printf("quake3.Init()\n");
   
   cv_texture_path=Cfg_DefVar("quake3.texture_path","/mnt/msdos_c/quake3/quest/textures/","Texture path.");
   cv_shader_path=Cfg_DefVar("quake3.shader_path","/mnt/msdos_c/quake3/quest/scripts/*.shader","Texture path.");
   cv_entity_path=Cfg_DefVar("quake3.entity_path","games/quake3/es/*","Path to the entity set.");

   if (!Map_Close("Change game"))
      return 0;
   Map_Unload();

   if (!G_Load(&G_Quake3))
   {
      S_Error("games/quake3","Can't load, another game is already loaded!");
      return 0;
   }

   QMap_Init();

   qmap_loadtexinfo=Q3_LoadTexInfo;
   qmap_savetexinfo=Q3_SaveTexInfo;

   printf("Find textures\n");
   strcpy(base_tex_dir,cv_texture_path->s);
   AddDir_r(base_tex_dir);
   qsort(tex_files,num_tex_files,sizeof(tex_file_t),tex_file_cmp);

   S_T_Init(1,load_tex);

   printf("Load shaders\n");
   LoadShaders();

   printf("Creating shaders\n");
   {
      int i;
      shader_t *sh;
      
      for (i=0;i<num_tex_files;i++)
      {
      /* TODO: filter away uninteresting raw images here someway */
         if (S_T_LoadCheck(tex_files[i].name))
            continue;
         if (!strncmp(&tex_files[i].name[strlen(tex_files[i].name)-5],"blend",5))
            continue;
      
         sh=Q_malloc(sizeof(shader_t));
         if (!sh) S_Abort("games.quake3","Out of memory!");
         memset(sh,0,sizeof(shader_t));
         sh->real=0;
         sh->disp_file=i;
         S_T_AddTexture(tex_files[i].name,-1,-1,sh);
      }
   }

   TC_Init();
   TC_Load("games/quake3/texcat.txt");

#if TODO
   tcategories=NULL;
   n_tcategories=0;
   {
      int i,j,k;
      tex_name_t *t;
      category_t *ct;
      char *c;

      for (i=0,t=tnames;i<n_tnames;i++,t++)
      {
         c=strchr(t->name,'/');
         if (!c) continue;
         k=c - t->name +1;
         for (j=0,ct=tcategories;j<n_tcategories;j++,ct++)
            if (!strnicmp(&ct->name[2],t->name,k)) break;
         if (j<n_tcategories) continue;
         tcategories=Q_realloc(tcategories,sizeof(category_t)*(j+1));
         if (!tcategories) Abort("Q3_Init","Out of memory!");
         ct=&tcategories[j++];
         strcpy(ct->name,"- ");
         strcat(ct->name,t->name);
         *(strchr(ct->name,'/')+1)=0;
         n_tcategories++;
      }
   }
#endif
   return 1;
}

static int Done(void)
{
   if (!Map_Close("Unload Quake 3"))
      return 0;
   Map_Unload();
   G_Unload();
   S_T_Clear();
   TC_Done();
   Map_New();
   return 1;
}

PLUGIN_FOOT

