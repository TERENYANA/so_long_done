/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yyuskiv <yyuskiv@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/11 17:48:24 by yyuskiv           #+#    #+#             */
/*   Updated: 2026/04/13 03:32:58 by yyuskiv          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	check_filename(char *filename)
{
	int	length;

	length = ft_strlen(filename);
	if (length < 5 || ft_strncmp(filename + length - 4, ".ber", 4) != 0)
	{
		ft_putstr_fd("Error\nMap file must have a '.ber' extension.\n", 1);
		exit(EXIT_FAILURE);
	}
}

static int	render_frame(t_data *data)
{
	put_background(data);
	create_map(data);
	return (0);
}

static void	start_game(t_data *data)
{
	data->mlx = mlx_init();
	if (!data->mlx)
	{
		ft_putstr_fd("Error\nMLX initialisation failed.\n", 1);
		free_all(data);
		exit(EXIT_FAILURE);
	}
	data->win = mlx_new_window(data->mlx, data->size_x, data->size_y,
			"By yyuskiv");
	ft_initializer(data, data->map);
	put_background(data);
	create_map(data);
	mlx_do_sync(data->mlx);
	mlx_hook(data->win, EVENT_WIN_CLOSE, 1L << 2, ft_exit, data);
	mlx_hook(data->win, 12, 0, render_frame, data);
	mlx_key_hook(data->win, ft_key_hook, data);
	mlx_loop(data->mlx);
}

int	main(int argc, char **argv)
{
	t_data	data;
	t_map	map;

	ft_memset(&data, 0, sizeof(t_data));
	ft_memset(&map, 0, sizeof(t_map));
	if (argc != 2)
	{
		ft_putstr_fd("Error\nUsage: ./so_long maps/map.ber\n", 1);
		return (EXIT_FAILURE);
	}
	check_filename(argv[1]);
	window_size(&data, argv);
	map.grid = ft_calloc(data.size_y / IMG_H + 2, sizeof(char *));
	if (!map.grid)
		calloc_failure("Error\nMemory allocation for map grid failed.\n");
	data.map = &map;
	validate_input(&data, argv, argc);
	check_path(&data);
	start_game(&data);
	return (EXIT_SUCCESS);
}
