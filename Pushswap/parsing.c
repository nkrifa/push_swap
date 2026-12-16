/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkrifa <nkrifa@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 19:18:06 by colinelaure       #+#    #+#             */
/*   Updated: 2026/12/16 17:38:40 by nkrifa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push.h"
	// ________________
	//      Parsing
	// ________________
		// fonction qui check si le av[1] commence par -- 
		//      si oui et apres = simple/medium/complex/adaptative on appelle le bon algo
		
		// on verifie que touts les arguments soient de nombres, uniques et valables

void    ft_error(t_pile **a, char **params, char *str)
{
	if (a != NULL)
		ft_pileclear(a);
	if (params != NULL)
		ft_free_tab(params);
	if (str != NULL)
		free(str);
	ft_putstr_fd("ERROR\n", 2);
	exit(EXIT_FAILURE);
}

void   ft_parsing(char **params, t_pile **a, t_algo *algo)
 {
	int		bench_bool;

	bench_bool = ft_check_bench(params);
	*algo = ft_check_algo_complexity(params, bench_bool);
	*a = ft_parse_numbers(params);
 }


int		ft_check_bench(char **params)
{
	int		n;

	n = ft_strlen(params[0]) + 1;
	if (!ft_strncmp(params[0], "--bench", n))
		return (1);
	return (0);
}

int		ft_check_options(char **params)
{
	int		n;
	int		i;

	i = ft_check_bench(params);
	if (params[i] && (params[i][0] == '-' && params[i][1] == '-'))
	{
		n = ft_strlen(params[i]) + 1;
		if ((!ft_strncmp(params[i], "--simple", n)) ||
		(!ft_strncmp(params[i], "--medium", n)) ||
		(!ft_strncmp(params[i], "--complex", n)) ||
		(!ft_strncmp(params[i], "--adaptive", n)))
			i += 1;
	}
	return (i);
}

int     ft_check_algo_complexity(char **params, int	bench_bool)
{
	char 	*str;
	int     n;
	
	str = params[bench_bool];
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

int     ft_check_number(char *nbr)
{
	size_t     i;

	i = 0;
	if (nbr[i] == '-')
		i++;
	while (nbr[i] && ft_isdigit(nbr[i]))
		i++;
	if (i == ft_strlen(nbr))
		return (1);
	return (0);
}

int		ft_join_in_one_len(char **params, int start)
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
		k = 0;
		while (params[i][k])
		{
			res[j] = params[i][k];
			k++;
			j++;
		}
		if (params[i + 1] != NULL)
		{
			res[j] = ' ';
			j++;
		}
		i++;
	}
	res[j] = '\0';
	return (res);
}

t_pile  *ft_parse_numbers(char **params)
{
	int     i;
	char	**parse;
	char	*tmp;
	t_pile  *a;

	a = NULL;
	i = ft_check_options(params);
	tmp = ft_join_in_one(params, i);
	if (!tmp)
		return (NULL);
	parse = ft_split(tmp, ' ');
	if (!parse)
	{
		free(tmp);
		return (NULL);
	}
	i = 0;
	while (parse[i])
	{
		if (!ft_check_number(parse[i]))
			ft_error(&a, parse, tmp);
		i++;
	}
	free(tmp);
	ft_free_tab(parse);
	return (a);
}
