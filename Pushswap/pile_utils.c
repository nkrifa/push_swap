/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pile_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkrifa <nkrifa@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 20:20:15 by nkrifa            #+#    #+#             */
/*   Updated: 2026/12/19 12:01:13 by nkrifa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push.h"

t_pile	*ft_pilenew(int value)
{
	t_pile	*new;

	new = malloc(sizeof(t_pile));
	if (!new)
		return (NULL);
	new->next = 0;
	new->value = value;
	new->index = 0;
	return (new);
}

void	ft_pileadd_back(t_pile **a, t_pile *new)
{
	t_pile	*tmp;

	if (!new || !a)
		return ;
	if (*a == NULL)
	{
		*a = new;
		return ;
	}
	tmp = (*a);
	while (tmp->next)
		tmp = tmp->next;
	tmp->next = new;
}

void	ft_pileclear(t_pile **lst)
{
	t_pile	*tmp;

	if (!lst)
		return ;
	while ((*lst))
	{
		tmp = (*lst)->next;
		free(*lst);
		(*lst) = tmp;
	}
}

int	pile_size(t_pile *pile)
{
	int	i;

	i = 0;
	while (pile)
	{
		pile = pile->next;
		i++;
	}
	return (i);
}
