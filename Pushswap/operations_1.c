/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operations_1.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: colinelaurent <colinelaurent@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 15:42:03 by nkrifa            #+#    #+#             */
/*   Updated: 2026/12/19 20:43:23 by colinelaure      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push.h"

void	print_op(char *str, t_bench *bench)
{
	const char *name[11] = {"sa\n", "sb\n", "ss\n", "pa\n", "pb\n", "ra\n", "rb\n", "rr\n", "rra\n", "rrb\n", "rrr\n"};
	int	i;

	if(!str || !*str)
		return;
	ft_putstr_fd(str,1);
	bench->total++;
	i = 0;
	while (i < 11)
	{
		if (!ft_strncmp(str, name[i], ft_strlen(name[i]) + 1))
			bench->count[i]++;
		i++;
	}
}


void	swap_pile(t_pile **pile, char *str, t_bench *bench)
{
	t_pile	*tmp;
	t_pile	*first;

	if (!*pile || !(*pile)->next)
		return ;
	first = (*pile);
	tmp = (*pile)->next;
	(*pile)->next = tmp->next;
	tmp->next = first;
	*pile = tmp;
	print_op(str, bench);
}

void	swap_both(t_pile **a, t_pile **b, t_bench *bench)
{
	swap_pile(a, "", bench);
	swap_pile(b, "", bench);
	print_op("ss\n", bench);
}

void	push_pile(t_pile **dest, t_pile **src, char *str, t_bench *bench)
{
	if (!*src)
		return ;
	ft_pileadd_front(dest, ft_pile_pop(src));
	print_op(str, bench);
}

t_pile	*ft_pile_pop(t_pile **pile)
{
	t_pile	*first;

	if (!pile || !*pile)
		return (NULL);
	first = *pile;
	*pile = first->next;
	first->next = NULL;
	return (first);
}
