/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkrifa <nkrifa@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/02 15:28:43 by colauren          #+#    #+#             */
/*   Updated: 2026/12/20 05:16:45 by nkrifa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push.h"

double	ft_disorder(t_pile *pile)
{
	t_pile	*cur;
	t_pile	*tmp;
	double	error;
	double	peer;

	cur = pile;
	error = 0;
	peer = 0;
	while (cur)
	{
		tmp = cur->next;
		while (tmp)
		{
			if (tmp->value < cur->value)
				error++;
			peer++;
			tmp = tmp->next;
		}
		cur = cur->next;
	}
	if (peer == 0)
		return (0);
	return (error / peer);
}

static void	print_disorder(double disorder)
{
	int	percent;

	percent = (int)(disorder * 10000 + 0.5);
	ft_putstr_fd("[bench] disorder: ", 2);
	ft_putnbr_fd(percent / 100, 2);
	ft_putchar_fd('.', 2);
	ft_putchar_fd(percent % 100 / 10 + '0', 2);
	ft_putchar_fd(percent % 10 + '0', 2);
	ft_putstr_fd("%\n", 2);
}

void	print_bench(t_bench *bench)
{
	const char	*name[11] = {"sa", "sb", "ss", "pa", "pb", "ra",
		"rb", "rr", "rra", "rrb", "rrr"};
	int			i;

	print_disorder(bench->disorder);
	ft_putstr_fd("[bench] strategy: ", 2);
	ft_putstr_fd(bench->strategy, 2);
	ft_putstr_fd("\n[bench] total_ops: ", 2);
	ft_putnbr_fd(bench->total, 2);
	i = 0;
	while (i < 11)
	{
		if (i == 0 || i == 5)
			ft_putstr_fd("\n[bench]", 2);
		ft_putchar_fd(' ', 2);
		ft_putstr_fd((char *)name[i], 2);
		ft_putstr_fd(": ", 2);
		ft_putnbr_fd(bench->count[i], 2);
		i++;
	}
	ft_putchar_fd('\n', 2);
}
