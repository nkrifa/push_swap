/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_medium.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkrifa <nkrifa@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 13:07:14 by nkrifa            #+#    #+#             */
/*   Updated: 2026/12/19 22:53:29 by nkrifa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push.h"

int	chunk_size(int size)
{
	int		i;

	i = 1;
	while ((i + 1) * (i + 1) <= size)
		i++;
	return (i * 3 / 2);
}

void	push_chunks(t_pile **a, t_pile **b, t_bench *bench)
{
	int	pushed;
	int	chunk;

	pushed = 0;
	chunk = chunk_size(pile_size(*a));
	while (*a)
	{
		if ((*a)->index <= pushed)
		{
			push_pile(b, a, "pb", bench);
			if ((*b)->next)
				rotate_pile(b, "rb", bench);
			pushed++;
		}
		else if ((*a)->index <= pushed + chunk)
		{
			push_pile(b, a, "pb", bench);
			pushed++;
		}
		else
			rotate_pile(a, "ra", bench);
	}
}

void	push_back_max(t_pile **a, t_pile **b, t_bench *bench)
{
	int		pos;

	while (*b)
	{
		pos = ft_position_index(*b, pile_size(*b) - 1);
		bring_to_top(b, pos, "rb", "rrb", bench);
		push_pile(a, b, "pa", bench);
	}
}

void	sort_medium(t_pile **a, t_pile **b, t_bench *bench)
{
	bench->strategy = "Medium / O(n√n)";
	if (pile_size(*a) <= 3)
	{
		sort_simple(a, b, bench);
		return ;
	}
	push_chunks(a, b, bench);
	push_back_max(a, b, bench);
}
