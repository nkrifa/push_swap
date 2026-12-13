/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: colinelaurent <colinelaurent@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 18:21:05 by nkrifa            #+#    #+#             */
/*   Updated: 2026/12/13 19:58:36 by colinelaure      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push.h"

int	main(int ac, char **av)
{
    int i = 0;
    va_list	ap;

    if (ac <= 3)
    {
        ft_putstr_fd("Error\n", 2);
        return(0);
    }
    va_start(ap, av[1]);
    ft_check(ap)
    va_end(ap);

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
