/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_puthexp.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: colauren <colauren@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 13:08:27 by colauren          #+#    #+#             */
/*   Updated: 2026/11/25 14:13:58 by colauren         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_puthexp(unsigned long n, char c)
{
	int	res;

	res = 0;
	if (!n)
		return (ft_putstr("(nil)"));
	res = (ft_putstr("0x") + ft_puthex(n, c));
	return (res);
}
