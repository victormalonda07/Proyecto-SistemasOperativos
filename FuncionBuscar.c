#include <stdio.h>
#include <string.h>
#include "cabeceras.h"

int BuscaFich(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos, char *nombre)
{
    int i;

    (void)inodos;
    for (i = 1; i < MAX_FICHEROS; i++)
        if (directorio[i].dir_inodo != NULL_INODO &&
            strcmp(directorio[i].dir_nfich, nombre) == 0)
            return i;
    return -1;
}
