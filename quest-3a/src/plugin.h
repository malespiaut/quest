#ifndef PLUGIN_H
#define PLUGIN_H


typedef struct
{
   void (*init)(void);
   const char *name;
   const char *desc;
/* used internally */
   int active;
} plugin_t;


void Plugin_Register(plugin_t *p);

plugin_t *Plugin_Lookup(const char *name);

void Plugin_Activate(const char *name);


void Plugin_Init(void);

#endif

