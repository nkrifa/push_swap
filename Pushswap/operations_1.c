/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operations_1.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkrifa <nkrifa@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 15:42:03 by nkrifa            #+#    #+#             */
/*   Updated: 2026/12/19 22:52:43 by nkrifa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push.h"

void	print_op(char *str, t_bench *bench)
{
	int			i;
	const char	*name[11] = {"sa", "sb", "ss", "pa", "pb", "ra",
		"rb", "rr", "rra", "rrb", "rrr"};

	if (!str || !*str)
		return ;
	ft_putstr_fd(str, 1);
	ft_putstr_fd("\n", 1);
	bench->total++;
	i = 0;
	while (i < 11)
	{
		if (!ft_strncmp(str, name[i], ft_strlen(name[i]) + 1))
			bench->count[i]++;
		i++;
	}
}

void	swap_pile(t_pile **pile, char *str, t_bench *bench)
{
	t_pile	*tmp;
	t_pile	*first;

	if (!*pile || !(*pile)->next)
		return ;
	first = (*pile);
	tmp = (*pile)->next;
	(*pile)->next = tmp->next;
	tmp->next = first;
	*pile = tmp;
	print_op(str, bench);
}

void	swap_both(t_pile **a, t_pile **b, t_bench *bench)
{
	swap_pile(a, "", bench);
	swap_pile(b, "", bench);
	print_op("ss", bench);
}

void	push_pile(t_pile **dest, t_pile **src, char *str, t_bench *bench)
{
	if (!*src)
		return ;
	ft_pileadd_front(dest, ft_pile_pop(src));
	print_op(str, bench);
}

t_pile	*ft_pile_pop(t_pile **pile)
{
	t_pile	*first;

	if (!pile || !*pile)
		return (NULL);
	first = *pile;
	*pile = first->next;
	first->next = NULL;
	return (first);
}
