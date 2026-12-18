/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: colinelaurent <colinelaurent@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 14:41:26 by nkrifa            #+#    #+#             */
/*   Updated: 2026/12/18 01:08:10 by colinelaure      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push.h"

int	main(int ac, char **av)
{
	t_algo	algo;
	t_pile	*a;
	t_pile	*b;
	char	**params;

	if (ac == 1)
		return (0);
	a = NULL;
	b = NULL;
	params = ft_copy_without_first(av, ac);
	ft_parsing(params, &a, &algo);
	// ft_debug_print(a, algo, ft_check_bench(params));
	run_sort(&a, &b, algo);
	ft_free_tab(params);
	ft_pileclear(&a);
	ft_pileclear(&b);
}

	// ________________
	//      Colonnnes
	// ________________
		//  on initialise la colonne a avec les nombres
		// faire les operations
	// ________________
	//      Algo
	// ________________
	// on lance l'algo por resoudre avec adaptive en default
	// simple = selection
	// medium = chunk
	// complex = binary index ou merge
