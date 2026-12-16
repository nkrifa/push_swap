/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_0.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkrifa <nkrifa@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 15:26:13 by nkrifa            #+#    #+#             */
/*   Updated: 2026/12/16 19:21:18 by nkrifa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push.h"

void	ft_free_tab(char **av)
{
	int		i;

	i = 0;
	if (!av)
		return ;
	while (av[i])
		free(av[i++]);
	free(av);
}

char	**ft_copy_without_first(char **av, int ac)
{
	int		i;
	int		j;
	char	**dest;

	if (!av || !*av)
		return (NULL);
	dest = ft_calloc(ac, sizeof(char *));
	if (!dest)
		return (NULL);
	i = 1;
	j = 0;
	while (i < ac)
	{
		dest[j] = ft_strdup(av[i]);
		if (!dest[j])
		{
			ft_free_tab(dest);
			return (NULL);
		}
		i++;
		j++;
	}
	return (dest);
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
