/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aayasrah <aayasrah@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/24 11:27:42 by aayasrah          #+#    #+#             */
/*   Updated: 2025/10/15 14:20:08 by aayasrah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

void	*ft_calloc(size_t nmemb, size_t size)
{
	void			*p;
	unsigned char	*byte_p;
	size_t			total_size;

	if (nmemb == 0 || size == 0)
		return (malloc(0));
	if (nmemb > SIZE_MAX / size)
		return (NULL);
	total_size = nmemb * size;
	p = malloc(total_size);
	if (p == NULL)
		return (NULL);
	byte_p = (unsigned char *)p;
	while (total_size-- > 0)
		*byte_p++ = 0;
	return (p);
}

char	*ft_strchr(const char *s, int c)
{
	char	ch;

	if (!s)
		return (0);
	ch = (char)c;
	while (1)
	{
		if (*s == ch)
			return ((char *)s);
		if (*s == '\0')
		{
			if (ch == '\0')
				return ((char *)s);
			else
				return (0);
		}
		s++;
	}
}

char	*ft_strjoin(char *line, char *buffer)
{
	size_t		i;
	size_t		j;
	char		*result;

	if (!line)
		line = ft_calloc(1, sizeof(char));
	if (!line || !buffer)
		return (NULL);
	result = ft_calloc(ft_strlen(line) + ft_strlen(buffer) + 1, sizeof(char));
	if (!result)
	{
		free(line);
		return (NULL);
	}
	i = -1;
	while (line[++i] != '\0')
		result[i] = line[i];
	j = -1;
	while (buffer[++j] != '\0')
		result[i + j] = buffer[j];
	free(line);
	return (result);
}

size_t	ft_strlen(const char *s)
{
	size_t	i;

	if (!s)
		return (0);
	i = 0;
	while (s[i] != '\0')
		i++;
	return (i);
}

size_t	ft_strlcat(char *dst, const char *src, size_t size)
{
	size_t	i;
	size_t	j;
	size_t	src_len;
	size_t	dst_len;

	src_len = ft_strlen(src);
	if (size == 0)
		return (src_len);
	dst_len = ft_strlen(dst);
	if (dst_len >= size)
		return (size + src_len);
	i = dst_len;
	j = 0;
	while (i < (size - 1) && src[j] != '\0')
	{
		dst[i] = src[j];
		i++;
		j++;
	}
	dst[i] = '\0';
	return (dst_len + src_len);
}
