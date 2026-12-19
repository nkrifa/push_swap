/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkrifa <nkrifa@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 00:30:00 by nkrifa            #+#    #+#             */
/*   Updated: 2026/12/19 00:15:57 by nkrifa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push.h"

// Appelle la strategie choisie grace a un tableau de pointeurs de fonction.
// L'indice du tableau est la valeur de l'enum t_algo :

int	pile_size(t_pile *pile)
{
	int		i = 0;

	while (pile)
	{
		pile = pile->next;
		i++;
	}
	return(i);
}

int ft_position(t_pile *pile, int min)
{
	int 	pos = 0;

	while (pile && pile->value != min)
	{
		pos++;
		pile = pile->next;
	}
	return (pos);
}

int find_min(t_pile *pile)
{
	int min;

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
	sorts[SIMPLE] = sort_simple;
	sorts[MEDIUM] = sort_medium;
	sorts[COMPLEX] = sort_complex;
	sorts[ADAPTIVE] = sort_simple;
	// sorts[ADAPTIVE] = sort_adaptive;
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
		if (pile > pile->next)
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
		min_pos = ft_position(*a, min);
		if (min_pos <= size / 2)
			while (min_pos-- > 0)
			{
				rotate_col(a, "ra\n");
				ft_debug_sort(a, b);
			}
		else
			while (min_pos > 0)
			{
				reverse_rotate_col(a, "rra\n");
				ft_debug_sort(a, b);
				min_pos++;
				if (min_pos == size)
					min_pos = 0;
			}
		push_b(a,b);
		ft_debug_sort(a, b);
	}
	while (*b)
	{
		push_a(a,b);
		ft_debug_sort(a, b);
	}
}

void	sort_medium(t_pile **a, t_pile **b)
{
	(void)a;
	(void)b;
}

void	sort_complex(t_pile **a, t_pile **b)
{
	int bit = 0;
	int size = 0;

	while(!is_sorted(*a))
	{
		size = pile_size(*a);
		while(size > 0)
		{
			if (((*a)->index >> bit) & 1)
				rotate_col(a, "ra\n");
			else
				push_b(a, b);
			size--;
		}
		while(*b)
			push_a(a, b);
		bit += 1;
	}
}

void	sort_adaptive(t_pile **a, t_pile **b)
{
	(void)a;
	(void)b;
}
