/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: colinelaurent <colinelaurent@student.42    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 18:31:00 by nkrifa            #+#    #+#             */
/*   Updated: 2026/12/13 20:22:18 by colinelaure      ###   ########.fr       */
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

typedef struct	s_pile
{
	int				value;
	struct s_pile	*next;
}	t_pile;

typedef enum e_algo
{
	SIMPLE,
	MEDIUM,
	COMPLEX,
	ADAPTIVE,
	ALGO_COUNT
}	t_algo;

typedef void	(*t_sort)(t_list **a, t_list **b);

int     ft_check_algo_complexity(char **av, int position);

void	run_sort(t_list **a, t_list **b, t_algo algo);
void	sort_simple(t_list **a, t_list **b);
void	sort_medium(t_list **a, t_list **b);
void	sort_complex(t_list **a, t_list **b);
void	sort_adaptive(t_list **a, t_list **b);


#endif

