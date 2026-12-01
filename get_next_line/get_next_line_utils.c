/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbalayan <jbalayan@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/10 15:48:55 by jbalayan          #+#    #+#             */
/*   Updated: 2026/11/16 16:52:46 by jbalayan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	ft_strlen(char *str)
{
	size_t	i;

	i = 0;
	if (!str)
		return (0);
	while (str[i])
		i++;
	return (i);
}

int	ft_has_newline(char *str)
{
	while (str && *str)
	{
		if (*str == '\n')
			return (1);
		str++;
	}
	return (0);
}

int	ft_realloc(char **str, char *buffer)
{
	char	*new_str;
	size_t	i;

	new_str = malloc(ft_strlen(*str) + ft_strlen(buffer) + 1);
	if (!new_str)
		return (0);
	i = 0;
	while (*str && (*str)[i])
	{
		new_str[i] = (*str)[i];
		i++;
	}
	new_str[i] = '\0';
	free(*str);
	*str = new_str;
	return (1);
}

void	ft_strjoin(char **str, char *buffer)
{
	size_t	i;
	size_t	j;

	i = ft_strlen(*str);
	j = 0;
	while (buffer[j])
		(*str)[i++] = buffer[j++];
	(*str)[i] = '\0';
}
