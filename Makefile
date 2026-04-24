# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: yyuskiv <yyuskiv@student.42.fr>            +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/04/11 17:48:34 by yyuskiv           #+#    #+#              #
#    Updated: 2026/04/12 20:32:25 by yyuskiv          ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME        = so_long
CC          = cc
CFLAGS      = -Wall -Wextra -Werror -g

# ── Paths ──────────────────────────────────────────────────────────────────── #
MLX_PATH    = minilibx-linux/
LIBFT_PATH  = libft/
GNL_PATH    = libft/gnl/get_next_line/
PRINTF_PATH = libft/ft_printf/

# ── Libraries ──────────────────────────────────────────────────────────────── #
MLX_LIB     = $(MLX_PATH)libmlx.a
MLX_FLAGS   = -Lminilibx-linux -lmlx -lXext -lX11 -lm -lz
LIBFT_LIB   = $(LIBFT_PATH)libft.a

# ── Sources ────────────────────────────────────────────────────────────────── #
CFILES      = main.c             \
              error.c            \
              initializer.c      \
              key_hook.c         \
              map.c              \
              move.c             \
              validate_input.c   \
              read_map.c         \
              place_images.c     \
              victory.c          \
              check_valid_path.c \
              check_path_exit.c  \
              bfs.c              \
              helpers.c          \
              $(GNL_PATH)get_next_line.c       \
              $(GNL_PATH)get_next_line_utils.c \
              $(LIBFT_PATH)ft_so_long_utils.c  \
              $(PRINTF_PATH)ft_printf.c        \
              $(PRINTF_PATH)ft_printf_args.c   \
              $(PRINTF_PATH)ft_printf_args2.c  \
              $(PRINTF_PATH)ft_printf_utils.c

OBJECTS     = $(CFILES:.c=.o)

GREEN       = \033[0;32m
YELLOW      = \033[0;33m
RESET       = \033[0m

all: subsystems $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) -Iminilibx-linux -I$(LIBFT_PATH) -I$(GNL_PATH) -I$(PRINTF_PATH) -c -o $@ $<

subsystems:
	@make -C $(MLX_PATH) all
	@make -C $(LIBFT_PATH) all

$(NAME): $(OBJECTS)
	$(CC) $(CFLAGS) $(OBJECTS) $(LIBFT_LIB) $(MLX_FLAGS) -o $(NAME)
	@echo "$(GREEN)✓ $(NAME) compiled$(RESET)"

clean:
	@make -C $(MLX_PATH) clean
	@make -C $(LIBFT_PATH) clean
	@find . -name "*.o" -delete
	@echo "$(YELLOW)Object files removed$(RESET)"

fclean: clean
	@make -C $(LIBFT_PATH) fclean
	@rm -f $(NAME)
	@echo "$(YELLOW)$(NAME) removed$(RESET)"

re: fclean all

.PHONY: all clean fclean re subsystems