/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xuewang <xuewang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 20:19:16 by xuewang           #+#    #+#             */
/*   Updated: 2025/09/26 22:17:53 by xuewang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

char	*ft_read_file_to_string(const char *filename, t_game *game)
{
	int		fd;
	char	*line;
	char	*full_map_str;

	fd = open(filename, O_RDONLY);
	if (fd < 0)
		ft_error_msg("Error: failed to open map file", game);
	full_map_str = NULL;
	line = get_next_line(fd);
	while (line)
	{
		if (ft_is_empty_line(line))
		{
			free(line);
			free(full_map_str);
			close(fd);
			ft_error_msg("Error: Map contains an empty line", game);
		}
		full_map_str = ft_strjoin_gnl(full_map_str, line);
		line = get_next_line(fd);
	}
	close(fd);
	if (!full_map_str)
		ft_error_msg("Error: Empty map", game);
	return (full_map_str);
}

char	**ft_read_to_matrix(const char *filename, t_game *game)
{
	char	*full_map_str;
	char	**matrix;

	full_map_str = ft_read_file_to_string(filename, game);
	matrix = ft_split(full_map_str, '\n');
	if (!matrix)
	{
		free(full_map_str);
		ft_error_msg("Error: Failed to split map into matrix", game);
	}
	ft_get_map_size(game, matrix);
	free(full_map_str);
	return (matrix);
}

void	ft_get_map_size(t_game *game, char **matrix)
{
	int	i;

	if (!matrix || !matrix[0])
	{
		game->map.height = 0;
		game->map.width = 0;
		return ;
	}
	i = 0;
	while (matrix[i])
		i++;
	game->map.height = i;
	game->map.width = ft_strlen(matrix[0]);
}

char	*ft_strjoin_gnl(char *s1, char *s2)
{
	char	*joined;

	if (!s1 && !s2)
		return (NULL);
	joined = strjoin_core(s1, s2);
	if (!joined)
		return (NULL);
	if (s1)
		free(s1);
	if (s2)
		free(s2);
	return (joined);
}

int	ft_load_map(t_game *game, char *filename)
{
	game->map.matrix = ft_read_to_matrix(filename, game);
	if (!game->map.matrix || !game->map.matrix[0])
		ft_error_msg("Empty map", game);
	game->map.height = 0;
	while (game->map.matrix[game->map.height])
		game->map.height++;
	game->map.width = ft_strlen(game->map.matrix[0]);
	if (game->map.width == 0 || game->map.height == 0)
		ft_error_msg("Empty map", game);
	return (0);
}
