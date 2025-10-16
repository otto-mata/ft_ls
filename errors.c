#include "errors.h"


char *g_err[] = {"ERR_OK", "ERR_NOARG", "ERR_NOMEM", "ERR_UNKNOWNVALUE"};

char *STRERROR(int n)
{
	if (n < 0|| n > ERR_MAX_VALUE)
		return ("ERR_INVALIDCODE"); 
	return g_err[n];
}
