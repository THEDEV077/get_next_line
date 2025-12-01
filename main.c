#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>


int main(int argc, char **argv)
{
    int     fd;
    char    *line;

    if (argc == 1)
    {
        // Lire depuis l’entrée standard (stdin)
        printf("Tape des lignes (CTRL+D pour quitter):\n");
        fd = 0;
    }
    else
    {
        // Lire depuis un fichier passé en argument
        fd = open(argv[1], O_RDONLY);
        if (fd < 0)
        {
            perror("Erreur lors de l'ouverture du fichier");
            return (1);
        }
    }

    while ((line = get_next_line(fd)) != NULL)
    {
        printf("LINE: %s", line);
        free(line);
    }

    if (argc > 1)
        close(fd);
    return (0);
}