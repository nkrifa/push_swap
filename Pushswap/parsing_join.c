/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_join.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkrifa <nkrifa@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 20:20:15 by nkrifa            #+#    #+#             */
/*   Updated: 2026/12/16 20:41:01 by nkrifa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push.h"

static int	ft_join_in_one_len(char **params, int start)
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

static int	ft_has_content(char *str)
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
		if (!ft_has_content(params[i]))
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
