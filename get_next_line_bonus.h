/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: staylan <staylan@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/29 15:35:37 by staylan           #+#    #+#             */
/*   Updated: 2024/12/29 16:05:54 by staylan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H
# ifndef BUFFER_SIZE
#  define BUFFER_SIZE	15
# endif

# include <stdlib.h>
# include <unistd.h>

char	*ft_read_line(int fd, char *src);
char	*ft_catch_line(char *src);
char	*ft_left_line(char *buff);
char	*get_next_line(int fd);
char	*ft_strjoin(char *s1, char *s2);
int		ft_strchr(char *str, int c);
int		ft_strlen(char const *str);

#endif