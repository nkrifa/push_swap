/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_2.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkrifa <nkrifa@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 19:17:06 by nkrifa            #+#    #+#             */
/*   Updated: 2026/12/16 20:40:40 by nkrifa           ###   ########.fr       */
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

void	ft_parsing(char **params, t_pile **a, t_algo *algo)
{
	int		bench_bool;

	bench_bool = ft_check_bench(params);
	*algo = ft_check_algo_complexity(params, bench_bool);
	ft_parse_numbers(params, a);
	ft_check_duplicates(params, a);
}

int	ft_check_bench(char **params)
{
	int		n;

	n = ft_strlen(params[0]) + 1;
	if (!ft_strncmp(params[0], "--bench", n))
		return (1);
	return (0);
}

int	ft_check_options(char **params)
{
	int		n;
	int		i;

	i = ft_check_bench(params);
	if (params[i] && (params[i][0] == '-' && params[i][1] == '-'))
	{
		n = ft_strlen(params[i]) + 1;
		if ((!ft_strncmp(params[i], "--simple", n))
			|| (!ft_strncmp(params[i], "--medium", n))
			|| (!ft_strncmp(params[i], "--complex", n))
			|| (!ft_strncmp(params[i], "--adaptive", n)))
			i += 1;
	}
	return (i);
}

int	ft_check_algo_complexity(char **params, int bench_bool)
{
	char	*str;
	int		n;

	str = params[bench_bool];
	if (!str)
		ft_error(NULL, params, str);
	n = ft_strlen(str) + 1;
	if (str[0] == '-' && str[1] == '-')
	{
		if (!ft_strncmp(str, "--simple", n))
			return (SIMPLE);
		else if (!ft_strncmp(str, "--medium", n))
			return (MEDIUM);
		else if (!ft_strncmp(str, "--complex", n))
			return (COMPLEX);
		else if (!ft_strncmp(str, "--adaptive", n))
			return (ADAPTIVE);
		else
			ft_error(NULL, params, NULL);
	}
	return (ADAPTIVE);
}
