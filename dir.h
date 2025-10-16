#ifndef FT_LS_DIR_H
#define FT_LS_DIR_H
#include "list.h"
#include <dirent.h>

typedef struct dirent dirent;

typedef struct s_list_dirent
{
  dirent *content;
  struct s_list_dirent *next;
} t_list_dirent;

int list_dir_content(char *pathname, int flags, int display_name);

void ft_lst_dirent_add_back(t_list_dirent **lst, t_list_dirent *n);
void ft_lst_dirent_add_front(t_list_dirent **lst, t_list_dirent *n);
void ft_lst_dirent_clear(t_list_dirent **lst, void (*del)(dirent *));
void ft_lst_dirent_delone(t_list_dirent *lst, void (*del)(dirent *));
void ft_lst_dirent_iter(t_list_dirent *lst, void (*f)(dirent *));
t_list_dirent *ft_lst_dirent_last(t_list_dirent *lst);
t_list_dirent *ft_lst_dirent_map(t_list_dirent *lst, dirent *(*f)(dirent *), void (*del)(dirent *));
t_list_dirent *ft_lst_dirent_new(dirent *content);
int ft_lst_dirent_size(t_list_dirent *lst);

#endif
