/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_simple.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkrifa <nkrifa@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 13:12:01 by nkrifa            #+#    #+#             */
/*   Updated: 2026/12/19 13:13:38 by nkrifa           ###   ########.fr       */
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

void	sort_simple(t_pile **a, t_pile **b)
{
	int		min;
	int		min_pos;
	int		size;

	while (*a)
	{
		size = pile_size(*a);
		min = find_min(*a);
		min_pos = ft_position_value(*a, min);
		if (min_pos <= size / 2)
			while (min_pos-- > 0)
				rotate_col(a, "ra\n");
		else
			while (min_pos++ < size)
				reverse_rotate_col(a, "rra\n");
		push_b(a, b);
	}
	while (*b)
		push_a(a, b);
}
