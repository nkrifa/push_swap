/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memset.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: colauren <colauren@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/03 13:51:34 by colauren          #+#    #+#             */
/*   Updated: 2026/11/17 11:46:25 by colauren         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memset(void *s, int c, size_t n)
{
	size_t			len;
	unsigned char	*tmp;

	len = 0;
	tmp = (unsigned char *)s;
	while (len < n)
	{
		tmp[len] = (unsigned char)c;
		len++;
	}
	return ((void *)tmp);
}
