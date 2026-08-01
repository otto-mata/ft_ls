#ifndef FT_LS_FILE_H
# define FT_LS_FILE_H
# include <stdbool.h>
# include <sys/stat.h>
# include <sys/types.h>

enum				filetype
{
	unknown,
	fifo,
	chardev,
	directory,
	blockdev,
	normal,
	symbolic_link,
	sock,
	whiteout,
	arg_directory
};

typedef struct pending
{
	char			*name;
	char			*realname;
	struct pending	*next;
}					pending_t;

typedef struct fileinfo
{
	char			*name;
	struct stat		stat;
	enum filetype	filetype;
	mode_t			linkmode;
	bool			stat_ok;

	/* Whether file name needs quoting. tri-state with -1 == unknown.  */
	int				quoted;
}					fileinfo_t;

#endif // FT_LS_FILE_H
