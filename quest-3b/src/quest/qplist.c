#include <stdio.h>

#include "defines.h"
#include "types.h"

#include "qplist.h"

#include "error.h"
#include "qatom.h"
#include "qsymbol.h"

const char *QPL_GetString(qatom_t *list,const char *name)
{
	int s=QL_SymbolDef(name);
	int i;
	qatom_t *e;
	if (!QAT_ISLIST(list->type))
		return NULL;
	for (i=0;i<list->type;i++)
	{
		e=QLIST(list,i);
		if (e->type!=2) continue;
		if (QLIST(e,0)->type!=QAT_SYMBOL) continue;
		if (QSYMBOL(QLIST(e,0))!=s) continue;
		e=QLIST(e,1);

		if (e->type==QAT_STRING)
			return QSTRING(e);
		if (e->type==QAT_SYMBOL)
			return QL_SymbolName(QSYMBOL(e));
	}
	return NULL;
}

