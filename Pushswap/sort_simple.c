/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_simple.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkrifa <nkrifa@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 13:12:01 by nkrifa            #+#    #+#             */
/*   Updated: 2026/12/19 22:56:45 by nkrifa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push.h"

int	find_min(t_pile *pile)
{
	int	min;

	min = pile->value;
	while (pile)
	{
		if (pile->value < min)
			min = pile->value;
		pile = pile->next;
	}
	return (min);
}

void	sort_simple(t_pile **a, t_pile **b, t_bench *bench)
{
	int		min;
	int		min_pos;

	bench->strategy = "Simple / O(n^2)";
	while (*a)
	{
		if (is_sorted(*a))
			break ;
		if (pile_size(*a) <= 5)
		{
			ft_sort_five(a, b, bench);
			break ;
		}
		min = find_min(*a);
		min_pos = ft_position_val(*a, min);
		bring_to_top(a, min_pos, "ra", "rra", bench);
		push_pile(b, a, "pb", bench);
	}
	while (*b)
		push_pile(a, b, "pa", bench);
}
