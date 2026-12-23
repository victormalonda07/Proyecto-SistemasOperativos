#include <stdio.h>
#include <string.h>
#include "cabeceras.h"

int Borrar(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos,nEXT_BYTE_MAPS *ext_bytemaps, EXT_SIMPLE_SUPERBLOCK *ext_superblock,char *nombre, FILE *fich)
{
    EXT_SIMPLE_INODE *inodo;
    int pos, num, j;

    (void)fich;
    pos = BuscaFich(directorio, inodos, nombre);
    if (pos == -1) {
        printf("ERROR: Fichero %s no encontrado\n", nombre);
        return -1;
    }
    num = directorio[pos].dir_inodo;
    inodo = &inodos->blq_inodos[num];

    for (j = 0; j < MAX_NUMS_BLOQUE_INODO; j++) {
        if (inodo->i_nbloque[j] != NULL_BLOQUE) {
            ext_bytemaps->bmap_bloques[inodo->i_nbloque[j]] = 0;
            ext_superblock->s_free_blocks_count++;
            inodo->i_nbloque[j] = NULL_BLOQUE;
        }
    }
    inodo->size_fichero = 0;
    ext_bytemaps->bmap_inodos[num] = 0;
    ext_superblock->s_free_inodes_count++;

    memset(directorio[pos].dir_nfich, 0, LEN_NFICH);
    directorio[pos].dir_inodo = NULL_INODO;
    return 0;
}
