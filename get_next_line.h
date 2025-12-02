/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gmarinho <gmarinho@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/18 20:24:09 by gmarinho          #+#    #+#             */
/*   Updated: 2025/11/26 20:22:41 by gmarinho         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H
#ifndef BUFFER_SIZE
# define BUFFER_SIZE 10
#endif

# include <stdlib.h>
# include <fcntl.h>
# include <unistd.h>

char	*ft_strnjoin(char *s1, char const *s2, int i);
char	*ft_strdup(const char *s);
char	*ft_substr(char *s, int start, int len);
int     ft_strlen(const char *str);
char	*ft_strchr(const char *s, int c);
void    ft_bzero(char *s, int n);
char	*get_next_line(int fd);
#endif