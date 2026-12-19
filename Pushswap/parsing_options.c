/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_options.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: colinelaurent <colinelaurent@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 19:18:06 by colinelaure       #+#    #+#             */
/*   Updated: 2026/12/19 20:43:28 by colinelaure      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push.h"

void	ft_parsing(char **params, t_pile **a, t_algo *algo)
{
	int		bench_bool;

	bench_bool = ft_check_bench(params);
	*algo = ft_check_algo_complexity(params, bench_bool);
	ft_parse_numbers(params, a);
	ft_check_duplicates(params, a);
	index_pile(*a);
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
