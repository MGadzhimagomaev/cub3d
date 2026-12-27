/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgadzhim <mgadzhim@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 15:00:00 by mgadzhim          #+#    #+#             */
/*   Updated: 2026/12/16 15:00:00 by mgadzhim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "debug.h"

static void	init_game(t_game *g)
{
	ft_bzero(g, sizeof(t_game));
	g->map.floor = -1;
	g->map.ceiling = -1;
}

int	main(int argc, char **argv)
{
	t_game	g;

	init_game(&g);
	if (argc != 2)
		error_exit(&g, "Usage: ./cub3D <map.cub>");
	(void)argv;
	clean_exit(&g, 0);
	return (0);
}
