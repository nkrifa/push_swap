/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putstr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: colauren <colauren@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/06 20:09:55 by colauren          #+#    #+#             */
/*   Updated: 2026/11/24 19:29:16 by colauren         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_putstr(char *s)
{
	int	i;
	int	r;

	if (!s)
		return (write(1, "(null)", 6));
	i = 0;
	r = 0;
	while (s[i])
	{
		r += ft_putchar(s[i]);
		i++;
	}
	return (r);
}
