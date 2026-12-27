/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   debug.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgadzhim <mgadzhim@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 15:00:00 by mgadzhim          #+#    #+#             */
/*   Updated: 2026/12/16 15:00:00 by mgadzhim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "debug.h"

void	print_parsed(t_game *g)
{
	int	i;

	i = 0;
	while (g->lines && g->lines[i])
	{
		printf("%3d |%s|\n", i, g->lines[i]);
		i++;
	}
	printf("NO %s\nSO %s\n", g->map.tex_path[TEX_NO], g->map.tex_path[TEX_SO]);
	printf("WE %s\nEA %s\n", g->map.tex_path[TEX_WE], g->map.tex_path[TEX_EA]);
	printf("F #%06X\nC #%06X\n", g->map.floor, g->map.ceiling);
	printf("map %d x %d\n", g->map.width, g->map.height);
	if (g->map.pdir)
		printf("player '%c' at x=%d y=%d\n", g->map.pdir, g->map.px, g->map.py);
	i = 0;
	while (g->map.grid && g->map.grid[i])
	{
		printf("|%s|\n", g->map.grid[i]);
		i++;
	}
}

static char	**debug_grid(void)
{
	char	**grid;

	grid = ft_calloc(6, sizeof(char *));
	if (!grid)
		return (NULL);
	grid[0] = ft_strdup("111111");
	grid[1] = ft_strdup("100101");
	grid[2] = ft_strdup("101001");
	grid[3] = ft_strdup("110001");
	grid[4] = ft_strdup("111111");
	return (grid);
}

void	debug_map(t_game *g)
{
	g->map.grid = debug_grid();
	g->map.width = 6;
	g->map.height = 5;
	g->map.px = 4;
	g->map.py = 3;
	g->map.pdir = 'N';
	g->map.floor = 0x505050;
	g->map.ceiling = 0x87CEEB;
	g->map.tex_path[TEX_NO] = ft_strdup("textures/north.xpm");
	g->map.tex_path[TEX_SO] = ft_strdup("textures/south.xpm");
	g->map.tex_path[TEX_WE] = ft_strdup("textures/west.xpm");
	g->map.tex_path[TEX_EA] = ft_strdup("textures/east.xpm");
}
