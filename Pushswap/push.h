/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: colinelaurent <colinelaurent@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 18:31:00 by nkrifa            #+#    #+#             */
/*   Updated: 2026/12/13 19:51:51 by colinelaure      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_H
# define PUSH_H

# include <stdio.h>
# include <unistd.h>
# include <stddef.h>
# include <stdarg.h>
# include <stdlib.h>
# include "ft_printf.h"
# include "libft.h"


typedef struct s_list
{
	void			*content;
	struct s_list	*next;
}	t_list;

int ft_check(va_list ap);


#endif

