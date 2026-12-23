#include <stdio.h>
#include "cabecera.h"

//copy
int Copiar(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos, EXT_BYTE_MAPS *datos_bytemaps, EXT_SIMPLE_SUPERBLOCK *datos_superblock, EXT_DATOS *memdatos, char *nombreorigen, char *nombredestino, FILE *fich)
{
    EXT_SIMPLE_INODE *origen, *destino;
    int pos, entrada, num, i, j, libre, necesarios = 0;

    (void)fich;
    //Comprobaciones, antes de modificar nada
    pos = BuscaFich(directorio, inodos, nombreorigen);
    if (pos == -1) {
        printf("ERROR: Fichero %s no encontrado\n", nombreorigen);
        return -1;
    }
    if (strcmp(nombredestino, ".") == 0 || BuscaFich(directorio, inodos, nombredestino) != -1) {
        printf("ERROR: El fichero %s ya existe\n", nombredestino);
        return -1;
    }
    if (strlen(nombredestino) >= LEN_NFICH) {
        printf("ERROR: Nombre demasiado largo\n");
        return -1;
    }
    for (entrada = 1; entrada < MAX_FICHEROS; entrada++)
        if (directorio[entrada].dir_inodo == NULL_INODO)
            break;
    for (num = 3; num < MAX_INODOS; num++)
        if (datos_bytemaps->bmap_inodos[num] == 0)
            break;
    origen = &inodos->blq_inodos[directorio[pos].dir_inodo];
    for (j = 0; j < MAX_NUMS_BLOQUE_INODO; j++)
        if (origen->i_nbloque[j] != NULL_BLOQUE)
            necesarios++;
    if (entrada == MAX_FICHEROS || num == MAX_INODOS ||
        necesarios > (int)datos_superblock->s_free_blocks_count) {
        printf("ERROR: No hay espacio suficiente\n");
        return -1;
    }

    //Inodo nuevo
    destino = &inodos->blq_inodos[num];
    destino->size_fichero = origen->size_fichero;
    datos_bytemaps->bmap_inodos[num] = 1;
    datos_superblock->s_free_inodes_count--;

    //Copia bloque a bloque
    for (j = 0; j < MAX_NUMS_BLOQUE_INODO; j++) {
        destino->i_nbloque[j] = NULL_BLOQUE;
        if (origen->i_nbloque[j] == NULL_BLOQUE)
            continue;
        libre = -1;
        for (i = PRIM_BLOQUE_DATOS; i < MAX_BLOQUES_PARTICION && libre == -1; i++)
            if (datos_bytemaps->bmap_bloques[i] == 0)
                libre = i;
        datos_bytemaps->bmap_bloques[libre] = 1;
        datos_superblock->s_free_blocks_count--;
        destino->i_nbloque[j] = libre;
        memcpy(memdatos[libre - PRIM_BLOQUE_DATOS].dato, memdatos[origen->i_nbloque[j] - PRIM_BLOQUE_DATOS].dato, SIZE_BLOQUE);
    }

    //Entrada de directorio
    strcpy(directorio[entrada].dir_nfich, nombredestino);
    directorio[entrada].dir_inodo = num;
    return 0;
}