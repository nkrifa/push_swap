/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   errors.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkrifa <nkrifa@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 15:26:13 by nkrifa            #+#    #+#             */
/*   Updated: 2026/12/16 19:21:18 by nkrifa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push.h"

void	ft_error(t_pile **a, char **params, char *str)
{
	if (a != NULL)
		ft_pileclear(a);
	if (params != NULL)
		ft_free_tab(params);
	if (str != NULL)
		free(str);
	ft_putstr_fd("Error\n", 2);
	exit(EXIT_FAILURE);
}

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
