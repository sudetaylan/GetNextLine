/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: staylan <staylan@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/29 15:31:21 by staylan           #+#    #+#             */
/*   Updated: 2024/12/29 16:43:09 by staylan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*ft_read_line(int fd, char *src)
{
	char	*buff;
	int		reads;

	reads = 1;
	if (!src)
	{
		src = (char *)malloc(sizeof(char) * 1);
		if (!src)
			return (NULL);
		src[0] = '\0';
	}
	buff = malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (!buff)
		return (NULL);
	while (!ft_strchr(src, '\n') && reads != 0)
	{
		reads = read(fd, buff, BUFFER_SIZE);
		if (reads == -1)
			return (free(src), free(buff), NULL);
		buff[reads] = '\0';
		src = ft_strjoin(src, buff);
	}
	free(buff);
	return (src);
}

char	*ft_catch_line(char *src)
{
	size_t	i;
	char	*str;

	i = 0;
	if (!src[i])
		return (NULL);
	while (src[i] && src[i] != '\n')
		i++;
	if (src[i] == '\n')
		i++;
	str = (char *)malloc(i + 1);
	if (!str)
		return (NULL);
	i = -1;
	while (src[++i] != '\0' && src[i] != '\n')
		str[i] = src[i];
	if (src[i] == '\n')
	{
		str[i] = '\n';
		i++;
	}
	str[i] = '\0';
	return (str);
}

char	*ft_left_line(char *buff)
{
	char	*ret;
	size_t	i;
	size_t	j;

	i = 0;
	j = 0;
	while (buff[i] && buff[i] != '\n')
		i++;
	if (buff[i] == '\n')
		i++;
	else
		return (free(buff), NULL);
	ret = (char *)malloc(sizeof(char) * ft_strlen(buff) - i + 1);
	if (!ret)
		return (free(buff), NULL);
	while (buff[i])
		ret[j++] = buff[i++];
	ret[j] = '\0';
	free(buff);
	return (ret);
}

char	*get_next_line(int fd)
{
	static char	*buff[10240];
	char		*ret;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	buff[fd] = ft_read_line(fd, buff[fd]);
	if (!buff[fd])
		return (NULL);
	ret = ft_catch_line(buff[fd]);
	buff[fd] = ft_left_line(buff[fd]);
	return (ret);
}
