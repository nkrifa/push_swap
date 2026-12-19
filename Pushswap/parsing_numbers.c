/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_numbers.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: colinelaurent <colinelaurent@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 19:17:06 by nkrifa            #+#    #+#             */
/*   Updated: 2026/12/19 20:43:27 by colinelaure      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push.h"

void	ft_parse_numbers(char **params, t_pile **a)
{
	int		i;
	char	**parse;
	char	*tmp;
	t_pile	*new;

	i = ft_check_options(params);
	tmp = ft_join_in_one(params, i);
	if (!tmp)
		return ;
	parse = ft_split(tmp, ' ');
	if (!parse || !*parse)
		ft_error(a, parse, tmp);
	i = 0;
	while (parse[i])
	{
		if (!ft_check_number(parse[i]))
			ft_error(a, parse, tmp);
		new = ft_pilenew(ft_atol(parse[i++]));
		if (!new)
			ft_error(a, parse, tmp);
		ft_pileadd_back(a, new);
	}
	free(tmp);
	ft_free_tab(parse);
}

int	ft_check_number(char *nbr)
{
	size_t	i;

	i = 0;
	if (nbr[i] == '-')
		i++;
	if (!nbr[i] || (ft_atol(nbr) > INT_MAX) || (ft_atol(nbr) < INT_MIN))
		return (0);
	while (nbr[i] && ft_isdigit(nbr[i]))
		i++;
	if (i == ft_strlen(nbr))
		return (1);
	return (0);
}

long	ft_atol(char *nbr)
{
	long	n;
	int		signe;
	long	i;

	i = 0;
	n = 0;
	signe = 1;
	if (nbr[i] == '-' || nbr[i] == '+')
	{
		if (nbr[i] == '-')
			signe *= -1;
		i++;
	}
	while (nbr[i] && ft_isdigit(nbr[i]) && n <= (long)INT_MAX + 1)
	{
		n = (n * 10) + (nbr[i] - '0');
		i++;
	}
	return (n * signe);
}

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
