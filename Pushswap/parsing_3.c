/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_3.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkrifa <nkrifa@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 20:20:15 by nkrifa            #+#    #+#             */
/*   Updated: 2026/12/16 20:41:01 by nkrifa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push.h"

void	ft_check_duplicates(char **params, t_pile **a)
{
	t_pile	*current;
	t_pile	*tmp;

	current = *a;
	while (current)
	{
		tmp = current->next;
		while (tmp)
		{
			if (tmp->value == current->value)
				ft_error(a, params, NULL);
			tmp = tmp->next;
		}
		current = current->next;
	}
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

t_pile	*ft_pilenew(int value)
{
	t_pile	*new;

	new = malloc(sizeof(t_pile));
	if (!new)
		return (NULL);
	new->next = 0;
	new->value = value;
	return (new);
}
