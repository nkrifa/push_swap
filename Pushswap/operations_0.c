/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   operations.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkrifa <nkrifa@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 14:41:21 by colinelaure       #+#    #+#             */
/*   Updated: 2026/12/19 15:44:15 by nkrifa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push.h"

void	rotate_pile(t_pile **pile, char *str)
{
	ft_pileadd_back(pile, ft_pile_pop(pile));
	ft_printf("%s", str);
}

void	rotate_both(t_pile **a, t_pile **b)
{
	rotate_pile(a, "");
	rotate_pile(b, "");
	ft_printf("rr\n");
}

void	reverse_rotate_pile(t_pile **pile, char *str)
{
	t_pile	*last;
	t_pile	*before_last;

	if (!*pile || !(*pile)->next)
		return ;
	before_last = (*pile);
	while (before_last->next->next)
		before_last = before_last->next;
	last = before_last->next;
	before_last->next = NULL;
	ft_pileadd_front(pile, last);
	ft_printf("%s", str);
}

void	reverse_rotate_both(t_pile **a, t_pile **b)
{
	reverse_rotate_pile(a, "");
	reverse_rotate_pile(b, "");
	ft_printf("rrr\n");
}

void	ft_pileadd_front(t_pile **pile, t_pile *new)
{
	if (!new)
		return ;
	if (!pile)
		return ;
	new->next = *pile;
	*pile = new;
}
