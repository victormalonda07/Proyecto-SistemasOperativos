#include <stdio.h>
#include "cabeceras.h"

//info
void LeeSuperBloque(EXT_SIMPLE_SUPERBLOCK *datos)
{
    printf("Bloque %u Bytes\n", datos->s_block_size);
    printf("inodos particion = %u\n", datos->s_inodes_count);
    printf("inodos libres = %u\n", datos->s_free_inodes_count);
    printf("Bloques particion = %u\n", datos->s_blocks_count);
    printf("Bloques libres = %u\n", datos->s_free_blocks_count);
    printf("Primer bloque de datos = %u\n", datos->s_first_data_block);
}

//bytemaps
void Printbytemaps(EXT_BYTE_MAPS *datos_bytemaps)
{
    int i;

    printf("Inodos :");
    for (i = 0; i < MAX_INODOS; i++)
        printf("%d ", datos_bytemaps->bmap_inodos[i]);
    printf("\nBloques [0-25] :");
    for (i = 0; i < 25; i++)
        printf("%d ", datos_bytemaps->bmap_bloques[i]);
    printf("\n");
}
