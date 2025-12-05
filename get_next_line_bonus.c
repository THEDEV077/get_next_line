/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ysahnoun <ysahnoun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/02 18:37:40 by ysahnoun          #+#    #+#             */
/*   Updated: 2025/12/05 19:19:43 by ysahnoun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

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

	buf = malloc((size_t)BUFFER_SIZE + 1);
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
	static char	*str[1024];
	char		*line;
	char		*tmp;

	if (fd < 0 || BUFFER_SIZE <= 0 || fd > 1024)
	{
		free(str[fd]);
		str[fd] = NULL;
		return (NULL);
	}
	str[fd] = read_line(fd, str[fd]);
	if (!str[fd])
		return (NULL);
	line = splitbefor(str[fd]);
	tmp = splitafter(str[fd]);
	free(str[fd]);
	str[fd] = tmp;
	return (line);
}
