#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "cabeceras.h"

#define LONGITUD_COMANDO 100

int ComprobarComando(char *strcomando, char *orden, char *argumento1, char *argumento2);
void Printbytemaps(EXT_BYTE_MAPS *datos_bytemaps);
void LeeSuperBloque(EXT_SIMPLE_SUPERBLOCK *psup);
int BuscaFich(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos, char *nombre);
void Directorio(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos);
int Renombrar(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos, char *nombreantiguo, char *nombrenuevo);
int Imprimir(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos, EXT_DATOS *memdatos, char *nombre);
int Copiar(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos, EXT_BYTE_MAPS *datos_bytemaps, EXT_SIMPLE_SUPERBLOCK *datos_superblock, EXT_DATOS *memdatos, char *nombreorigen, char *nombredestino, FILE *fich);
int Borrar(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos, EXT_BYTE_MAPS *datos_bytemaps, EXT_SIMPLE_SUPERBLOCK *datos_superblock, char *nombre, FILE *fich);
void Guardarinodosydirectorio(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos, FILE *fich);
void GuardarByteMaps(EXT_BYTE_MAPS *datos_bytemaps, FILE *fich);
void GuardarSuperBloque(EXT_SIMPLE_SUPERBLOCK *datos_superblock, FILE *fich);
void GuardarDatos(EXT_DATOS *memdatos, FILE *fich);

//MAIN

int main(void)
{
    char comando[LONGITUD_COMANDO];
    char orden[LONGITUD_COMANDO];
    char argumento1[LONGITUD_COMANDO];
    char argumento2[LONGITUD_COMANDO];

    EXT_SIMPLE_SUPERBLOCK datos_superblock;
    EXT_BYTE_MAPS datos_bytemaps;
    EXT_BLQ_INODOS datos_blq_inodos;
    EXT_ENTRADA_DIR directorio[MAX_FICHEROS];
    EXT_DATOS memdatos[MAX_BLOQUES_DATOS];
    EXT_DATOS datosfich[MAX_BLOQUES_PARTICION];
    int guardardatos = 0;
    int cambios;
    FILE *fichero;

    //Lectura del fichero completo
    fichero = fopen("particion.bin", "r+b");
    if (fichero == NULL) {
        printf("ERROR: No se puede abrir particion.bin\n");
        return 1;
    }
    if (fread(datosfich, SIZE_BLOQUE, MAX_BLOQUES_PARTICION, fichero) != MAX_BLOQUES_PARTICION) {
        printf("ERROR: particion.bin está incompleto\n");
        fclose(fichero);
        return 1;
    }

    memcpy(&datos_superblock, &datosfich[0], SIZE_BLOQUE);
    memcpy(&datos_bytemaps, &datosfich[1], SIZE_BLOQUE);
    memcpy(&datos_blq_inodos, &datosfich[2], SIZE_BLOQUE);
    memcpy(directorio, &datosfich[3], sizeof(directorio));
    memcpy(memdatos, &datosfich[PRIM_BLOQUE_DATOS], sizeof(memdatos));

    //Bucle principal
    for (;;) {
        do {
            printf(">> ");
            fflush(stdout);
            if (fgets(comando, LONGITUD_COMANDO, stdin) == NULL)
                strcpy(comando, "salir");
        } while (ComprobarComando(comando, orden, argumento1, argumento2) != 0);

        cambios = 0;

        if (strcmp(orden, "info") == 0) {
            LeeSuperBloque(&datos_superblock);
        } else if (strcmp(orden, "bytemaps") == 0) {
            Printbytemaps(&datos_bytemaps);
        } else if (strcmp(orden, "dir") == 0) {
            Directorio(directorio, &datos_blq_inodos);
        } else if (strcmp(orden, "rename") == 0) {
            cambios = Renombrar(directorio, &datos_blq_inodos, argumento1, argumento2) == 0;
        } else if (strcmp(orden, "imprimir") == 0) {
            Imprimir(directorio, &datos_blq_inodos, memdatos, argumento1);
        } else if (strcmp(orden, "remove") == 0) {
            cambios = Borrar(directorio, &datos_blq_inodos, &datos_bytemaps, &datos_superblock, argumento1, fichero) == 0;
        } else if (strcmp(orden, "copy") == 0) {
            cambios = Copiar(directorio, &datos_blq_inodos, &datos_bytemaps, &datos_superblock, memdatos, argumento1, argumento2, fichero) == 0;
            guardardatos = cambios;
        } else if (strcmp(orden, "salir") == 0) {
            fclose(fichero);
            return 0;
        }

        //Solo se escribe en disco si algo ha cambiado
        if (cambios) {
            Guardarinodosydirectorio(directorio, &datos_blq_inodos, fichero);
            GuardarByteMaps(&datos_bytemaps, fichero);
            GuardarSuperBloque(&datos_superblock, fichero);
            if (guardardatos)
                GuardarDatos(memdatos, fichero);
            guardardatos = 0;
            fflush(fichero);
        }
    }
}

