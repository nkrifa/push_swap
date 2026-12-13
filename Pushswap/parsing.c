/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: colinelaurent <colinelaurent@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 19:18:06 by colinelaure       #+#    #+#             */
/*   Updated: 2026/12/13 19:57:46 by colinelaure      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push.h"
    // ________________
    //      Parsing
    // ________________
        // fonction qui check si le av[1] commence par -- 
        //      si oui et apres = simple/medium/complex/adaptative on appelle le bon algo
        
        // liste argument variadique pour recup les nombres;
        
        // si c'est pas des nombres ou --, verifier que c'est pas un fichier 
        //      si fichier faut get next line pour recup les nombres
        
        // on verifie que touts les arguments soient de nombres, uniques et valables
int ft_check(va_list ap)
{
    char  *str;
    
    str = va_arg(*ap, char *);
    if (str[0] == '-' && str[1] == '-')
    {
        if (!ft_strcmp(str, "--simple") || !ft_strcmp(str, "--medium") || !ft_strcmp(str, "--complex") || !ft_strcmp(str, "--adaptative")) 
        {
            ft_putstr("Error")
        }
    }
    while (ap)
    {
        if
    }
}

int ft_parse(, ...)
{
    
}