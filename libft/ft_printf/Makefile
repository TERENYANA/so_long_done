# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: yyuskiv <yyuskiv@student.42.fr>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/01/12 00:35:49 by yyuskiv           #+#    #+#              #
#    Updated: 2026/04/12 19:04:34 by yyuskiv          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = libftprintf.a

CC = cc
CFLAGS = -Wall -Wextra -Werror
AR = ar rcs
RM = rm -f

SRCS = printf.c \
       printf_utils.c \
       printf_args.c \
       printf_args2.c

SRCS_BONUS = printf_bonus.c \
             printf_utils.c \
             printf_bonus_parse.c \
             printf_bonus_utils.c \
             printf_bonus_utils2.c \
             printf_bonus_numbers.c \
             printf_bonus_print.c \
             printf_bonus_print2.c

OBJS = $(SRCS:.c=.o)
OBJS_BONUS = $(SRCS_BONUS:.c=.o)


all: $(NAME)

$(NAME): $(OBJS)
	@$(AR) $(NAME) $(OBJS)
	
bonus: $(OBJS_BONUS)
	@$(AR) $(NAME) $(OBJS_BONUS)
	
%.o: %.c printf.h
	@$(CC) $(CFLAGS) -c $< -o $@

clean:
	@$(RM) $(OBJS) $(OBJS_BONUS)

fclean: clean
	@$(RM) $(NAME)

re: fclean all

test: $(NAME)
	@$(CC) $(CFLAGS) test.c -L. -lftprintf -o test

test_bonus: bonus
	@$(CC) $(CFLAGS) test_bonus.c -L. -lftprintf -o test_bonus

.PHONY: all bonus clean fclean re test test_bonus
