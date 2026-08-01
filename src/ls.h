#ifndef LS_H
# define LS_H
# include <stdbool.h>
# ifndef GETDENTS64_BUFSZ
#  define GETDENTS64_BUFSZ 1024
# endif

typedef struct progargs
{
	bool	all;
	bool	list;
	bool	recursive;
	bool	time;
	bool	reverse;
	bool	error;
	char	**argv;
	int		argc;
}			progargs_t;

progargs_t	parse_args(int argc, char **argv);

#endif /* LS_H */
