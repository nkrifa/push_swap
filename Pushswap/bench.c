/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkrifa <nkrifa@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/02 15:28:43 by colauren          #+#    #+#             */
/*   Updated: 2026/12/19 22:38:26 by nkrifa           ###   ########.fr       */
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

// reste a coder pour print bench 
void    print_bench(t_bench *bench, double disorder)
{
        (void)bench;
        (void)disorder;

//      // MODELE A PRINT //
// [bench] disorder: 49.93%
// [bench] strategy: Adaptive / O(n√n)
// [bench] total_ops: 7997
// [bench] sa: 0 sb: 0 ss: 0 pa: 500 pb: 500
// [bench] ra: 4840 rb: 1098 rr: 0 rra: 0 rrb: 1059 rrr: 0
}
