/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkrifa <nkrifa@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 00:30:00 by nkrifa            #+#    #+#             */
/*   Updated: 2026/12/20 00:09:38 by nkrifa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push.h"

static void	ft_strategy(t_algo algo, t_bench *bench)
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
