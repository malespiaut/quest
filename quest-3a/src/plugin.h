#ifndef PLUGIN_H
#define PLUGIN_H


typedef struct plugin_s
{
   struct
   {
      void (*init)(void);
      void (*done)(void);
   } f;
   struct
   {
      const char *name;
      const char *desc;
   } s;
/* used internally */
   int active;
} plugin_t;


void Plugin_Register(plugin_t *p);

plugin_t *Plugin_Lookup(const char *name);

void Plugin_Activate(plugin_t *p);
void Plugin_Deactivate(plugin_t *p);


void Plugin_Init(void);


#define PLUGIN_HEAD \
   static void Init(void);
   
#define PLUGIN_FOOT \
   static void Register(void) __attribute__ ((constructor)); \
   static void Register(void) \
   { \
      Plugin_Register(&plugin); \
   }

#define PLUGIN_FOOT_CMDS \
   static void Init(void) \
   { \
      Cmd_Register(&plugin,cmds,sizeof(cmds)); \
   } \
   PLUGIN_FOOT


#endif

