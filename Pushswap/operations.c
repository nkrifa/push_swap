/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operations.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkrifa <nkrifa@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 14:41:21 by colinelaure       #+#    #+#             */
/*   Updated: 2026/12/19 05:11:01 by nkrifa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push.h"

void	swap_col(t_pile **col, char *str)
{
	t_pile	*tmp;
	t_pile	*first;

	if (!*col || !(*col)->next)
		return ;
	first = (*col);
	tmp = (*col)->next;
	(*col)->next = tmp->next;
	tmp->next = first;
	*col = tmp;
	ft_printf("%s", str);
}

void	swap_both(t_pile **a, t_pile **b)
{
	swap_col(a, "");
	swap_col(b, "");
	ft_printf("ss\n");
}

t_pile	*ft_pile_pop(t_pile **col)
{
	t_pile	*first;

	if (!col || !*col)
		return (NULL);
	first = *col;
	*col = first->next;
	first->next = NULL;
	return (first);
}

void	ft_pileadd_front(t_pile **col, t_pile *new)
{
	if (!new)
		return ;
	if (!col)
		return ;
	new->next = *col;
	*col = new;
}

void	push_col(t_pile **dest, t_pile **src, char *str)
{
	if (!*src)
		return ;
	ft_pileadd_front(dest, ft_pile_pop(src));
	ft_printf("%s", str);
}

void	push_a(t_pile **a, t_pile **b)
{
	if (!*b)
		return ;
	ft_pileadd_front(a, ft_pile_pop((b)));
	ft_printf("pa\n");
}

void	push_b(t_pile **a, t_pile **b)
{
	if (!*a)
		return ;
	ft_pileadd_front(b, ft_pile_pop(a));
	ft_printf("pb\n");
}

void	rotate_col(t_pile **col, char *str)
{
	ft_pileadd_back(col, ft_pile_pop(col));
	ft_printf("%s", str);
}

void	rotate_b(t_pile **b)
{
	ft_pileadd_back(b, ft_pile_pop(b));
	ft_printf("rb");
}

void	rotate_a(t_pile **a)
{
	ft_pileadd_back(a, ft_pile_pop(a));
	ft_printf("ra");
}

void	rotate_both(t_pile **a, t_pile **b)
{
	rotate_col(a, "");
	rotate_col(b, "");
}

void	reverse_rotate_col(t_pile **col, char *str)
{
	t_pile	*last;
	t_pile	*before_last;

	if (!*col || !(*col)->next)
		return ;
	before_last = (*col);
	while (before_last->next->next)
		before_last = before_last->next;
	last = before_last->next;
	before_last->next = NULL;
	ft_pileadd_front(col, last);
	ft_printf("%s", str);
}

void	reverse_rotate_both(t_pile **a, t_pile **b)
{
	reverse_rotate_col(a, "");
	reverse_rotate_col(b, "");
	ft_printf("rrr\n");
}
