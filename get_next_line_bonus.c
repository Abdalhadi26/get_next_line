/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aayasrah <aayasrah@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/24 11:27:48 by aayasrah          #+#    #+#             */
/*   Updated: 2025/10/15 18:39:19 by aayasrah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*ft_cleanup(char *buf, char *line);

char	*get_next_line(int fd)
{
	static char	*line[1024];
	char		*next_l;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (0);
	line[fd] = read_line(fd, line[fd]);
	if (!line[fd])
		return (NULL);
	next_l = extract_line(line[fd]);
	if (!next_l)
	{
		free(line[fd]);
		line[fd] = NULL;
		return (NULL);
	}
	line[fd] = extract_leftover(line[fd]);
	return (next_l);
}

char	*read_line(int fd, char *line)
{
	char	*buffer;
	ssize_t	n;

	buffer = ft_calloc((BUFFER_SIZE + 1), sizeof(char));
	if (!buffer)
	{
		free(line);
		return (NULL);
	}
	n = 1;
	while (n > 0 && !ft_strchr(line, '\n'))
	{
		n = read(fd, buffer, BUFFER_SIZE);
		if (n == -1)
			return (ft_cleanup(buffer, line));
		if (n != 0)
		{
			buffer[n] = '\0';
			line = ft_strjoin(line, buffer);
		}
	}
	free(buffer);
	return (line);
}

char	*extract_line(char *to_split)
{
	int		i;
	char	*result;

	if (!to_split[0])
		return (NULL);
	i = 0;
	while (to_split[i] && to_split[i] != '\n')
		i++;
	if (to_split[i] == '\n')
		i++;
	result = ft_calloc(i + 1, sizeof(char));
	if (!result)
		return (NULL);
	ft_strlcat(result, to_split, i + 1);
	return (result);
}

char	*extract_leftover(char *to_split)
{
	int		i;
	int		j;
	char	*result;

	i = 0;
	while (to_split[i] && to_split[i] != '\n')
		i++;
	if (!to_split[i])
	{
		free(to_split);
		return (NULL);
	}
	j = ++i;
	while (to_split[i] != '\0')
		i++;
	result = ft_calloc(i - j + 1, sizeof(char));
	if (!result)
	{
		free(to_split);
		return (NULL);
	}
	ft_strlcat(result, to_split + j, i - j + 1);
	free(to_split);
	return (result);
}

char	*ft_cleanup(char *buf, char *line)
{
	free(buf);
	free(line);
	return (NULL);
}
