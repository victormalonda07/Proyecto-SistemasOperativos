#include <stdio.h>
#include "cabeceras.h"

//rename
int Renombrar(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos, char *nombreantiguo, char *nombrenuevo)
{
    int pos = BuscaFich(directorio, inodos, nombreantiguo);

    if (pos == -1) {
        printf("ERROR: Fichero %s no encontrado\n", nombreantiguo);
        return -1;
    }
    if (strcmp(nombrenuevo, ".") == 0 || BuscaFich(directorio, inodos, nombrenuevo) != -1) {
        printf("ERROR: El fichero %s ya existe\n", nombrenuevo);
        return -1;
    }
    if (strlen(nombrenuevo) >= LEN_NFICH) {
        printf("ERROR: Nombre demasiado largo\n");
        return -1;
    }
    strcpy(directorio[pos].dir_nfich, nombrenuevo);
    return 0;
}

//imprimir
int Imprimir(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos, EXT_DATOS *memdatos, char *nombre)
{
    char texto[MAX_NUMS_BLOQUE_INODO * SIZE_BLOQUE + 1];
    EXT_SIMPLE_INODE *inodo;
    int pos, j;

    pos = BuscaFich(directorio, inodos, nombre);
    if (pos == -1) {
        printf("ERROR: Fichero %s no encontrado\n", nombre);
        return -1;
    }
    inodo = &inodos->blq_inodos[directorio[pos].dir_inodo];

    for (j = 0; j < MAX_NUMS_BLOQUE_INODO && inodo->i_nbloque[j] != NULL_BLOQUE; j++)
        memcpy(texto + j * SIZE_BLOQUE, memdatos[inodo->i_nbloque[j] - PRIM_BLOQUE_DATOS].dato, SIZE_BLOQUE);
	
    texto[inodo->size_fichero] = '\0';
    printf("%s\n", texto);
    return 0;
}