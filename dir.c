#include "dir.h"
#include "args.h"
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <pwd.h>
#include <grp.h>
#include <time.h>

void perm_for_mode(unsigned short mode)
{
	unsigned char umode = (mode & 0b000111000000) >> 6;
	unsigned char gmode = (mode & 0b000000111000) >> 3;
	unsigned char omode = mode & 0b000000000111;
	printf("-%c%c%c", (umode & 4) ? 'r' : '-', (umode & 2) ? 'w' : '-', (umode & 1) ? 'x' : '-');
	printf("%c%c%c", (gmode & 4) ? 'r' : '-', (gmode & 2) ? 'w' : '-', (gmode & 1) ? 'x' : '-');
	printf("%c%c%c ", (omode & 4) ? 'r' : '-', (omode & 2) ? 'w' : '-', (omode & 1) ? 'x' : '-');
}

void owner_and_group(struct stat *s)
{
	struct passwd *pwu = getpwuid(s->st_uid);
	if (pwu)
		printf("%s ", pwu->pw_name);
	else
		printf("%u ", s->st_uid);
	struct group *grp = getgrgid(s->st_gid);
	if (grp)
		printf("%s ", grp->gr_name);
	else
		printf("%u ", s->st_gid);
}

void display_info(dirent *de, char *pathname)
{
	struct stat stats;
	char de_path[4096];
	sprintf(de_path, "%s/%s", pathname, de->d_name);
	lstat(de_path, &stats);
	unsigned short modes = (stats.st_mode & 0x0fff);
	perm_for_mode(modes);
	owner_and_group(&stats);
	printf("%5.zu ", stats.st_size);
	printf("%s ", ctime(&stats.st_mtime));
}

int list_dir_content(char *pathname, int flags, int display_name)
{
	DIR *dir = opendir(pathname);
	if (!dir)
		return 1;
	dirent *next = readdir(dir);
	t_list_dirent *lstdir = 0;

	if (display_name || (flags & OPT_RMAJ))
		printf("%s:\n", pathname);
	if (flags & OPT_LMIN)
	{
		struct stat stats;
		lstat(pathname, &stats);
		printf("total %ld\n", stats.st_blocks);
	}
	while (next)
	{
		if (strcmp(".", next->d_name) && strcmp("..", next->d_name) && ((flags & OPT_AMIN) || next->d_name[0] != '.'))
		{
			t_list_dirent *node = ft_lst_dirent_new(next);
			if (!node)
				return (2);
			display_info(next, pathname);
			printf("%s\n", next->d_name);
			ft_lst_dirent_add_back(&lstdir, node);
		}
		next = readdir(dir);
	}
	if (flags & OPT_RMAJ)
	{
		printf("\n");
		t_list_dirent *head = lstdir;
		while (head)
		{
			char norigin[4096];
			sprintf(norigin, "%s/%s", pathname, head->content->d_name);
			list_dir_content(norigin, flags, 1);
			head = head->next;
		}
	}
	free(lstdir);
	return (0);
}

void ft_lst_dirent_add_back(t_list_dirent **lst, t_list_dirent *n)
{
	t_list_dirent *tmp;
	if (!(*lst))
	{
		*lst = n;
		return;
	}
	tmp = *lst;
	while (tmp)
	{
		if (tmp->next)
			tmp = tmp->next;
		else
			break;
	}
	tmp->next = n;
}

void ft_lst_dirent_add_front(t_list_dirent **lst, t_list_dirent *n)
{
	n->next = *lst;
	*lst = n;
}

void ft_lst_dirent_clear(t_list_dirent **lst, void (*del)(dirent *))
{
	t_list_dirent *iter;
	t_list_dirent *next;
	if (!lst || !del)
		return;
	iter = *lst;
	while (iter)
	{
		next = iter->next;
		del(iter->content);
		free(iter);
		iter = next;
	}
	*lst = 0;
}

void ft_lst_dirent_delone(t_list_dirent *lst, void (*del)(dirent *))
{
	if (!lst)
		return;
	del(lst->content);
	free(lst);
}

void ft_lst_dirent_iter(t_list_dirent *lst, void (*f)(dirent *))
{
	while (lst)
	{
		f(lst->content);
		lst = lst->next;
	}
}

t_list_dirent *ft_lst_dirent_last(t_list_dirent *lst)
{
	while (lst && lst->next)
		lst = lst->next;
	return (lst);
}

t_list_dirent *ft_lst_dirent_map(t_list_dirent *lst, dirent *(*f)(dirent *), void (*del)(dirent *))
{
	t_list_dirent *map;
	t_list_dirent *iter;
	dirent *new_content;
	map = 0;
	if (!lst || !f || !del)
		return (0);
	while (lst)
	{
		new_content = f(lst->content);
		iter = ft_lst_dirent_new(new_content);
		if (!iter)
		{
			ft_lst_dirent_clear(&map, del);
			del(new_content);
			return (0);
		}
		ft_lst_dirent_add_back(&map, iter);
		lst = lst->next;
	}
	return (map);
}

t_list_dirent *ft_lst_dirent_new(dirent *content)
{
	t_list_dirent *node;
	node = malloc(sizeof(t_list_dirent));
	if (!node)
		return (0);
	node->content = content;
	node->next = 0;
	return (node);
}

int ft_lst_dirent_size(t_list_dirent *lst)
{
	int i;
	i = 0;
	while (lst)
	{
		lst = lst->next;
		i++;
	}
	return (i);
}
