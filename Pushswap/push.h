/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkrifa <nkrifa@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 18:31:00 by nkrifa            #+#    #+#             */
/*   Updated: 2026/12/19 15:36:11 by nkrifa           ###   ########.fr       */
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

void	ft_parsing(char **params, t_pile **a, t_algo *algo);
int		ft_check_bench(char **params);
int		ft_check_options(char **params);
int		ft_check_algo_complexity(char **params, int bench_bool);

void	ft_parse_numbers(char **params, t_pile **a);
int		ft_check_number(char *nbr);
long	ft_atol(char *nbr);
void	ft_check_duplicates(char **params, t_pile **a);

char	*ft_join_in_one(char **params, int start);

void	ft_error(t_pile **a, char **params, char *str);
void	ft_free_tab(char **av);
char	**ft_copy_without_first(char **av, int ac);

t_pile	*ft_pilenew(int value);
void	ft_pileadd_back(t_pile **a, t_pile *new);
void	ft_pileclear(t_pile **lst);
int		pile_size(t_pile *pile);

void	rotate_pile(t_pile **pile, char *str);
void	rotate_both(t_pile **a, t_pile **b);
void	reverse_rotate_pile(t_pile **pile, char *str);
void	reverse_rotate_both(t_pile **a, t_pile **b);
void	ft_pileadd_front(t_pile **pile, t_pile *new);

void	swap_pile(t_pile **pile, char *str);
void	swap_both(t_pile **a, t_pile **b);
void	push_pile(t_pile **dest, t_pile **src, char *str);
t_pile	*ft_pile_pop(t_pile **pile);

void	run_sort(t_pile **a, t_pile **b, t_algo algo);
void	index_pile(t_pile *pile);
int		is_sorted(t_pile *pile);
void	sort_complex(t_pile **a, t_pile **b);
void	sort_adaptive(t_pile **a, t_pile **b);

void	bring_to_top(t_pile **pile, int pos, char *r, char *rr);
int		ft_position_index(t_pile *pile, int index);
int		ft_position_value(t_pile *pile, int min);
void	ft_sort_three(t_pile **a);
void	ft_sort_five(t_pile **a, t_pile **b);

int		find_min(t_pile *pile);
void	sort_simple(t_pile **a, t_pile **b);

int		chunk_size(int size);
void	push_chunks(t_pile **a, t_pile **b);
void	push_back_max(t_pile **a, t_pile **b);
void	sort_medium(t_pile **a, t_pile **b);

void	ft_debug_print(t_pile *a, t_pile *b, t_algo algo, int bench);
void	ft_debug_sort(t_pile **a, t_pile **b);

#endif
