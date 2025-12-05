/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ysahnoun <ysahnoun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/02 18:37:40 by ysahnoun          #+#    #+#             */
/*   Updated: 2025/12/03 13:44:57 by ysahnoun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*splitbefor(char *str)
{
	char	*line;
	int		l;

	l = 0;
	while (str[l] != '\n' && str[l] != '\0')
		l++;
	if (str[l] == '\n')
		line = ft_substr(str, 0, l + 1);
	else
		line = ft_substr(str, 0, l);
	return (line);
}

static char	*splitafter(char *str)
{
	char	*line;
	int		l;

	l = 0;
	while (str[l] != '\n' && str[l] != '\0')
		l++;
	if (str[l] == '\0')
		return (NULL);
	line = ft_substr(str, l + 1, ft_strlen(str) - l - 1);
	return (line);
}

static char	*handle_read(int fd, char *str, int *n)
{
	char	*buf;
	char	*tmp;

	buf = malloc(BUFFER_SIZE + 1);
	if (!buf)
		return (free(str), NULL);
	*n = read(fd, buf, BUFFER_SIZE);
	if (*n < 0)
		return (free(buf), free(str), NULL);
	buf[*n] = '\0';
	tmp = ft_strjoin(str, buf);
	free(str);
	free(buf);
	return (tmp);
}

static char	*read_line(int fd, char *str)
{
	int		n;

	if (!str)
		str = ft_strdup("");
	if (!str)
		return (NULL);
	n = 1;
	while (n > 0 && !ft_strchr(str, '\n'))
	{
		str = handle_read(fd, str, &n);
		if (!str)
			return (NULL);
	}
	if (n == 0 && str[0] == '\0')
		return (free(str), NULL);
	return (str);
}

char	*get_next_line(int fd)
{
	static char	*str;
	char		*line;
	char		*tmp;

	if (fd < 0 || BUFFER_SIZE <= 0 || BUFFER_SIZE > 2147483647)
	{
		free(str);
		str = NULL;
		return (NULL);
	}
	str = read_line(fd, str);
	if (!str)
		return (NULL);
	line = splitbefor(str);
	tmp = splitafter(str);
	free(str);
	str = tmp;
	return (line);
}
