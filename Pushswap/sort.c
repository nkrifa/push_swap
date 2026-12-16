/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkrifa <nkrifa@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 00:30:00 by nkrifa            #+#    #+#             */
/*   Updated: 2026/12/15 00:30:00 by nkrifa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push.h"

// Appelle la strategie choisie grace a un tableau de pointeurs de fonction.
// L'indice du tableau est la valeur de l'enum t_algo :

void	run_sort(t_pile **a, t_pile **b, t_algo algo)
{
	t_sort	sorts[ALGO_COUNT];

	if (algo < SIMPLE || algo >= ALGO_COUNT)
		return ;
	sorts[SIMPLE] = sort_simple;
	sorts[MEDIUM] = sort_medium;
	sorts[COMPLEX] = sort_complex;
	sorts[ADAPTIVE] = sort_adaptive;
	sorts[algo](a, b);
}

// --- A CODER : chaque fonction trie a en affichant les operations

void	sort_simple(t_pile **a, t_pile **b)
{
	(void)a;
	(void)b;
}

void	sort_medium(t_pile **a, t_pile **b)
{
	(void)a;
	(void)b;
}

void	sort_complex(t_pile **a, t_pile **b)
{
	(void)a;
	(void)b;
}

void	sort_adaptive(t_pile **a, t_pile **b)
{
	(void)a;
	(void)b;
}
