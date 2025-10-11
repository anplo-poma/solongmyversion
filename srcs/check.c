/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xuewang <xuewang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/03 19:14:33 by xuewang           #+#    #+#             */
/*   Updated: 2025/10/03 17:09:55 by xuewang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

void	*ft_check_xpm_loading(void *mlx, char *path, t_game *game)
{
	int		w;
	int		h;
	void	*img;

	img = mlx_xpm_file_to_image(mlx, path, &w, &h);
	if (!img)
	{
		ft_printf("Error: Failed to load %s\n", path);
		ft_free_all(game);
		exit(EXIT_FAILURE);
	}
	if (w != TILE_SIZE || h != TILE_SIZE)
	{
		ft_printf("Error: %s has wrong size (%d x %d, expected %d x %d)\n",
			path, w, h, TILE_SIZE, TILE_SIZE);
		ft_free_all(game);
		exit(EXIT_FAILURE);
	}
	return (img);
}

void	ft_check_parameter(t_game *game)
{
	if (game->map.playernb != 1)
		ft_error_msg("Wrong player number", game);
	if (game->map.exitnb != 1)
		ft_error_msg("Wrong exit number", game);
	if (game->map.coinnb <= 0)
		ft_error_msg("Wrong coin number", game);
}

void	ft_check_map_size(t_game *game)
{
	int	x;
	int	y;
	int	row_len;

	row_len = ft_strlen(game->map.matrix[0]);
	y = 0;
	while (y < game->map.height)
	{
		if ((int)ft_strlen(game->map.matrix[y]) != row_len)
			ft_error_msg("Map is not rectangular", game);
		x = 0;
		while (x < game->map.width)
		{
			if (!ft_strchr("CEP01", game->map.matrix[y][x]))
				ft_error_msg("Invalid Map. Not expected map parameter.", game);
			if (y == 0 || y == game->map.height - 1 || x == 0
				|| x == game->map.width - 1)
			{
				if (game->map.matrix[y][x] != '1')
					ft_error_msg("Map not surrounded by walls", game);
			}
			x++;
		}
		y++;
	}
}

void	ft_count_map_parameters(t_game *game)
{
	int	x;
	int	y;

	y = 0;
	while (y < game->map.height)
	{
		x = 0;
		while (x < game->map.width)
		{
			if (game->map.matrix[y][x] == PLAYER)
			{
				game->map.playernb++;
				game->player.x = x;
				game->player.y = y;
			}
			else if (game->map.matrix[y][x] == COINS)
				game->map.coinnb++;
			else if (game->map.matrix[y][x] == MAP_EXIT)
				game->map.exitnb++;
			x++;
		}
		y++;
	}
	ft_check_parameter(game);
}

int	ft_check_extension(const char *filename)
{
	int			len;
	const char	*mapname;

	if (!filename)
		return (0);
	mapname = ft_strrchr(filename, '/');
	if (mapname)
		mapname++;
	else
		mapname = filename;
	len = ft_strlen(mapname);
	if (len <= 4)
		return (0);
	if (mapname[len - 4] == '.' && mapname[len - 3] == 'b'
		&& mapname[len - 2] == 'e' && mapname[len - 1] == 'r')
		return (1);
	return (0);
}
