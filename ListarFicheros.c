#include <stdio.h>
#include <string.h>
#include "cabeceras.h"


void Directorio(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos)
{
    int i, j;
    EXT_SIMPLE_INODE *inodo;

    for (i = 1; i < MAX_FICHEROS; i++) {
        if (directorio[i].dir_inodo == NULL_INODO)
            continue;
        inodo = &inodos->blq_inodos[directorio[i].dir_inodo];
        printf("%-17s tamano:%-8u inodo:%d bloques:", directorio[i].dir_nfich, inodo->size_fichero, directorio[i].dir_inodo);
        for (j = 0; j < MAX_NUMS_BLOQUE_INODO; j++)
            if (inodo->i_nbloque[j] != NULL_BLOQUE)
                printf(" %d", inodo->i_nbloque[j]);
        printf("\n");
    }
}
