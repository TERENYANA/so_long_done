/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   initializer.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yyuskiv <yyuskiv@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/11 17:48:07 by yyuskiv           #+#    #+#             */
/*   Updated: 2026/04/13 03:52:33 by yyuskiv          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	load_player_textures(t_data *data)
{
	int	w;
	int	h;

	data->img->player_left = mlx_xpm_file_to_image(data->mlx,
			"./textures/ship_left.xpm", &w, &h);
	data->img->player_down = mlx_xpm_file_to_image(data->mlx,
			"./textures/ship_down.xpm", &w, &h);
	data->img->player_right = mlx_xpm_file_to_image(data->mlx,
			"./textures/ship_right.xpm", &w, &h);
	if (!data->img->player_left || !data->img->player_down
		|| !data->img->player_right)
		handle_error(data, "Error\nPlayer texture not found", 1);
}

static void	load_map_textures(t_data *data)
{
	int	w;
	int	h;

	data->img->background = mlx_xpm_file_to_image(data->mlx,
			"./textures/background.xpm", &w, &h);
	data->img->wall = mlx_xpm_file_to_image(data->mlx, "./textures/wall.xpm",
			&w, &h);
	data->img->collectable = mlx_xpm_file_to_image(data->mlx,
			"./textures/collectable.xpm", &w, &h);
	data->img->exit_img = mlx_xpm_file_to_image(data->mlx,
			"./textures/exit.xpm", &w, &h);
	if (!data->img->background || !data->img->wall || !data->img->collectable
		|| !data->img->exit_img)
		handle_error(data, "Error\nMap texture not found", 1);
}

void	ft_initializer(t_data *data, t_map *map)
{
	int		w;
	int		h;
	t_img	*img;

	data->map = map;
	img = malloc(sizeof(t_img));
	if (!img)
	{
		ft_putstr_fd("Error\nMalloc failed.\n", 1);
		free_all(data);
		exit(EXIT_FAILURE);
	}
	data->img = img;
	data->img->player_up = mlx_xpm_file_to_image(data->mlx,
			"./textures/ship_up.xpm", &w, &h);
	if (!data->img->player_up)
		handle_error(data, "Error\nPlayer up texture not found", 1);
	load_player_textures(data);
	load_map_textures(data);
	data->moves = 0;
	data->collected = 0;
}
