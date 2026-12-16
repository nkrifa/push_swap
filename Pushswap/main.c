/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: colinelaurent <colinelaurent@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 18:21:05 by nkrifa            #+#    #+#             */
/*   Updated: 2026/12/13 20:22:15 by colinelaure      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push.h"

int	main(int ac, char **av)
{
    t_algo  algo;
    t_list  *a;
    t_list  *b;

    if (ac <= 3)
    {
        ft_putstr_fd("Error\n", 2);
        return(0);
    }
    algo = ft_check_algo_complexity(av);
    a = NULL;
    b = NULL;
    run_sort(&a, &b, algo);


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
    
    
}
