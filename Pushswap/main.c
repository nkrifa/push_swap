/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: colinelaurent <colinelaurent@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 14:41:26 by nkrifa            #+#    #+#             */
/*   Updated: 2026/12/19 20:43:20 by colinelaure      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push.h"

int	main(int ac, char **av)
{
	t_algo	algo;
	t_pile	*a;
	t_pile	*b;
	char	**params;
	double disorder;
	t_bench	bench;

	if (ac == 1)
		return (0);
	a = NULL;
	b = NULL;
	ft_bzero(&bench, sizeof(t_bench));
	params = ft_copy_without_first(av, ac);
	ft_parsing(params, &a, &algo);
	disorder = ft_disorder(a);
	(void)disorder;
	run_sort(&a, &b, algo, &bench);
	ft_free_tab(params);
	ft_pileclear(&a);
	ft_pileclear(&b);
}

// ft_debug_print(a, b, algo, ft_check_bench(params));
