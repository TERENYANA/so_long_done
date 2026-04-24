/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yyuskiv <yyuskiv@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/13 04:05:30 by yyuskiv           #+#    #+#             */
/*   Updated: 2026/04/13 04:05:35 by yyuskiv          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

# include "libft/gnl/get_next_line/get_next_line.h"
# include "libft/libft.h"
# include "minilibx-linux/mlx.h"
# include <fcntl.h>
# include <stdio.h>
# include <stdlib.h>

int			ft_printf(const char *format, ...);

# define IMG_W 32
# define IMG_H 32

# define KEY_ESC 65307
# define KEY_W 119
# define KEY_A 97
# define KEY_S 115
# define KEY_D 100
# define KEY_UP 65362
# define KEY_LEFT 65361
# define KEY_DOWN 65364
# define KEY_RIGHT 65363

# define DIR_UP -1
# define DIR_DOWN 1
# define DIR_LEFT -1
# define DIR_RIGHT 1

# define EVENT_KEY_PRESS 2
# define EVENT_WIN_CLOSE 17

typedef struct s_img
{
	void	*player_up;
	void	*player_left;
	void	*player_right;
	void	*player_down;
	void	*background;
	void	*wall;
	void	*collectable;
	void	*exit_img;
}			t_img;

typedef struct s_map
{
	char	**grid;
	int		cursor_x;
	int		cursor_y;
	int		hearts;
}			t_map;

typedef struct s_data
{
	void	*mlx;
	void	*win;
	int		size_x;
	int		size_y;
	int		player_x;
	int		player_y;
	int		moves;
	int		collected;
	t_map	*map;
	t_img	*img;
}			t_data;

void		window_size(t_data *data, char **argv);
void		create_map(t_data *data);
void		put_background(t_data *data);
void		put_object(t_data *data, void *img);
void		put_player(t_data *data);
void		validate_input(t_data *data, char **argv, int argc);
int			read_map_from_file(t_data *data, char *filepath);
void		check_path(t_data *data);
void		check_collectibles_without_exit(t_data *data);
void		run_bfs(t_data *data, char **grid);
char		**copy_grid(t_data *data);
void		ft_move(t_data *data, char axis, int direction);
int			ft_key_hook(int keycode, t_data *data);
void		free_all(t_data *data);
void		ft_initializer(t_data *data, t_map *map);
void		winner(t_data *data);
void		handle_error(t_data *data, char *message, int free_map);
int			ft_exit(t_data *data);
void		free_grid(char ***grid);
void		find_player_position(t_data *data);
void		calloc_failure(char *message);

#endif