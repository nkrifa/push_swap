/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: colinelaurent <colinelaurent@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 19:18:06 by colinelaure       #+#    #+#             */
/*   Updated: 2026/12/13 20:22:17 by colinelaure      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push.h"
	// ________________
	//      Parsing
	// ________________
		// fonction qui check si le av[1] commence par -- 
		//      si oui et apres = simple/medium/complex/adaptative on appelle le bon algo
		
		// si c'est pas des nombres ou --, verifier que c'est pas un fichier 
		//      si fichier faut get next line pour recup les nombres
		
		// on verifie que touts les arguments soient de nombres, uniques et valables

int    ft_error(void)
{
	ft_printf("ERROR\n");
	return (0);
}

int		ft_check_bench_call(char **av)
{
	int		n;

	n = ft_strlen(av[1]);
	if (!ft_strncmp(av[1], "--bench", n))
		return (2);
	return (0);
}

int     ft_check_algo_complexity(char **av, int position)
{
	char 	*str;
	int     n;
	
	str = av[position];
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
			return (ft_error());       
	}
	return (ADAPTIVE);
}

int     ft_is_option(char **av)
{
	int		i;

	i = 0;
	if (ft_check_bench_call(av))
		i++;
	if (ft_is_option())
	return ();
}

int     ft_check_number(char *nbr)
{
	int     i;

	i = 0;
	if (nbr[i] == '-')
		i++;
	while (nbr[i] && ft_isdigit(nbr[i]))
		i++;
	if (i = ft_strlen(nbr))
		return (1);
	return (0);
}

t_list  *ft_parse_number(int ac, char **av)
{
	int     i;
	t_list  *a;

	i = ft_is_option(av);
	if (av[i][0] == '"')
	{
		if (av[i][ft_strlen(av[1])] == '"')
			av = ft_split(av[i], " ");
		else
			return (ft_error());
	}
	while (i < ac && ft_check_number(av[i]))
	{

		i++;
	}
	return (a);
}