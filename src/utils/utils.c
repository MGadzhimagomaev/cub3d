/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mgadzhim <mgadzhim@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 11:37:37 by mgadzhim          #+#    #+#             */
/*   Updated: 2026/12/16 11:37:37 by mgadzhim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	is_blank(char *line)
{
	while (*line == ' ')
		line++;
	return (*line == '\0');
}

int	is_map_line(char *line)
{
	while (*line == ' ')
		line++;
	return (*line == '1' || *line == '0');
}

char	*skip_spaces(char *s)
{
	while (*s == ' ')
		s++;
	return (s);
}

void	trim_end(char *s)
{
	int	len;

	len = ft_strlen(s);
	while (len > 0 && s[len - 1] == ' ')
	{
		s[len - 1] = '\0';
		len--;
	}
}

int	ends_with(char *s, char *suffix)
{
	int	len;
	int	suffix_len;

	len = ft_strlen(s);
	suffix_len = ft_strlen(suffix);
	if (len < suffix_len)
		return (0);
	return (ft_strncmp(s + len - suffix_len, suffix, suffix_len) == 0);
}
