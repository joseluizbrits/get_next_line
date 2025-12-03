/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbrits-m <jbrits-m@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/18 20:19:18 by gmarinho          #+#    #+#             */
/*   Updated: 2025/12/02 21:00:43 by jbrits-m         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <stdio.h>

char	*get_next_line(int fd)
{
    static char *storage;
    char        *line;
    char        *buffer;
    char        *temp;
    char         *detect_new_line;
    int         n_bytes;
    int         size;
    
    if (fd < 0 || fd > 1024 || BUFFER_SIZE <= 0) 
        return (NULL);
    line = ft_strdup("");
    if (!storage)
        storage = ft_strdup("");
    if (ft_strlen(storage))
    {
        detect_new_line = ft_strchr(storage, '\n');
        size = detect_new_line - storage;
        if (detect_new_line)
        {
            line = ft_strnjoin(line, storage, size);
            temp = storage;
            storage = ft_strdup(detect_new_line + 1);
            free(temp);
            return (line);
        } else
        {
            line = ft_strnjoin(line, storage, ft_strlen(storage));
            free(storage);
            storage = ft_strdup("");
        }
    }
    buffer = (char *) malloc((BUFFER_SIZE + 1) * sizeof (char));
    if (!buffer)
        return (free(line), free(storage), NULL);
    n_bytes = read(fd, buffer, BUFFER_SIZE);
    while(n_bytes > 0)
    {
        buffer[n_bytes] = '\0';
        detect_new_line = ft_strchr(buffer, '\n');
        size = detect_new_line - buffer;
        if (detect_new_line)
        {
            line = ft_strnjoin(line, buffer, size);
            storage = ft_strnjoin(storage, detect_new_line + 1, BUFFER_SIZE - size);
            break ;
        } else
            line = ft_strnjoin(line, buffer, BUFFER_SIZE);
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
            
            // if (*str == NULL)
            // {
            //     free(str);
            //     break;
            // }
            free(str);
            i++;
        }
        close(fd);
    }
}
