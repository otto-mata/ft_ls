#define _GNU_SOURCE
#include "ls.h"
#include <dirent.h>
#include <fcntl.h>
#include <stdio.h>
#include <sys/stat.h>
#include <sys/syscall.h>
#include <sys/types.h>
#include <unistd.h>

void	error(char *path, char *wording)
{
	char	err[512];

	sprintf(err, "ft_ls: cannot %s '%s'", wording, path);
	perror(err);
}

void	print_dir(const int dfd)
{
	char			buf[GETDENTS64_BUFSZ];
	ssize_t			bpos;
	ssize_t			nread;
	struct dirent64	*d;

	bpos = 0;
	d = NULL;
	while ((nread = getdents64(dfd, buf, GETDENTS64_BUFSZ)) > 0)
	{
		bpos = 0;
		while (bpos < nread)
		{
			d = (struct dirent64 *)&buf[bpos];
			printf("%s\n", d->d_name);
			bpos += d->d_reclen;
		}
	}
}

int	dispatch_by_type(char *path)
{
	struct statx	buf;
	int				fd;

	if (statx(AT_FDCWD, path, AT_SYMLINK_NOFOLLOW, STATX_MODE, &buf))
	{
		error(path, "access");
		return (-1);
	}
	if (S_ISDIR(buf.stx_mode))
	{
		fd = openat(AT_FDCWD, path, O_RDONLY | O_DIRECTORY);
		if (fd < 0)
		{
			error(path, "open directory");
			return (-1);
		}
		print_dir(fd);
		close(fd);
	}
	else
	{
	}
	return (0);
}

int	main(int argc, char **argv)
{
	progargs_t	args;

	args = parse_args(argc, argv);
	for (int i = 0; i < args.argc; i++)
	{
		dispatch_by_type(args.argv[i]);
	}
	if (!args.argc)
		dispatch_by_type(".");
}
