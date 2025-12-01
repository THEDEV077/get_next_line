#include "get_next_line.h"

char *splitbefor(char *str)
{
    char *line;
    int l;

    l = 0;
    while(str[l] != '\n' && str[l] != '\0')
        l++;
    if (str[l] == '\n')
        line = ft_substr(str, 0, l + 1);
    else
        line = ft_substr(str, 0, l);
    return (line);
}

char *splitafter(char *str)
{
    char *line;
    int l;

    l = 0;
    while(str[l] != '\n' && str[l] != '\0')
        l++;
    if (str[l] == '\0')
        return NULL;
    line = ft_substr(str, l + 1, ft_strlen(str) - l - 1);
    return (line);
}

char *read_line(int fd, char *str)
{
    char *str1;
    int i = 1;
    if (!str)
        str = ft_strdup("");
    while(i > 0 && !ft_strchr(str,'\n'))
    {
        str1 = malloc(BUFFER_SIZE + 1);
        if (!str1)
        {
            free(str1);
            return (NULL);
        }
        i = read(fd, str1, BUFFER_SIZE);
        if (i < 0)
        {
            free(str1);
            return (NULL);
        }
        str1[i] = '\0';
        str = ft_strjoin(str, str1);
        if (!str)
            return (NULL);
        free(str1);
    }
    if (i == 0 && str[0] == '\0')
    {
        free(str);
        return (NULL);
    }
    str[ft_strlen(str)] = '\0';
    return (str);
}

//furst if str = NULL strchr will not work
char * get_next_line(int fd)
{
    static char *str;
    char        *line;
    char        *tmp;
    char        *tmp1;

    if (fd < 0 || BUFFER_SIZE <= 0 || BUFFER_SIZE > 2147483647)
        return (NULL);
    line = read_line(fd, str);
    if (!line)
        return (NULL);
    tmp1 = splitafter(line);
    tmp = splitbefor(line);
    str = tmp1;
    free(line);
    return (tmp);
}