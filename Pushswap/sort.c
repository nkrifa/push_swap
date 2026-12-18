/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: colinelaurent <colinelaurent@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 00:30:00 by nkrifa            #+#    #+#             */
/*   Updated: 2026/12/18 01:17:17 by colinelaure      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push.h"

// Appelle la strategie choisie grace a un tableau de pointeurs de fonction.
// L'indice du tableau est la valeur de l'enum t_algo :

int	pile_size(t_pile *pile)
{
	int i = 0;
	while(pile)
	{
		pile = pile->next;
		i++;
	}
	return(i);
}

int ft_position(t_pile *pile, int min)
{
	int pos = 0;

	while (pile && pile->value != min)
	{
		pos++;
		pile = pile->next;
	}
	return(pos);
}

int find_min(t_pile *pile)
{
	int min = pile->value;
	while(pile)
	{
		if (pile->value < min)
			min = pile->value;
		pile = pile->next;
	}
	return(min);
}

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
	int min;
	int min_pos;
	int size;
	while (*a)
	{

		size = pile_size(*a);
		min = find_min(*a);
		min_pos = ft_position(*a, min);
		if (min_pos <= size / 2)
		{
			while (min_pos > 0)
			{
				rotate_a(a);
				min_pos--;
			}
		}
		else
		{
			while (min_pos > 0)
			{
				reverse_rotate_col(a, "rra\n");
				min_pos++;
				if (min_pos == size)
					min_pos = 0;
			}
		}
		push_b(a,b);
	}
	while (*b)
		push_a(a,b);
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
