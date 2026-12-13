/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: colauren <colauren@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/06 20:24:38 by colauren          #+#    #+#             */
/*   Updated: 2026/11/24 19:29:15 by colauren         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

long int	ft_putnbr(int n)
{
	int	sign;
	int	count;

	sign = 0;
	count = 0;
	if (n == -2147483648)
		return (write(1, "-2147483648", 11));
	if (n < 0)
	{
		ft_putchar('-');
		n = -n;
		sign = 1;
	}
	if (n > 9)
		count += ft_putnbr(n / 10);
	ft_putchar((n % 10) + '0');
	count++;
	return (count + sign);
}
