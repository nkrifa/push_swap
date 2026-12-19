/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operations_0.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: colinelaurent <colinelaurent@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 14:41:21 by colinelaure       #+#    #+#             */
/*   Updated: 2026/12/19 20:43:22 by colinelaure      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push.h"

void	rotate_pile(t_pile **pile, char *str, t_bench *bench)
{
	ft_pileadd_back(pile, ft_pile_pop(pile));
	print_op(str, bench);
}

void	rotate_both(t_pile **a, t_pile **b, t_bench *bench)
{
	rotate_pile(a, "", bench);
	rotate_pile(b, "", bench);
	print_op("rr\n", bench);
}

void	reverse_rotate_pile(t_pile **pile, char *str, t_bench *bench)
{
	t_pile	*last;
	t_pile	*before_last;

	if (!*pile || !(*pile)->next)
		return ;
	before_last = (*pile);
	while (before_last->next->next)
		before_last = before_last->next;
	last = before_last->next;
	before_last->next = NULL;
	ft_pileadd_front(pile, last);
	print_op(str, bench);
}

void	reverse_rotate_both(t_pile **a, t_pile **b, t_bench *bench)
{
	reverse_rotate_pile(a, "", bench);
	reverse_rotate_pile(b, "", bench);
	print_op(("rrr\n"), bench);
}

void	ft_pileadd_front(t_pile **pile, t_pile *new)
{
	if (!new)
		return ;
	if (!pile)
		return ;
	new->next = *pile;
	*pile = new;
}
