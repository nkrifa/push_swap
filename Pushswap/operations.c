/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operations.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: colinelaurent <colinelaurent@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 14:41:21 by colinelaure       #+#    #+#             */
/*   Updated: 2026/12/18 01:24:23 by colinelaure      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push.h"

void swap_col(t_pile **col)
{
    (void)col;
}

void swap_both(t_pile **a, t_pile **b)
{
    swap_col(a);
    swap_col(b);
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

void push_a(t_pile **a, t_pile **b)
{
    if (!*b)
        return;
    ft_pileadd_front(a, ft_pile_pop((b)));
    ft_printf("pa\n");
}

void push_b(t_pile **a, t_pile **b)
{
    if(!*a)
        return;
    ft_pileadd_front(b, ft_pile_pop(a));
    ft_printf("pb\n");
}

void rotate_b(t_pile **b)
{
    ft_pileadd_back(b,ft_pile_pop(b));
    ft_printf("rb\n");
}

void rotate_a(t_pile **a)
{
    ft_pileadd_back(a,ft_pile_pop(a));
    ft_printf("ra\n");
}

void rotate_both(t_pile **a, t_pile **b)
{
    rotate_a(a);
    rotate_b(b);
}

void reverse_rotate_col(t_pile **col, char *str)
{
    t_pile	*last;
    t_pile  *before_last;
    
    if (!*col || !(*col)->next)
        return ;
    before_last = (*col);
    while (before_last->next->next)
		before_last = before_last->next;
    last = before_last->next;
    before_last->next = NULL;
    ft_pileadd_front(col, last);
    ft_printf("%s\n", str);
}

void reverse_rotate_both(t_pile **a, t_pile **b)
{
    reverse_rotate_col(a, "");
    reverse_rotate_col(b, "");
    ft_printf("rrr\n");
}