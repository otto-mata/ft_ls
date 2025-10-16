#ifndef FT_LS_ERRORS_H
#define FT_LS_ERRORS_H

enum
{
	ERR_OK = 0,
	ERR_NOARG,
	ERR_NOMEM,
	ERR_UNKNOWNVALUE,
	ERR_MAX_VALUE
}; 

extern char *g_err[];

char *STRERROR(int n);
#endif
