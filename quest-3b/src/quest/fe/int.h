#ifndef FE__INT_H
#define FE__INT_H


typedef struct
{
   int type;
   int key;
   int dx,dy;
   vec3_t mp;
} s_event_t;

#define S_I_CLICK    1
#define S_I_KEY      2
#define S_I_MOTION   4
#define S_I_RELEASE  8
void S_I_Setup(s_event_t *e,int flags,const char *msg);
void S_I_Wait(s_event_t *e);
void S_I_Done(void);


int S_I_SelectionWindow(vec3_t *min,vec3_t *max);

int S_I_GetSelection(const char *msg);

#endif

