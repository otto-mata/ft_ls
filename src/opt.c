#define _XOPEN_SOURCE
#include "ls.h"
#include "opts.h"
#include <unistd.h>

progargs_t	parse_args(const int argc, char **argv)
{
	int			c;
	progargs_t	args;

	args = (progargs_t){0};
	while ((c = getopt(argc, argv, OPTSTRING)) != -1)
	{
		switch (c)
		{
		case 'l':
			args.list = true;
			break ;
		case 'R':
			args.recursive = true;
			break ;
		case 'a':
			args.all = true;
			break ;
		case 'r':
			args.reverse = true;
			break ;
		case 't':
			args.time = true;
			break ;
		default:
			args.error = true;
			break ;
		}
	}
	args.argc = argc - optind;
	if (args.argc)
		args.argv = &argv[optind];
	return (args);
}