int ComprobarComando(char *strcomando, char *orden, char *argumento1, char *argumento2)
{
    const char *nombres[] = {"info", "bytemaps", "dir", "rename", "imprimir", "remove", "copy", "salir"};
    const int argumentos[] = {0, 0, 0, 2, 1, 1, 2, 0};
    int leidos, i;
// recibe el comando
    leidos = sscanf(strcomando, "%99s %99s %99s", orden, argumento1, argumento2);
    if (leidos < 1)
        return 1;
// transformamos todo a minusculas para lo de case sensitive
    for (i = 0; orden[i] != '\0'; i++)
        if (orden[i] >= 'A' && orden[i] <= 'Z')
            orden[i] = orden[i] - 'A' + 'a';
// aquí empieza a gestionar si el comando existe o esta mal escrito y devuelve la respuesta correspondiente
    for (i = 0; i < 8; i++) {
        if (strcmp(orden, nombres[i]) == 0) {
            if (leidos - 1 != argumentos[i]) {
                printf("ERROR: %s necesita %d argumento(s)\n", orden, argumentos[i]);
                return 1;
            }
            return 0;
        }
    }
    printf("ERROR: Comando ilegal [bytemaps,copy,dir,info,imprimir,rename,remove,salir]\n");
    return 1;
}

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

void LeeSuperBloque(EXT_SIMPLE_SUPERBLOCK *datos)
{
    printf("Bloque %u Bytes\n", datos->s_block_size);
    printf("inodos particion = %u\n", datos->s_inodes_count);
    printf("inodos libres = %u\n", datos->s_free_inodes_count);
    printf("Bloques particion = %u\n", datos->s_blocks_count);
    printf("Bloques libres = %u\n", datos->s_free_blocks_count);
    printf("Primer bloque de datos = %u\n", datos->s_first_data_block);
}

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

int Borrar(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos, EXT_BYTE_MAPS *datos_bytemaps, EXT_SIMPLE_SUPERBLOCK *datos_superblock,char *nombre, FILE *fich)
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
            datos_bytemaps->bmap_bloques[inodo->i_nbloque[j]] = 0;
            datos_superblock->s_free_blocks_count++;
            inodo->i_nbloque[j] = NULL_BLOQUE;
        }
    }
    inodo->size_fichero = 0;
    datos_bytemaps->bmap_inodos[num] = 0;
    datos_superblock->s_free_inodes_count++;

    memset(directorio[pos].dir_nfich, 0, LEN_NFICH);
    directorio[pos].dir_inodo = NULL_INODO;
    return 0;
}


//Guardar datos
void Guardarinodosydirectorio(EXT_ENTRADA_DIR *directorio, EXT_BLQ_INODOS *inodos, FILE *fich)
{
    fseek(fich, 2 * SIZE_BLOQUE, SEEK_SET);
    fwrite(inodos, SIZE_BLOQUE, 1, fich);
    fseek(fich, 3 * SIZE_BLOQUE, SEEK_SET);
    fwrite(directorio, sizeof(EXT_ENTRADA_DIR), MAX_FICHEROS, fich);
}

void GuardarByteMaps(EXT_BYTE_MAPS *datos_bytemaps, FILE *fich)
{
    fseek(fich, SIZE_BLOQUE, SEEK_SET);
    fwrite(datos_bytemaps, SIZE_BLOQUE, 1, fich);
}

void GuardarSuperBloque(EXT_SIMPLE_SUPERBLOCK *datos_superblock, FILE *fich)
{
    fseek(fich, 0, SEEK_SET);
    fwrite(datos_superblock, SIZE_BLOQUE, 1, fich);
}

void GuardarDatos(EXT_DATOS *memdatos, FILE *fich)
{
    fseek(fich, PRIM_BLOQUE_DATOS * SIZE_BLOQUE, SEEK_SET);
    fwrite(memdatos, SIZE_BLOQUE, MAX_BLOQUES_DATOS, fich);
}