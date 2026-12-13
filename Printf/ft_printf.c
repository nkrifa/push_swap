/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: colauren <colauren@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 11:09:31 by colauren          #+#    #+#             */
/*   Updated: 2026/11/25 14:53:03 by colauren         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	ft_format(char c, va_list *ap)
{
	if (c == 'c')
		return (ft_putchar(va_arg(*ap, int)));
	if (c == '%')
		return (ft_putchar('%'));
	if (c == 's')
		return (ft_putstr(va_arg(*ap, char *)));
	if (c == 'd' || c == 'i')
		return (ft_putnbr(va_arg(*ap, int)));
	if (c == 'u')
		return (ft_putnbru(va_arg(*ap, unsigned int)));
	if (c == 'x' || c == 'X')
		return (ft_puthex(va_arg(*ap, unsigned int), c));
	if (c == 'p')
		return (ft_puthexp(va_arg(*ap, unsigned long), c));
	return (0);
}

int	ft_printf(const char *c, ...)
{
	int		i;
	va_list	ap;
	int		r;

	r = 0;
	va_start(ap, c);
	i = 0;
	if (!c)
		return (-1);
	while (c[i])
	{
		if (c[i] == '%')
			r += ft_format(c[++i], &ap);
		else
			r += ft_putchar(c[i]);
		i++;
	}
	va_end(ap);
	return (r);
}

// int	main(void)
// {
// 	ft_printf("Je suis %s %d", "coline", 5);
// 	return (0);
// }