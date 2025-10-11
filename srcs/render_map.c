/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_map.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xuewang <xuewang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 22:35:33 by xuewang           #+#    #+#             */
/*   Updated: 2025/10/11 17:06:59 by xuewang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

void	ft_load_images(t_game *game)
{
	game->img_wall = ft_check_xpm_loading(game->mlx, "textures/wall.xpm", game);
	game->img_floor = ft_check_xpm_loading(game->mlx,
			"textures/floor.xpm", game);
	game->player.img_up = ft_check_xpm_loading(game->mlx,
			"textures/player_up.xpm", game);
	game->player.img_down = ft_check_xpm_loading(game->mlx,
			"textures/player_down.xpm", game);
	game->player.img_left = ft_check_xpm_loading(game->mlx,
			"textures/player_left.xpm", game);
	game->player.img_right = ft_check_xpm_loading(game->mlx,
			"textures/player_right.xpm", game);
	game->player.current = game->player.img_right;
	game->img_exit_close = ft_check_xpm_loading(game->mlx,
			"textures/exit_close.xpm", game);
	game->img_exit_open = ft_check_xpm_loading(game->mlx,
			"textures/exit_open.xpm", game);
	game->img_exit_current = game->img_exit_close;
	game->img_collect = ft_check_xpm_loading(game->mlx,
			"textures/collect.xpm", game);
}

void	ft_render_tile(t_game *game, char c, int x, int y)
{
	void	*img;

	img = game->img_floor;
	if (c == '1')
		img = game->img_wall;
	else if (c == 'P')
		img = game->player.current;
	else if (c == 'E')
		img = game->img_exit_current;
	else if (c == 'C')
		img = game->img_collect;
	mlx_put_image_to_window(game->mlx, game->win, game->img_floor,
		x * TILE_SIZE, y * TILE_SIZE);
	mlx_put_image_to_window(game->mlx, game->win, img,
		x * TILE_SIZE, y * TILE_SIZE);
}

void	ft_render_map(t_game *game)
{
	int	x;
	int	y;

	y = 0;
	while (y < game->map.height)
	{
		x = 0;
		while (x < game->map.width)
		{
			ft_render_tile(game, game->map.matrix[y][x], x, y);
			x++;
		}
		y++;
	}
}

void	ft_render_hud(t_game *game)
{
	char	*moves;

	mlx_string_put(game->mlx, game->win, 10, 10, 0x00FFFFFF, "movements:");
	moves = ft_itoa(game->movements);
	if (moves)
	{
		mlx_string_put(game->mlx, game->win, 80, 10, 0x00FFFFFF, moves);
		free(moves);
	}
	else
		ft_error_msg("wrong with window words", game);
}

int	ft_exit_game(void *param)
{
	t_game	*game;

	game = (t_game *)param;
	mlx_destroy_window(game->mlx, game->win);
	exit(0);
	return (0);
}
