#include "file.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static pending_t	*pending_directory = 0;
static fileinfo_t	*files = 0;
static intmax_t		n_files = 0;

static void	join_path(char *dest, char const *dirname, char const *name)
{
	char const	*dirnamep;

	dirnamep = dirname;
	if (dirname[0] != '.' || dirname[1] != 0)
	{
		while (*dirnamep)
			*dest++ = *dirnamep++;
		if (dirnamep > dirname && dirnamep[-1] != '/')
			*dest++ = '/';
	}
	while (*name)
		*dest++ = *name++;
	*dest = 0;
}

int	queue_directory(char *name, char *realname)
{
	pending_t	*new;

	new = malloc(sizeof(*new));
	if (!new)
		return (1);
	new->realname = realname ? strdup(realname) : NULL;
	if (!new->realname)
	{
		free(new);
		return (1);
	}
	new->name = name ? strdup(name) : NULL;
	if (!new->name)
	{
		free(new->realname);
		free(new);
		return (1);
	}
	new->next = pending_directory;
	pending_directory = new;
	return (0);
}

int	stat_file(char *name, enum filetype type, ino_t inode, char *dirname)
{
	fileinfo_t	*f;
	char const	*full_name;
	char		*p;

	f = &files[n_files];
	memset(f, 0, sizeof(*f));
	f->stat.st_ino = inode;
	f->filetype = type;
	full_name = name;
	p = alloca(strlen(name) + strlen(dirname) + 2);
	attach(p, dirname, name);
	full_name = p;
	lstat(full_name, &f->stat);
}
