/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbru.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: colauren <colauren@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 19:09:11 by colauren          #+#    #+#             */
/*   Updated: 2026/11/25 14:14:15 by colauren         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

unsigned int	ft_putnbru(unsigned int n)
{
	int	count;

	count = 0;
	if (n > 9)
		count += ft_putnbru(n / 10);
	ft_putchar((n % 10) + '0');
	count++;
	return (count);
}
