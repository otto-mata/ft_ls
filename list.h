//
// Created by tblochet on 10/16/25.
//

#ifndef FT_LS_LIST_H
#define FT_LS_LIST_H
#include <stdlib.h>
#define NEWLST_TYPE(type) typedef struct s_list_ ## type \
{ \
	type			*content; \
	struct s_list_ ## type	*next; \
}				t_list_ ## type;

#define LST_FUNC_DECL(type) void	ft_lst_ ## type ## _add_back(t_list_ ## type **lst, t_list_ ## type *new) \
{ \
	t_list_ ## type	*tmp; \
 \
	if (!(*lst)) \
	{ \
		*lst = new; \
		return ; \
	} \
	tmp = *lst; \
	while (tmp) \
	{ \
		if (tmp->next) \
			tmp = tmp->next; \
		else \
			break ; \
	} \
	tmp->next = new; \
} \
void	ft_lst_ ## type ## _add_front(t_list_ ## type **lst, t_list_ ## type *new) \
{ \
	new->next = *lst; \
	*lst = new; \
} \
void	ft_lst_ ## type ## _clear(t_list_ ## type **lst, void (*del)(type *)) \
{ \
	t_list_ ## type *iter; \
	t_list_ ## type *next; \
 \
	if (!lst || !del) \
		return ; \
	iter = *lst; \
	while (iter) \
	{ \
		next = iter->next; \
		del(iter->content); \
		free(iter); \
		iter = next; \
	} \
	*lst = 0; \
} \
void	ft_lst_ ## type ## _delone(t_list_ ## type *lst, void (*del)(type *)) \
{ \
	if (!lst) \
		return ; \
	del(lst->content); \
	free(lst); \
} \
void	ft_lst_ ## type ## _iter(t_list_ ## type *lst, void (*f)(type *)) \
{ \
	while (lst) \
	{ \
		f(lst->content); \
		lst = lst->next; \
	} \
} \
t_list_ ## type *ft_lst_ ## type ## _last(t_list_ ## type *lst) \
{ \
	while (lst && lst->next) \
		lst = lst->next; \
	return (lst); \
} \
t_list_ ## type *ft_lst_ ## type ## _map(t_list_ ## type *lst, type *(*f)(type *), void (*del)(type *)) \
{ \
	t_list_ ## type *map; \
	t_list_ ## type *iter; \
	type	*new_content; \
 \
	map = 0; \
	if (!lst || !f || !del) \
		return (0); \
	while (lst) \
	{ \
		new_content = f(lst->content); \
		iter = ft_lst_ ## type ## _new(new_content); \
		if (!iter) \
		{ \
			ft_lst_ ## type ## _clear(&map, del); \
			del(new_content); \
			return (0); \
		} \
		ft_lst_ ## type ## _add_back(&map, iter); \
		lst = lst->next; \
	} \
	return (map); \
} \
t_list_ ## type *ft_lst_ ## type ## _new(type *content) \
{ \
	t_list_ ## type *node; \
 \
	node = malloc(sizeof(t_list_ ## type)); \
	if (!node) \
		return (0); \
	node->content = content; \
	node->next = 0; \
	return (node); \
} \
int	ft_lst_ ## type ## _size(t_list_ ## type *lst) \
{ \
	int	i; \
 \
	i = 0; \
	while (lst) \
	{ \
		lst = lst->next; \
		i++; \
	} \
	return (i); \
}

#define LST_FUNC_PROTO(type) void ft_lst_ ## type ## _add_back(t_list_ ## type **lst, t_list_ ## type *new); \
void ft_lst_ ## type ## _add_front(t_list_ ## type **lst, t_list_ ## type *new); \
void ft_lst_ ## type ## _clear(t_list_ ## type **lst, void (*del)(type *)); \
void ft_lst_ ## type ## _delone(t_list_ ## type *lst, void (*del)(type *)); \
void ft_lst_ ## type ## _iter(t_list_ ## type *lst, void (*f)(type *)); \
t_list_ ## type *ft_lst_ ## type ## _last(t_list_ ## type *lst); \
t_list_ ## type *ft_lst_ ## type ## _map(t_list_ ## type *lst, type *(*f)(type *), void (*del)(type *)); \
t_list_ ## type *ft_lst_ ## type ## _new(type *content); \
int ft_lst_ ## type ## _size(t_list_ ## type *lst);

#define LST_T(type) t_list_ ## type

#define LST_ADB(type) ft_lst_ ## type ## _add_back
#define LST_ADF(type) ft_lst_ ## type ## _add_front
#define LST_CLR(type) ft_lst_ ## type ## _clear
#define LST_DEL(type) ft_lst_ ## type ## _delone
#define LST_ITR(type) ft_lst_ ## type ## _iter
#define LST_END(type) ft_lst_ ## type ## _last
#define LST_NEW(type) ft_lst_ ## type ## _new
#define LST_SIZ(type) ft_lst_ ## type ## _size

#endif //FT_LS_LIST_H