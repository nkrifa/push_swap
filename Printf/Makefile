# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: colauren <colauren@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/11/02 12:28:08 by colauren          #+#    #+#              #
#    Updated: 2026/11/24 19:24:02 by colauren         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

CC		= cc
CFLAGS	= -Wall -Wextra -Werror
RM		= rm -f
SRCS	=	ft_printf.c \
			ft_putchar.c \
			ft_puthex.c \
			ft_puthexp.c \
			ft_putnbr.c \
			ft_putstr.c \
			ft_putnbru.c
			
OBJS	= $(SRCS:.c=.o)
NAME	= libftprintf.a

all: $(NAME)

$(NAME):	$(OBJS)
			ar rcs $(NAME) $(OBJS)

%.o: %.c ft_printf.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re