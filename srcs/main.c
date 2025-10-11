/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xuewang <xuewang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/21 19:11:33 by xuewang           #+#    #+#             */
/*   Updated: 2025/09/26 22:49:42 by xuewang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

int	main(int ac, char **av)
{
	t_game	game;

	ft_init_struct(&game);
	if (ac != 2)
		ft_error_msg("./so_long map/map.ber\n", &game);
	if (!ft_check_extension(av[1]))
		ft_error_msg("Bad extension", &game);
	if (ft_load_map(&game, av[1]) != 0)
		return (1);
	ft_check_map_size(&game);
	ft_count_map_parameters(&game);
	ft_check_path_valid(&game);
	ft_init_mlx(&game);
	ft_load_images(&game);
	ft_render_map(&game);
	ft_render_hud(&game);
	ft_printf("movements: %d\n", game.movements);
	mlx_key_hook(game.win, ft_handle_input, &game);
	mlx_hook(game.win, 17, 0, ft_exit_game, &game);
	mlx_loop(game.mlx);
	return (0);
}
