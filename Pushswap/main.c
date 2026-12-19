/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkrifa <nkrifa@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 14:41:26 by nkrifa            #+#    #+#             */
/*   Updated: 2026/12/20 00:26:52 by nkrifa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push.h"

int	main(int ac, char **av)
{
	t_algo	algo;
	t_bench	bench;
	t_pile	*a;
	t_pile	*b;
	char	**params;

	if (ac == 1)
		return (0);
	a = NULL;
	b = NULL;
	ft_bzero(&bench, sizeof(t_bench));
	params = ft_copy_without_first(av, ac);
	ft_parsing(params, &a, &algo);
	bench.disorder = ft_disorder(a);
	run_sort(&a, &b, algo, &bench);
	if (ft_check_bench(params))
		print_bench(&bench);
	ft_free_tab(params);
	ft_pileclear(&a);
	ft_pileclear(&b);
}

// ft_debug_print(a, b, algo, ft_check_bench(params));
