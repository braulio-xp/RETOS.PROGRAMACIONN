//ESCUELA--UNIVERSIDAD POLITECNICA DE TULANCINGO
//CARRERA--SISTEMAS ELECTRONICOS Y TELECOMUNICACIONES
//MATERIA--PROGRAMACION ESTRUCTURADA
//NOMBRE--BRAULIO GABRIEL RAMIREZ MARTINEZ
//Programa que lee diccionario.csv en UTF-8 y devuelve una palabra aleatoria con acentos y diereses

#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#endif

#define ARCHIVO_DICCIONARIO "diccionario.csv"
#define MAX_PALABRA 256

static void configurar_consola_utf8(void) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}

static void limpiar_salto_y_bom(char* linea) {
    size_t len = strlen(linea);

    // Elimina BOM UTF-8 (EF BB BF) si el archivo lo trae al inicio
    if (len >= 3 &&
        (unsigned char)linea[0] == 0xEF &&
        (unsigned char)linea[1] == 0xBB &&
        (unsigned char)linea[2] == 0xBF) {
        memmove(linea, linea + 3, len - 2);
        len -= 3;
    }

    while (len > 0 && (linea[len - 1] == '\n' || linea[len - 1] == '\r' || linea[len - 1] == ' ' || linea[len - 1] == '\t')) {
        linea[len - 1] = '\0';
        len--;
    }
}

// Selecciona una palabra aleatoria usando reservorio (no necesita cargar todo en un arreglo fijo)
static int obtener_palabra_aleatoria(char* palabra_salida, size_t tam_salida) {
    FILE* archivo = fopen(ARCHIVO_DICCIONARIO, "rb");
    if (archivo == NULL) {
        printf("Error: No se pudo abrir \"%s\".\n", ARCHIVO_DICCIONARIO);
        printf("Asegurate de que este en la misma carpeta del proyecto.\n");
        return -1;
    }

    char buffer[MAX_PALABRA];
    int total_validas = 0;
    palabra_salida[0] = '\0';

    while (fgets(buffer, sizeof(buffer), archivo) != NULL) {
        limpiar_salto_y_bom(buffer);
        if (buffer[0] == '\0') {
            continue;
        }

        total_validas++;
        // Con probabilidad 1 / total_validas, elige esta palabra
        if ((rand() % total_validas) == 0) {
            snprintf(palabra_salida, tam_salida, "%s", buffer);
        }
    }

    if (ferror(archivo)) {
        printf("Error al leer \"%s\".\n", ARCHIVO_DICCIONARIO);
        fclose(archivo);
        return -1;
    }

    fclose(archivo);

    if (total_validas == 0) {
        printf("El archivo \"%s\" no contiene palabras.\n", ARCHIVO_DICCIONARIO);
        return -1;
    }

    return 0;
}

int main(void) {
    configurar_consola_utf8();
    srand((unsigned int)time(NULL));

    char palabra[MAX_PALABRA];
    if (obtener_palabra_aleatoria(palabra, sizeof(palabra)) != 0) {
        return 1;
    }

    printf("%s\n", palabra);
    return 0;
}
