/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkrifa <nkrifa@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 00:30:00 by nkrifa            #+#    #+#             */
/*   Updated: 2026/12/19 12:57:54 by nkrifa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push.h"

// Appelle la strategie choisie grace a un tableau de pointeurs de fonction.
// L'indice du tableau est la valeur de l'enum t_algo :

int	ft_position_value(t_pile *pile, int min)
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

void	bring_to_top(t_pile **pile, int pos, char *r, char *rr)
{
	int		size;

	size = pile_size(*pile);
	if (pos <= size / 2)
	{
		while (pos-- > 0)
			rotate_col(pile, r);
	}
	else
	{
		while (pos++ < size)
			reverse_rotate_col(pile, rr);
	}
}

int	ft_sqrt(int n)
{
	int		i;

	i = 1;
	while ((i + 1) * (i + 1) <= n)
		i++;
	return (i);
}

int	chunk_size(int size)
{
	return (ft_sqrt(size) * 3 / 2);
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
			push_col(b, a, "pb\n");
			rotate_col(b, "rb\n");
			pushed++;
		}
		else if ((*a)->index <= pushed + chunk)
		{
			push_col(b, a, "pb\n");
			pushed++;
		}
		else
			rotate_col(a, "ra\n");
	}
}

void	push_back_max(t_pile **a, t_pile **b)
{
	int		pos;

	while (*b)
	{
		pos = ft_position_index(*b, pile_size(*b) - 1);
		bring_to_top(b, pos, "rb\n", "rrb\n");
		push_col(a, b, "pa\n");
	}
}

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

void	run_sort(t_pile **a, t_pile **b, t_algo algo)
{
	t_sort	sorts[ALGO_COUNT];

	if (algo < SIMPLE || algo >= ALGO_COUNT)
		return ;
	index_pile(*a);
	sorts[SIMPLE] = sort_simple;
	sorts[MEDIUM] = sort_medium;
	sorts[COMPLEX] = sort_complex;
	sorts[ADAPTIVE] = sort_simple;
	sorts[algo](a, b);
}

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

void	sort_complex(t_pile **a, t_pile **b)
{
	int	bit;
	int	size;

	size = 0;
	bit = 0;
	while (!is_sorted(*a))
	{
		size = pile_size(*a);
		while (size > 0)
		{
			if (((*a)->index >> bit) & 1)
				rotate_col(a, "ra\n");
			else
				push_b(a, b);
			size--;
		}
		while (*b)
			push_a(a, b);
		bit += 1;
	}
}

void	sort_adaptive(t_pile **a, t_pile **b)
{
	(void)a;
	(void)b;
}
