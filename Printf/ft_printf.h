/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nkrifa <nkrifa@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 18:14:27 by colauren          #+#    #+#             */
/*   Updated: 2026/12/16 16:02:44 by nkrifa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <stddef.h>
# include <stdlib.h>
# include <string.h>
# include <unistd.h>

int					ft_printf(const char *c, ...);
int					ft_putchar(char c);
int					ft_putstr(char *s);
int					ft_puthex(unsigned long n, char c);
int					ft_puthexp(unsigned long n, char c);
long int			ft_putnbr(int n);
unsigned int		ft_putnbru(unsigned int n);

#endif