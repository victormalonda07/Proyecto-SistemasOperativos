#include <stdio.h>
#include <string.h>

int ComprobarComando(char *strcomando, char *orden, char *argumento1, char *argumento2)
{
    const char *nombres[] = {"info", "bytemaps", "dir", "rename",
                             "imprimir", "remove", "copy", "salir"};
    const int argumentos[] = {0, 0, 0, 2, 1, 1, 2, 0};
    int leidos, i;

    leidos = sscanf(strcomando, "%99s %99s %99s", orden, argumento1, argumento2);
    if (leidos < 1)
        return 1;

    for (i = 0; orden[i] != '\0'; i++)
        orden[i] = tolower((unsigned char)orden[i]);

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
