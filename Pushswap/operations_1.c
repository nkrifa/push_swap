/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operations_2.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkrifa <nkrifa@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 15:42:03 by nkrifa            #+#    #+#             */
/*   Updated: 2026/12/19 15:44:22 by nkrifa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push.h"

void	swap_pile(t_pile **pile, char *str)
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
	ft_printf("%s", str);
}

void	swap_both(t_pile **a, t_pile **b)
{
	swap_pile(a, "");
	swap_pile(b, "");
	ft_printf("ss\n");
}

void	push_pile(t_pile **dest, t_pile **src, char *str)
{
	if (!*src)
		return ;
	ft_pileadd_front(dest, ft_pile_pop(src));
	ft_printf("%s", str);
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
