/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbrits-m <jbrits-m@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/18 20:19:18 by gmarinho          #+#    #+#             */
/*   Updated: 2025/12/02 18:17:45 by jbrits-m         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <stdio.h>

char	*get_next_line(int fd)
{
    static char *storage;
    char        *line;
    char        *buffer;
    char        *remainder;   
    char        *temp;
    int         n_bytes;
    int         i;
    int         detect_line_break;
    
    if (fd < 0 || fd > 1024 || BUFFER_SIZE <= 0) 
        return (NULL);
    line = ft_strdup("");
    if (!storage)
        storage = ft_strdup("");
    if (ft_strlen(storage))
    {
        i = 0;
        while (storage[i])
        {
            if (storage[i] == '\n')
            {
                line = ft_strnjoin(line, storage, i);
                temp = storage;                
                storage = ft_substr(temp, i + 1, ft_strlen(storage) - i);
                free(temp);
                return (line);
            }
            i++;
        }
        line = ft_strnjoin(line, storage, i);
        free(storage);
        storage = ft_strdup("");
    }
    buffer = (char *) malloc((BUFFER_SIZE + 1) * sizeof (char));
    if (!buffer)
        return (free(line), free(storage), NULL);
    n_bytes = read(fd, buffer, BUFFER_SIZE);
    while(n_bytes > 0)
    {
        buffer[n_bytes] = '\0';
        detect_line_break = 0;
        i = 0;
        while (buffer[i])
        {
            if (buffer[i] == '\n')
            {
                line = ft_strnjoin(line, buffer, i);
                remainder = ft_substr(buffer, i + 1, BUFFER_SIZE - i);
                if (!remainder)
                    return (free(remainder), NULL);
                storage = ft_strnjoin(storage, remainder, BUFFER_SIZE - i);
                free(remainder);                
                detect_line_break = 1;
                break ;
            }
            i++;
        }
        if (detect_line_break == 0)
            line = ft_strnjoin(line, buffer, BUFFER_SIZE);
        else
            break ;
        n_bytes = read(fd, buffer, BUFFER_SIZE);
    }
    free(buffer);
    if (line[0] == '\0')
    {   
        free(storage);
        free(line);
        storage = NULL;
        return (NULL);
    }
    if (n_bytes == -1)
        return (free(storage), free(line), NULL);
    return (line);
}
/*
#include <stdio.h>

int main(int argc, char **argv)
{
    int fd;
    char *str;
    int i = 0;

    if (argc == 2)
    {
        fd = open(argv[1], O_RDONLY);
        while (i < 9)
        {
            str = get_next_line(fd);
            printf("%s", str);
            
            if (*str == NULL)
            {
                free(str);
                break;
            }
            free(str);
            i++;
        }
        close(fd);
    }
}
*/