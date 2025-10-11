/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xuewang <xuewang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/26 22:56:24 by xuewang           #+#    #+#             */
/*   Updated: 2025/10/11 17:07:35 by xuewang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

# include <mlx.h>
# include <fcntl.h>
# include <stdlib.h>
# include <stdio.h>
# include <unistd.h>
# include "../get_next_line/get_next_line.h"
# include "../libft/libft.h"
# include "../ft_printf/ft_printf.h"

/* MACROS  */

# define TILE_SIZE 32

/* Key codes */
# define KEY_W 119
# define KEY_A 97
# define KEY_S 115
# define KEY_D 100
# define KEY_Q 113
# define KEY_ESC 65307
# define KEY_UP 65362
# define KEY_LEFT 65361
# define KEY_RIGHT 65363
# define KEY_DOWN 65364

/* Map tiles */
# define WALL '1'
# define FLOOR '0'
# define COINS 'C'
# define PLAYER 'P'
# define MAP_EXIT 'E'

/* STRUCTS */

typedef struct s_player
{
	void	*img_up;
	void	*img_down;
	void	*img_left;
	void	*img_right;
	void	*current;
	int		x;
	int		y;
	int		direction;
}	t_player;

typedef struct s_mapinfo
{
	char	**matrix;
	int		width;
	int		height;
	int		playernb;
	int		exitnb;
	int		coinnb;
}	t_mapinfo;

typedef struct s_game
{
	void		*mlx;
	void		*win;
	int			movements;
	t_mapinfo	map;
	t_player	player;
	void		*img_wall;
	void		*img_floor;
	void		*img_exit_close;
	void		*img_exit_open;
	void		*img_exit_current;
	void		*img_collect;
}	t_game;

typedef struct s_pathcheck
{
	int		**visited;
	int		coins_found;
	int		exit_found;
	int		width;
	int		height;
	int		total_coins;
}	t_pathcheck;

/* PROTOTYPES */

/* toolbox.c */
void	ft_init_struct(t_game *game);
int		ft_init_mlx(t_game *game);
int		ft_is_empty_line(char *line);
char	*strjoin_core(const char *s1, const char *s2);

/* check.c */
void	*ft_check_xpm_loading(void *mlx, char *path, t_game *game);
void	ft_check_parameter(t_game *game);
void	ft_check_map_size(t_game *game);
void	ft_count_map_parameters(t_game *game);
int		ft_check_extension(const char *filename);

/* check_path.c */
char	**ft_dup_matrix(char **src, int height);
void	ft_flood_fill(char **copy, t_pathcheck *pc, int x, int y);
int		ft_check_path_valid(t_game *game);

/* free.c */
int		ft_victory(t_game *game);
int		ft_close_game(t_game *game);
int		ft_error_msg(char *message, t_game *game);
void	ft_free_matrix(char **matrix);
void	ft_set_null(t_game *game);
void	ft_free_images(t_game *game);
void	ft_free_all(t_game *game);

/* render_map.c */
void	ft_load_images(t_game *game);
void	ft_render_tile(t_game *g, char c, int x, int y);
void	ft_render_map(t_game *game);
void	ft_render_hud(t_game *game);
int		ft_exit_game(void *param);

/* map.c */
char	*ft_read_file_to_string(const char *filename, t_game *game);
char	**ft_read_to_matrix(const char *filename, t_game *game);
void	ft_get_map_size(t_game *game, char **matrix);
char	*ft_strjoin_gnl(char *s1, char *s2);
int		ft_load_map(t_game *game, char *filename);

/* move.c */
void	ft_set_player_direction(t_game *game, int keycode);
void	ft_get_new_position(t_game *game, int keycode, int *nx, int *ny);
int		ft_deal_parameters(t_game *game, char next, int nx, int ny);
void	ft_player_move(t_game *game, int nx, int ny);
int		ft_handle_input(int keycode, t_game *game);

#endif
