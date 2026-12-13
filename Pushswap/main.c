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
    int i = 0;

    if (ac <= 3)
    {
        ft_putstr_fd("Error\n", 2);
        return(0);
    }
    if (ft_check(av[1]) == 1)
    {
        sort_simple()
    }
    if (ft_check(av[1]) == 2)
    {
        sort_medium()
    }
    if (ft_check(av[1]) == 3)
    {
        sort_complex()
    }
    if (ft_check(av[1]) == 4)
    {
        sort_adaptative()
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
    
    
}
