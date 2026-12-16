/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_1.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkrifa <nkrifa@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 19:18:06 by colinelaure       #+#    #+#             */
/*   Updated: 2026/12/16 20:27:24 by nkrifa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push.h"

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

int	ft_join_in_one_len(char **params, int start)
{
	int		i;
	int		j;
	int		len;

	i = start;
	len = 0;
	if (!params)
		return (0);
	while (params[i])
	{
		j = 0;
		while (params[i][j])
			j++;
		len += j;
		i++;
	}
	return (len + (i - start));
}

static int	ft_small_check(char *str)
{
	size_t		i;

	i = 0;
	while (str[i] && str[i] == ' ')
		i++;
	if (i == ft_strlen(str))
		return (0);
	return (1);
}

char	*ft_join_in_one(char **params, int start)
{
	int		i;
	int		j;
	int		k;
	char	*res;

	i = start;
	j = 0;
	res = ft_calloc(ft_join_in_one_len(params, i), sizeof(char));
	if (!res)
		return (NULL);
	while (params[i])
	{
		if (!ft_small_check(params[i]))
			ft_error(NULL, params, res);
		k = 0;
		while (params[i][k])
			res[j++] = params[i][k++];
		if (params[i + 1] != NULL)
			res[j++] = ' ';
		i++;
	}
	res[j] = '\0';
	return (res);
}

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
