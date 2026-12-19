/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: colinelaurent <colinelaurent@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 00:30:00 by nkrifa            #+#    #+#             */
/*   Updated: 2026/12/19 23:35:10 by colinelaure      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push.h"

static void ft_strategy(t_algo algo, t_bench *bench)
{
	if (algo == SIMPLE)
		bench->strategy = "Simple / O(n^2)";
	else if (algo == MEDIUM)
		bench->strategy = "Medium / O(n√n)";
	else if (algo == COMPLEX)
		bench->strategy = "Complex / O(n log n)";
	else
		bench->strategy = "Adaptive / O(n^2)";
}


void	run_sort(t_pile **a, t_pile **b, t_algo algo, t_bench *bench)
{
	t_sort	sorts[ALGO_COUNT];

	if (algo < SIMPLE || algo >= ALGO_COUNT || is_sorted(*a))
		return ;
	ft_strategy(algo, bench);
	if (pile_size(*a) <= 3)
	{
		ft_sort_three(a, bench);
		return ;
	}
	if (pile_size(*a) <= 5)
	{
		ft_sort_five(a, b, bench);
		return ;
	}
	sorts[SIMPLE] = sort_simple;
	sorts[MEDIUM] = sort_medium;
	sorts[COMPLEX] = sort_complex;
	sorts[ADAPTIVE] = sort_adaptive;
	sorts[algo](a, b, bench);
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
				rotate_pile(a, "ra\n", bench);
			else
				push_pile(b, a, "pb\n", bench);
			size--;
		}
		while (*b)
			push_pile(a, b, "pa\n", bench);
		bit += 1;
	}
}

void	sort_adaptive(t_pile **a, t_pile **b, t_bench *bench)
{
	int		size;

	size = pile_size(*a);
	if (size <= 15)
	{
		sort_simple(a, b, bench);
		bench->strategy = "Adaptive / O(n^2)";
	}
	else
	{
		sort_medium(a, b, bench);
		bench->strategy = "Adaptive / O(n√n)";
	}
}
