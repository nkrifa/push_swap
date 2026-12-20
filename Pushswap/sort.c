/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkrifa <nkrifa@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 00:30:00 by nkrifa            #+#    #+#             */
/*   Updated: 2026/12/20 06:08:21 by nkrifa           ###   ########.fr       */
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

	ft_strategy(algo, bench);
	if (algo < SIMPLE || algo >= ALGO_COUNT || is_sorted(*a))
		return ;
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
	if (bench->disorder < 0.2)
	{
		sort_simple(a, b, bench);
		bench->strategy = "Adaptive / O(n)";
	}
	else if (bench->disorder >= 0.2 && bench->disorder < 0.5)
	{
		sort_medium(a, b, bench);
		bench->strategy = "Adaptive / O(n√n)";
	}
	else
	{
		sort_complex(a, b, bench);
		bench->strategy = "Adaptive / O(n log n)";
	}
}
