# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: yyuskiv <yyuskiv@student.42.fr>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/01/06 08:32:11 by yyuskiv           #+#    #+#              #
#    Updated: 2026/01/09 10:00:17 by yyuskiv          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME        = get_next_line.a
CC          = cc
CFLAGS      = -Wall -Wextra -Werror
BUFFER_SIZE = 42

SRCS        = get_next_line.c get_next_line_utils.c
BONUS_SRCS  = get_next_line_bonus.c get_next_line_utils_bonus.c

OBJS        = $(SRCS:.c=.o)
BONUS_OBJS  = $(BONUS_SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	ar rcs $(NAME) $(OBJS)

bonus: $(BONUS_OBJS)
	ar rcs $(NAME) $(BONUS_OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -D BUFFER_SIZE=$(BUFFER_SIZE) -c $< -o $@

clean:
	rm -f $(OBJS) $(BONUS_OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all bonus clean fclean re