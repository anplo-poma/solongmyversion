/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xuewang <xuewang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/03 15:19:06 by xuewang           #+#    #+#             */
/*   Updated: 2025/09/26 22:47:20 by xuewang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

void	ft_set_player_direction(t_game *game, int keycode)
{
	if (keycode == KEY_W || keycode == KEY_UP)
	{
		game->player.current = game->player.img_up;
		game->player.direction = 0;
	}
	else if (keycode == KEY_S || keycode == KEY_DOWN)
	{
		game->player.current = game->player.img_down;
		game->player.direction = 1;
	}
	else if (keycode == KEY_A || keycode == KEY_LEFT)
	{
		game->player.current = game->player.img_left;
		game->player.direction = 2;
	}
	else if (keycode == KEY_D || keycode == KEY_RIGHT)
	{
		game->player.current = game->player.img_right;
		game->player.direction = 3;
	}
}

void	ft_get_new_position(t_game *game, int keycode, int *new_x, int *new_y)
{
	*new_x = game->player.x;
	*new_y = game->player.y;
	if (keycode == KEY_W || keycode == KEY_UP)
		(*new_y)--;
	else if (keycode == KEY_S || keycode == KEY_DOWN)
		(*new_y)++;
	else if (keycode == KEY_A || keycode == KEY_LEFT)
		(*new_x)--;
	else if (keycode == KEY_D || keycode == KEY_RIGHT)
		(*new_x)++;
}

int	ft_deal_parameters(t_game *game, char next_tile, int new_x, int new_y)
{
	if (next_tile == '1')
	{
		ft_printf("Blocked by wall!\n");
		return (0);
	}
	if (next_tile == 'E')
	{
		if (game->map.coinnb != 0)
		{
			ft_printf("Exit found, but still %d coins left!\n",
				game->map.coinnb);
			return (0);
		}
		else
			ft_victory(game);
	}
	if (next_tile == 'C')
	{
		ft_printf("Coin eaten at (%d,%d)\n", new_x, new_y);
		game->map.coinnb--;
		game->map.matrix[new_y][new_x] = '0';
		if (game->map.coinnb == 0)
			game->img_exit_current = game->img_exit_open;
	}
	return (1);
}

void	ft_player_move(t_game *game, int new_x, int new_y)
{
	int		old_x;
	int		old_y;
	char	next_tile;

	old_x = game->player.x;
	old_y = game->player.y;
	next_tile = game->map.matrix[new_y][new_x];
	if (!ft_deal_parameters(game, next_tile, new_x, new_y))
		return ;
	game->map.matrix[old_y][old_x] = '0';
	game->map.matrix[new_y][new_x] = 'P';
	game->player.x = new_x;
	game->player.y = new_y;
	if (!((new_x == old_x) && (new_y == old_y)))
	{
		game->movements++;
		ft_printf("movements: %d\n", game->movements);
	}
	ft_render_map(game);
	ft_render_hud(game);
}

int	ft_handle_input(int keycode, t_game *game)
{
	int	new_x;
	int	new_y;

	if (keycode == KEY_Q || keycode == KEY_ESC)
		ft_close_game(game);
	else
	{
		ft_set_player_direction(game, keycode);
		ft_get_new_position(game, keycode, &new_x, &new_y);
		ft_player_move(game, new_x, new_y);
	}
	return (0);
}
