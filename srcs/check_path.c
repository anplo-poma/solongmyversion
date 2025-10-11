/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_path.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xuewang <xuewang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/11 19:55:15 by xuewang           #+#    #+#             */
/*   Updated: 2025/09/26 21:55:22 by xuewang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

char	**ft_dup_matrix(char **src, int height)
{
	char	**copy;
	int		i;

	copy = malloc(sizeof(char *) * (height + 1));
	if (!copy)
		return (NULL);
	i = 0;
	while (i < height)
	{
		copy[i] = ft_strdup(src[i]);
		if (!copy[i])
		{
			while (--i >= 0)
				free(copy[i]);
			free(copy);
			return (NULL);
		}
		i++;
	}
	copy[height] = NULL;
	return (copy);
}

void	ft_flood_fill(char **copy, t_pathcheck *pc, int x, int y)
{
	if (x < 0 || y < 0 || x >= pc->width || y >= pc->height)
		return ;
	if (copy[y][x] == '1' || copy[y][x] == 'V')
		return ;
	if (copy[y][x] == 'C')
		pc->coins_found++;
	else if (copy[y][x] == 'E')
	{
		pc->exit_found = 1;
		return ;
	}
	copy[y][x] = 'V';
	ft_flood_fill(copy, pc, x - 1, y);
	ft_flood_fill(copy, pc, x + 1, y);
	ft_flood_fill(copy, pc, x, y - 1);
	ft_flood_fill(copy, pc, x, y + 1);
}

int	ft_check_path_valid(t_game *game)
{
	char		**copy;
	t_pathcheck	pc;

	copy = ft_dup_matrix(game->map.matrix, game->map.height);
	if (!copy)
		ft_error_msg("Malloc failed in path check", game);
	pc.coins_found = 0;
	pc.exit_found = 0;
	pc.width = game->map.width;
	pc.height = game->map.height;
	ft_flood_fill(copy, &pc, game->player.x, game->player.y);
	ft_free_matrix(copy);
	if (pc.coins_found != game->map.coinnb)
		ft_error_msg("Not all coins are reachable", game);
	if (!pc.exit_found)
		ft_error_msg("Exit is not reachable", game);
	return (1);
}
