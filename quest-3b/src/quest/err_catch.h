#ifndef ERR_CATCH_H
#define ERR_CATCH_H

#include <setjmp.h>


typedef struct error_handler_s
{
	struct error_handler_s *next;
	jmp_buf j;
} error_handler_t;

extern error_handler_t *error_handler;

#define ERR_TRY \
	do { \
		error_handler_t __eh; \
		if (!setjmp(__eh.j)) \
		{ \
			__eh.next=error_handler; \
			error_handler=&__eh;

#define ERR_CATCH \
	error_handler=__eh.next; } else {

#define ERR_END \
	} } while (0);

int Error_Have(void);

#endif

