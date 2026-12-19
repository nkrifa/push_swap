/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_medium.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkrifa <nkrifa@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 13:07:14 by nkrifa            #+#    #+#             */
/*   Updated: 2026/12/19 13:32:01 by nkrifa           ###   ########.fr       */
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

void	push_chunks(t_pile **a, t_pile **b)
{
	int	pushed;
	int	chunk;

	pushed = 0;
	chunk = chunk_size(pile_size(*a));
	while (*a)
	{
		if ((*a)->index <= pushed)
		{
			push_pile(b, a, "pb\n");
			if ((*b)->next)
				rotate_pile(b, "rb\n");
			pushed++;
		}
		else if ((*a)->index <= pushed + chunk)
		{
			push_pile(b, a, "pb\n");
			pushed++;
		}
		else
			rotate_pile(a, "ra\n");
	}
}

void	push_back_max(t_pile **a, t_pile **b)
{
	int		pos;

	while (*b)
	{
		pos = ft_position_index(*b, pile_size(*b) - 1);
		bring_to_top(b, pos, "rb\n", "rrb\n");
		push_pile(a, b, "pa\n");
	}
}

void	sort_medium(t_pile **a, t_pile **b)
{
	if (pile_size(*a) <= 3)
	{
		sort_simple(a, b);
		return ;
	}
	push_chunks(a, b);
	push_back_max(a, b);
}
