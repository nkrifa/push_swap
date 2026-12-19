/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   debug.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkrifa <nkrifa@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 21:00:00 by nkrifa            #+#    #+#             */
/*   Updated: 2026/12/19 00:18:24 by nkrifa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push.h"

static char	*ft_algo_name(t_algo algo)
{
	if (algo == SIMPLE)
		return ("SIMPLE");
	if (algo == MEDIUM)
		return ("MEDIUM");
	if (algo == COMPLEX)
		return ("COMPLEX");
	if (algo == ADAPTIVE)
		return ("ADAPTIVE");
	return ("INCONNU");
}

void	ft_debug_print(t_pile *a, t_pile *b, t_algo algo, int bench)
{
	int	size;

	ft_printf("algo  : %s\n", ft_algo_name(algo));
	if (bench)
		ft_printf("bench : oui\n");
	else
		ft_printf("bench : non\n");
	ft_printf("pile a (haut -> bas) :");
	size = 0;
	while (a)
	{
		ft_printf("[%d]", a->value);
		a = a->next;
		size++;
	}
	ft_printf("\ntaille: %d\n", size);
	ft_printf("pile b (haut -> bas) :");
	size = 0;
	while (b)
	{
		ft_printf("[%d]", b->value);
		b = b->next;
		size++;
	}
	ft_printf("\ntaille: %d\n", size);
}

void	ft_debug_sort(t_pile **a, t_pile **b)
{
	t_pile	*tmp;
	int		size;

	size = 0;
	tmp = *a;
	ft_printf("pile a (haut -> bas) :");
	while (tmp)
	{
		ft_printf("[%d]", tmp->value);
		tmp = tmp->next;
		size++;
	}
	ft_printf("\ntaille: %d\n", size);
	ft_printf("pile b (haut -> bas) :");
	size = 0;
	tmp = *b;
	while (tmp)
	{
		ft_printf("[%d]", tmp->value);
		tmp = tmp->next;
		size++;
	}
	ft_printf("\ntaille: %d\n", size);
}
