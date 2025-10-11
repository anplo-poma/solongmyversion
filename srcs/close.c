/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   close.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xuewang <xuewang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/05 21:39:16 by xuewang           #+#    #+#             */
/*   Updated: 2025/09/26 22:39:39 by xuewang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/so_long.h"

int	ft_victory(t_game *game)
{
	ft_printf("movements: %d\n", ++game->movements);
	ft_free_all(game);
	ft_printf("\n\
###############################################################\n\
#                                                             #\n\
#   ✿✿✿      🎉  C O N G R A T U L A T I O N S  🎉      ✿✿✿   #\n\
#                                                             #\n\
#                  ✦✦✦   Y O U   W I N !   ✦✦✦                #\n\
#                                                             #\n\
###############################################################\n\n");
	exit(EXIT_SUCCESS);
}

int	ft_close_game(t_game *game)
{
	ft_printf("CLOSED\n");
	ft_free_all(game);
	exit(EXIT_SUCCESS);
}

int	ft_error_msg(char *message, t_game *game)
{
	ft_printf("Error\n%s\n", message);
	ft_free_all(game);
	exit(EXIT_FAILURE);
}
