/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkrifa <nkrifa@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 18:31:00 by nkrifa            #+#    #+#             */
/*   Updated: 2026/12/19 04:31:59 by nkrifa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_H
# define PUSH_H

# include <stdio.h>
# include <unistd.h>
# include <stddef.h>
# include <stdarg.h>
# include <stdlib.h>
# include <limits.h>
# include "ft_printf.h"
# include "libft.h"

typedef struct s_pile
{
	int				value;
	int				index;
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

typedef void	(*t_sort)(t_pile **a, t_pile **b);

void	ft_error(t_pile **a, char **params, char *str);
void	ft_free_tab(char **av);
char	**ft_copy_without_first(char **av, int ac);

void	ft_parsing(char **params, t_pile **a, t_algo *algo);
int		ft_check_bench(char **params);
int		ft_check_options(char **params);
int		ft_check_algo_complexity(char **params, int bench_bool);

void	ft_parse_numbers(char **params, t_pile **a);
int		ft_check_number(char *nbr);
long	ft_atol(char *nbr);
void	ft_check_duplicates(char **params, t_pile **a);
char	*ft_join_in_one(char **params, int start);

t_pile	*ft_pilenew(int value);
void	ft_pileadd_back(t_pile **a, t_pile *new);
void	ft_pileclear(t_pile **lst);

int		is_sorted(t_pile *pile);
void	run_sort(t_pile **a, t_pile **b, t_algo algo);
void	sort_simple(t_pile **a, t_pile **b);
void	sort_medium(t_pile **a, t_pile **b);
void	sort_complex(t_pile **a, t_pile **b);
void	sort_adaptive(t_pile **a, t_pile **b);

//  ---------- debug (a retirer avant le rendu) ----------
void	ft_debug_print(t_pile *a, t_pile *b, t_algo algo, int bench);
void	ft_debug_sort(t_pile **a, t_pile **b);

void	swap_col(t_pile **col, char *str);
void	swap_both(t_pile **a, t_pile **b);
void	push_a(t_pile **a, t_pile **b);
void	push_b(t_pile **a, t_pile **b);
void	rotate_col(t_pile **col, char *str);
void	rotate_both(t_pile **a, t_pile **b);
void	reverse_rotate_col(t_pile **col, char *str);
void	reverse_rotate_both(t_pile **a, t_pile **b);
void	rotate_b(t_pile **b);
void	rotate_a(t_pile **a);
void	index_pile(t_pile *pile);
int		pile_size(t_pile *pile);

#endif
