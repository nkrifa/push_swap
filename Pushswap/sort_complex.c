/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_complex.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkrifa <nkrifa@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 00:06:35 by nkrifa            #+#    #+#             */
/*   Updated: 2026/12/20 00:09:34 by nkrifa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push.h"

void	index_pile(t_pile *pile)
{
	t_pile	*cur;
	t_pile	*tmp;
	int		i;

	cur = pile;
	while (cur)
	{
		i = 0;
		tmp = pile;
		while (tmp)
		{
			if (tmp->value < cur->value)
				i++;
			tmp = tmp->next;
		}
		cur->index = i;
		cur = cur->next;
	}
}

int	is_sorted(t_pile *pile)
{
	while (pile && pile->next)
	{
		if (pile->value > pile->next->value)
			return (0);
		pile = pile->next;
	}
	return (1);
}

void	sort_complex(t_pile **a, t_pile **b, t_bench *bench)
{
	int	bit;
	int	size;

	size = 0;
	bit = 0;
	bench->strategy = "Complex / O(n log n)";
	while (!is_sorted(*a))
	{
		size = pile_size(*a);
		while (size > 0)
		{
			if (((*a)->index >> bit) & 1)
				rotate_pile(a, "ra", bench);
			else
				push_pile(b, a, "pb", bench);
			size--;
		}
		while (*b)
			push_pile(a, b, "pa", bench);
		bit += 1;
	}
}
