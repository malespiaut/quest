#ifndef CONFIG_H
#define CONFIG_H

#include "qsymbol.h"

/* Define the variable, give it the value 'value' if it doesn't already
exist. */
config_var_t *Cfg_DefVar(struct config_s *cfg,
	const char *name,const char *value,const char *desc);

config_var_t *Cfg_FindVar(const char *name);

void Cfg_SetInt(config_var_t *c,int i);
void Cfg_SetFloat(config_var_t *c,float f);
void Cfg_SetStr(config_var_t *c,const char *str);

#endif

