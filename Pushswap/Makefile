# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: colinelaurent <colinelaurent@student.42    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/12/13 17:31:00 by nkrifa            #+#    #+#              #
#    Updated: 2026/12/19 20:43:21 by colinelaure      ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME		= push_swap

CC			= cc
CFLAGS		= -Wall -Wextra -Werror
RM			= rm -f

LIBFT_DIR	= ../Libft
PRINTF_DIR	= ../Printf
GNL_DIR		= ../Gnl

LIBFT		= $(LIBFT_DIR)/libft.a
PRINTF		= $(PRINTF_DIR)/libftprintf.a

INCLUDES	= -I. -I$(LIBFT_DIR) -I$(PRINTF_DIR) -I$(GNL_DIR)

SRCS		= main.c \
			  sort.c \
			  sort_utils.c \
			  sort_simple.c \
			  sort_medium.c \
			  errors.c \
			  parsing_options.c \
			  parsing_numbers.c \
			  parsing_join.c \
			  pile_utils.c \
			  debug.c \
			  operations_0.c \
			  operations_1.c \
			  bench.c \

GNL_SRCS	= $(GNL_DIR)/get_next_line.c \
			  $(GNL_DIR)/get_next_line_utils.c

OBJS		= $(SRCS:.c=.o) $(GNL_SRCS:.c=.o)

all: libs $(NAME)

libs:
	$(MAKE) -C $(LIBFT_DIR)
	$(MAKE) -C $(PRINTF_DIR)

$(NAME): $(OBJS) $(LIBFT) $(PRINTF)
	$(CC) $(CFLAGS) $(OBJS) $(PRINTF) $(LIBFT) -o $(NAME)

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

$(PRINTF):
	$(MAKE) -C $(PRINTF_DIR)

%.o: %.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	$(RM) $(OBJS)
	$(MAKE) -C $(LIBFT_DIR) clean
	$(MAKE) -C $(PRINTF_DIR) clean

fclean: clean
	$(RM) $(NAME)
	$(MAKE) -C $(LIBFT_DIR) fclean
	$(MAKE) -C $(PRINTF_DIR) fclean

re: fclean all

.PHONY: all libs clean fclean re
