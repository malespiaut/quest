#ifndef QSYMBOL_H
#define QSYMBOL_H

#include "qatom.h"

typedef struct config_var_s
{
	struct config_s *cfg;
	qatom_t vdefault;
	const char *description;
	int symbol;

	/* For global cvar:s whose values should be saved with a normal
	configuration */
	int fake_cfg;

/* For easy reference */
	char *s;
	int i;
	float f;
} config_var_t;

typedef struct
{
	int lchild,rchild,next; /* used internally */
	qatom_t *a;
	struct config_var_s *cv;
	char name[0];
} ql_symbol_t;

extern int ql_symbols_size;

int QL_SymbolDef(const char *name);
const char *QL_SymbolName(int s);
ql_symbol_t *QL_Symbol(int s);

struct func_s;
void QL_SymbolSetFunc(int s,struct func_s *f);
void QL_SymbolSet(int symbol,qatom_t value);

void QL_SymbolBalance(void);

void QL_SymbolCVar(struct config_s *cfg,int symbol,qatom_t vdefault,const char *desc);
void QL_SymbolCVarUndef(int symbol);

#endif

