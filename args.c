#include "args.h"
#include "errors.h"
#include <stdlib.h>

static int flags_from_arg(char *arg)
{
	size_t i = 0;
	int fl = 0;
	while (arg[i])
	{
		switch (arg[i])
		{
		case 'l':
			fl |= OPT_LMIN;
			break;
		case 'R':
			fl |= OPT_RMAJ;
			break;
		case 'a':
			fl |= OPT_AMIN;
			break;
		case 'r':
			fl |= OPT_RMIN;
			break;
		case 't':
			fl |= OPT_TMIN;
			break;
		default:
			return -1;
			break;
		}
		i++;
	}
	return fl;
}

int retrieve_args(args_t *args, char **argv, int argc)
{
	int i;

	if (!args)
		return ERR_NOARG; /* NO ARGS */
	char **paths = malloc(argc * sizeof(char *));
	if (!paths)
		return (ERR_NOMEM); /* NO MEM */
	for (i = 0; i < argc; i++)
	{
		if (argv[i][0] == '-')
		{
			int fl = flags_from_arg(&argv[i][1]);
			if (fl < 0)
			{
				free(paths);
				return (ERR_UNKNOWNVALUE);
			} /* UNKNOWN ARGUMENT */
			args->flags |= fl;
		}
		else
			paths[args->path_count++] = argv[i];
	}

	if (args->path_count == 0)
	{
		args->path_count = 1;
		args->pathnames = malloc(sizeof(char *));
		if (!args->pathnames)
			return (ERR_NOMEM);	
		args->pathnames[0] = ".";
		return (0);
	}
	args->pathnames = malloc(args->path_count * sizeof(char *));
	if (!paths)
	{
		free(paths);
		return (ERR_NOMEM);
	} /* NO MEM */
	for (size_t i = 0; i < args->path_count; i++)
		args->pathnames[i] = paths[i];
	free(paths);
	return (0);
}
