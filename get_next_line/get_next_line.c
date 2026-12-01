/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbalayan <jbalayan@student.42bangkok.co    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/10 15:48:58 by jbalayan          #+#    #+#             */
/*   Updated: 2026/11/16 15:22:28 by jbalayan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static int	ft_read_to_newline(int fd, char **str)
{
	char	*buffer;
	ssize_t	bytes_read;
	size_t	size;

	if (BUFFER_SIZE <= 0)
		return (0);
	size = BUFFER_SIZE;
	buffer = malloc(size + 1);
	if (!buffer)
		return (0);
	bytes_read = 1;
	while (bytes_read > 0 && !ft_has_newline(*str))
	{
		bytes_read = read(fd, buffer, size);
		if (bytes_read < 0)
			break ;
		buffer[bytes_read] = '\0';
		if (bytes_read && !ft_realloc(str, buffer))
			bytes_read = -1;
		else if (bytes_read)
			ft_strjoin(str, buffer);
	}
	free(buffer);
	return (bytes_read >= 0);
}

static char	*ft_extract_line(char *str)
{
	char	*line;
	size_t	i;
	size_t	j;

	if (!str || !*str)
		return (NULL);
	i = 0;
	while (str[i] && str[i] != '\n')
		i++;
	if (str[i] == '\n')
		i++;
	line = malloc(i + 1);
	if (!line)
		return (NULL);
	j = 0;
	while (j < i)
	{
		line[j] = str[j];
		j++;
	}
	line[j] = '\0';
	return (line);
}

static char	*ft_keep_rest(char *str)
{
	size_t	i;
	size_t	j;

	i = 0;
	while (str[i] && str[i] != '\n')
		i++;
	if (!str[i] || !str[i + 1])
	{
		free(str);
		return (NULL);
	}
	i++;
	j = 0;
	while (str[i])
		str[j++] = str[i++];
	str[j] = '\0';
	return (str);
}

char	*get_next_line(int fd)
{
	static char	*str;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (!ft_read_to_newline(fd, &str))
	{
		free(str);
		str = NULL;
		return (NULL);
	}
	line = ft_extract_line(str);
	if (!line)
	{
		free(str);
		str = NULL;
		return (NULL);
	}
	str = ft_keep_rest(str);
	return (line);
}
