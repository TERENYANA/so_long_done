/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_map.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yyuskiv <yyuskiv@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/11 15:56:01 by yyuskiv           #+#    #+#             */
/*   Updated: 2026/04/12 18:00:41 by yyuskiv          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	read_map_from_file(t_data *data, char *filepath)
{
	int		fd;
	int		row;
	char	*line;

	fd = open(filepath, O_RDONLY);
	if (fd < 0)
		handle_error(data, "Error\nCannot open map file.", 1);
	row = 0;
	line = get_next_line(fd);
	while (line)
	{
		if (ft_strlen(line) > 0 && line[ft_strlen(line) - 1] == '\n')
			line[ft_strlen(line) - 1] = '\0';
		if (ft_strlen(line) > 0)
		{
			data->map->grid[row] = line;
			row++;
		}
		else
			free(line);
		line = get_next_line(fd);
	}
	close(fd);
	data->size_y = row * IMG_H;
	return (row);
}
