/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xuewang <xuewang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/10 21:44:11 by xuewang           #+#    #+#             */
/*   Updated: 2025/09/26 21:48:04 by xuewang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

void	ft_free_matrix(char **matrix)
{
	int	i;

	if (!matrix)
		return ;
	i = 0;
	while (matrix[i])
	{
		free(matrix[i]);
		i++;
	}
	free(matrix);
}

void	ft_set_null(t_game *game)
{
	game->img_wall = NULL;
	game->img_floor = NULL;
	game->img_exit_close = NULL;
	game->img_exit_open = NULL;
	game->img_exit_current = NULL;
	game->img_collect = NULL;
	game->player.img_up = NULL;
	game->player.img_down = NULL;
	game->player.img_left = NULL;
	game->player.img_right = NULL;
}

void	ft_free_images(t_game *game)
{
	if (!game || !game->mlx)
		return ;
	if (game->img_wall)
		mlx_destroy_image(game->mlx, game->img_wall);
	if (game->img_floor)
		mlx_destroy_image(game->mlx, game->img_floor);
	if (game->img_exit_close)
		mlx_destroy_image(game->mlx, game->img_exit_close);
	if (game->img_exit_open)
		mlx_destroy_image(game->mlx, game->img_exit_open);
	if (game->img_collect)
		mlx_destroy_image(game->mlx, game->img_collect);
	if (game->player.img_up)
		mlx_destroy_image(game->mlx, game->player.img_up);
	if (game->player.img_down)
		mlx_destroy_image(game->mlx, game->player.img_down);
	if (game->player.img_left)
		mlx_destroy_image(game->mlx, game->player.img_left);
	if (game->player.img_right)
		mlx_destroy_image(game->mlx, game->player.img_right);
	ft_set_null(game);
}

void	ft_free_all(t_game *game)
{
	if (!game)
		return ;
	if (game->map.matrix)
	{
		ft_free_matrix(game->map.matrix);
		game->map.matrix = NULL;
	}
	if (game->mlx)
		ft_free_images(game);
	if (game->win)
	{
		mlx_destroy_window(game->mlx, game->win);
		game->win = NULL;
	}
	if (game->mlx)
	{
		mlx_destroy_display(game->mlx);
		free(game->mlx);
		game->mlx = NULL;
	}
}
