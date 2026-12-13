# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: colinelaurent <colinelaurent@student.42    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/12/13 17:31:00 by nkrifa            #+#    #+#              #
#    Updated: 2026/12/13 19:58:32 by colinelaure      ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME		= push_swap

CC			= cc
CFLAGS		= -Wall -Wextra -Werror
RM			= rm -f

# ---------- dossiers des bibliotheques ----------
LIBFT_DIR	= Libft
PRINTF_DIR	= Printf
GNL_DIR		= Gnl

LIBFT		= $(LIBFT_DIR)/libft.a
PRINTF		= $(PRINTF_DIR)/libftprintf.a

INCLUDES	= -I. -I$(LIBFT_DIR) -I$(PRINTF_DIR) -I$(GNL_DIR)

# ---------- sources de push_swap (ajoutez vos fichiers ici) ----------
SRCS		= main.c

# ---------- get_next_line (pas de Makefile : compile ici) ----------
GNL_SRCS	= $(GNL_DIR)/get_next_line.c \
			  $(GNL_DIR)/get_next_line_utils.c

OBJS		= $(SRCS:.c=.o) $(GNL_SRCS:.c=.o)

# ---------- regles ----------
all: libs $(NAME)

# met a jour libft.a et libftprintf.a AVANT de verifier push_swap
libs:
	$(MAKE) -C $(LIBFT_DIR)
	$(MAKE) -C $(PRINTF_DIR)

$(NAME): $(OBJS) $(LIBFT) $(PRINTF)
	$(CC) $(CFLAGS) $(OBJS) $(PRINTF) $(LIBFT) -o $(NAME)

# si on lance directement "make push_swap" et que les .a n'existent pas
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
