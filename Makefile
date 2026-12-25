# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: oanajbou <marvin@42.fr>                    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/12/15 16:11:04 by oanajbou          #+#    #+#              #
#    Updated: 2026/12/15 16:11:25 by oanajbou         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME		= push_swap
BONUS		= checker

CC		= cc
CFLAGS		= -Wall -Wextra -Werror -Iinclude -Ibonus

SHARED_SRCS	= src/parse.c \
		  src/parse_utils.c \
		  src/output.c \
		  src/utils.c \
		  src/init.c \
		  src/ops/op_push.c \
		  src/ops/op_swap.c \
		  src/ops/op_rotate.c \
		  src/ops/op_reverse_rotate.c \
		  src/strategy/strategy_utils.c \
		  src/strategy/sort_simple.c \
		  src/strategy/sort_medium.c

MANDATORY_SRCS	= src/main.c \
		  src/bench.c \
		  src/strategy/sort_complex.c \
		  src/strategy/sort_adaptive.c

BONUS_SRCS	= bonus/checker_bonus.c \
		  bonus/checker_utils_bonus.c

SHARED_OBJS	= $(SHARED_SRCS:.c=.o)
MANDATORY_OBJS	= $(MANDATORY_SRCS:.c=.o)
BONUS_OBJS	= $(BONUS_SRCS:.c=.o)

all: $(NAME)

$(NAME): $(SHARED_OBJS) $(MANDATORY_OBJS)
	$(CC) $(CFLAGS) $(SHARED_OBJS) $(MANDATORY_OBJS) -o $(NAME)

bonus: $(BONUS)

$(BONUS): $(SHARED_OBJS) $(BONUS_OBJS)
	$(CC) $(CFLAGS) $(SHARED_OBJS) $(BONUS_OBJS) -o $(BONUS)

%.o: %.c include/push_swap.h bonus/checker_bonus.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(SHARED_OBJS) $(MANDATORY_OBJS) $(BONUS_OBJS)

fclean: clean
	rm -f $(NAME) $(BONUS)

re: fclean all

.PHONY: all bonus clean fclean re
