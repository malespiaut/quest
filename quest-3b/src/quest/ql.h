#ifndef QL_H
#define QL_H

#include "qatom.h"

struct qatom_s QL_Eval(struct qatom_s a);

void QL_Load(const char *filename);

void QL_LoadConfig(const char *name);

void QL_UnloadAll(void);

void QL_Init(void);

#endif

