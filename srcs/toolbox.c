/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   toolbox.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xuewang <xuewang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/26 19:11:24 by xuewang           #+#    #+#             */
/*   Updated: 2025/09/26 22:50:05 by xuewang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

int	ft_is_empty_line(char *line)
{
	int	i;

	i = 0;
	while (line[i] && (line[i] == ' ' || line[i] == '\t' || line[i] == '\n'))
		i++;
	return (line[i] == '\0');
}

void	ft_init_struct(t_game *game)
{
	game->mlx = NULL;
	game->win = NULL;
	game->movements = 0;
	game->map.matrix = NULL;
	game->map.width = 0;
	game->map.height = 0;
	game->map.playernb = 0;
	game->map.exitnb = 0;
	game->map.coinnb = 0;
	game->player.x = -1;
	game->player.y = -1;
	game->player.direction = 0;
	game->player.img_up = NULL;
	game->player.img_down = NULL;
	game->player.img_left = NULL;
	game->player.img_right = NULL;
	game->player.current = NULL;
	game->img_wall = NULL;
	game->img_floor = NULL;
	game->img_exit_open = NULL;
	game->img_exit_close = NULL;
	game->img_exit_current = NULL;
	game->img_collect = NULL;
}

int	ft_init_mlx(t_game *game)
{
	game->mlx = mlx_init();
	if (!game->mlx)
	{
		ft_printf("mlx_init failed\n");
		return (1);
	}
	game->win = mlx_new_window(
			game->mlx,
			game->map.width * TILE_SIZE,
			game->map.height * TILE_SIZE,
			"so_long");
	if (!game->win)
	{
		ft_printf("mlx_new_window failed\n");
		return (1);
	}
	return (0);
}

char	*strjoin_core(const char *s1, const char *s2)
{
	size_t	len1;
	size_t	len2;
	char	*joined;
	char	*p;

	len1 = 0;
	len2 = 0;
	while (s1 && s1[len1])
		len1++;
	while (s2 && s2[len2])
		len2++;
	joined = malloc(len1 + len2 + 1);
	if (!joined)
		return (NULL);
	p = joined;
	if (s1)
		while (len1--)
			*p++ = *s1++;
	if (s2)
		while (len2--)
			*p++ = *s2++;
	*p = '\0';
	return (joined);
}
