#ifndef QL_H
#define QL_H

#include "qatom.h"

struct config_s;
extern struct config_s *config_quest,*config_fe;


struct qatom_s QL_Eval(struct qatom_s a);

void QL_Load(const char *filename);

void QL_LoadConfig(const char *name);

void QL_UnloadAll(void);

void QL_Init(void);
void QL_DidLoad(const char *fe_name);

void QL_SaveConfig(void);

#endif

