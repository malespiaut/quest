#ifndef QL_CONFIG_H
#define QL_CONFIG_H


typedef struct
{
	int symbol;
	qatom_t value;
} cvar_save_t;

typedef struct config_s
{
	const char *name;
	qatom_t attributes;
	qatom_t init;
	int active;
	cvar_save_t *cvs;
	int num_cvs;
	int did_load; /* 1 if the configuration has ever been loaded */
} config_t;

extern config_t **configs;
extern int num_configs;

extern config_t *config_quest,*config_fe;
extern config_t *config_fe_ui;

#endif

