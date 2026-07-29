#define _XOPEN_SOURCE
#include "ls.h"
#include <stdio.h>
#include <string.h>
#include <unistd.h>

progargs_t	parse_args(int argc, char **argv)
{
	char		c;
	progargs_t	args;

	memset(&args, 0, sizeof(args));
	while ((c = getopt(argc, argv, "lRart")) != -1)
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
		}
	}
	args.argc = argc - optind;
	if (args.argc)
		args.argv = &argv[optind];
	return (args);
}
