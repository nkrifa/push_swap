/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcat.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: colauren <colauren@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/03 19:30:22 by colauren          #+#    #+#             */
/*   Updated: 2026/11/20 13:19:00 by colauren         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t	ft_strlcat(char *dst, const char *src, size_t size)
{
	size_t	i;
	size_t	tmp;
	size_t	res;

	i = 0;
	tmp = ft_strlen(dst);
	res = ft_strlen(dst) + ft_strlen(src);
	if (size <= ft_strlen(dst))
		return (ft_strlen(src) + size);
	while (i + tmp < size - 1 && src[i])
	{
		dst[tmp + i] = src[i];
		i++;
	}
	dst[tmp + i] = '\0';
	return (res);
}

// #include <stdio.h>
// #include <string.h>
// int main()
// {
//     char dest[30];
//     char *src = "wueyfgwiuygf";
//     //printf("%s\n", strlcat(dest, src, -1));
//     printf("%s\n", ft_strlcat(dest , src, -1));
// }