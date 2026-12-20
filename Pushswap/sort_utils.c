/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkrifa <nkrifa@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 13:10:24 by nkrifa            #+#    #+#             */
/*   Updated: 2026/12/20 04:35:23 by nkrifa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push.h"

void	bring_to_top(t_pile **pile, int pos, char *pile_name, t_bench *bench)
{
	int		size;
	char	*r;
	char	*rr;

	r = "rb";
	rr = "rrb";
	if (!ft_strncmp(pile_name, "a", 1))
	{
		r = "ra";
		rr = "rra";
	}
	size = pile_size(*pile);
	if (pos <= size / 2)
	{
		while (pos-- > 0)
			rotate_pile(pile, r, bench);
	}
	else
	{
		while (pos++ < size)
			reverse_rotate_pile(pile, rr, bench);
	}
}

int	ft_position_index(t_pile *pile, int index)
{
	int	pos;

	pos = 0;
	while (pile && pile->index != index)
	{
		pos++;
		pile = pile->next;
	}
	return (pos);
}

int	ft_position_val(t_pile *pile, int min)
{
	int	pos;

	pos = 0;
	while (pile && pile->value != min)
	{
		pos++;
		pile = pile->next;
	}
	return (pos);
}

void	ft_sort_three(t_pile **a, t_bench *bench)
{
	int	first;
	int	second;
	int	third;

	if (!*a || !(*a)->next)
		return ;
	if ((*a)->next->next)
	{
		first = (*a)->value;
		second = (*a)->next->value;
		third = (*a)->next->next->value;
		if (first > second && first > third)
			rotate_pile(a, "ra", bench);
		else if (second > first && second > third)
			reverse_rotate_pile(a, "rra", bench);
	}
	if ((*a)->value > (*a)->next->value)
		swap_pile(a, "sa", bench);
}

void	ft_sort_five(t_pile **a, t_pile **b, t_bench *bench)
{
	int		size;

	size = pile_size(*a);
	if (size == 5)
	{
		bring_to_top(a, ft_position_val(*a, find_min(*a)), "a", bench);
		push_pile(b, a, "pb", bench);
	}
	bring_to_top(a, ft_position_val(*a, find_min(*a)), "a", bench);
	push_pile(b, a, "pb", bench);
	ft_sort_three(a, bench);
	if (size == 5)
		push_pile(a, b, "pa", bench);
	push_pile(a, b, "pa", bench);
}
