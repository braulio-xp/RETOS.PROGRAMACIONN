//ESCUELA--UNIVERSIDAD POLITECNICA DE TULANCINGO
//CARRERA--SISTEMAS ELECTRONICOS Y TELECOMUNICACIONES
//MATERIA--PROGRAMACION ESTRUCTURADA
//NOMBRE--BRAULIO GABRIEL RAMIREZ MARTINEZ

#ifndef DESPLIEGUE_H
#define DESPLIEGUE_H

#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ARCHIVO_AHORCADO "ahorcado.txt"
#define MAX_FASES 7
#define TAM_BUFFER_ARCHIVO 4096

// Limpia la consola segun el sistema operativo
static inline void LimpiarTerminal(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// Lee ARCHIVO_AHORCADO y extrae cada "Fase X:" en fases[0..6].
// Retorna el numero de fases cargadas o -1 si ocurre un error al abrir el archivo.
static inline int CargarFasesDesdeArchivo(char fases[MAX_FASES][TAM_BUFFER_ARCHIVO]) {
    FILE* archivo = fopen(ARCHIVO_AHORCADO, "r");
    if (archivo == NULL) {
        printf("Error: No se pudo abrir el archivo \"%s\".\n", ARCHIVO_AHORCADO);
        printf("Asegurate de que esta en la misma carpeta que el programa.\n");
        return -1;
    }

    char contenido[TAM_BUFFER_ARCHIVO];
    size_t bytesLeidos = fread(contenido, 1, sizeof(contenido) - 1, archivo);
    contenido[bytesLeidos] = '\0';
    fclose(archivo);

    for (int i = 0; i < MAX_FASES; i++) {
        fases[i][0] = '\0';
    }

    int fasesCargadas = 0;
    for (int f = 0; f < MAX_FASES; f++) {
        char etiqueta[32];
        snprintf(etiqueta, sizeof(etiqueta), "Fase %d:", f);

        char* inicio = strstr(contenido, etiqueta);
        if (inicio != NULL) {
            char siguienteEtiqueta[32];
            char* fin = NULL;

            if (f + 1 < MAX_FASES) {
                snprintf(siguienteEtiqueta, sizeof(siguienteEtiqueta), "Fase %d:", f + 1);
                fin = strstr(inicio, siguienteEtiqueta);
            }

            size_t longitud = (fin != NULL) ? (size_t)(fin - inicio) : strlen(inicio);
            if (longitud >= TAM_BUFFER_ARCHIVO) {
                longitud = TAM_BUFFER_ARCHIVO - 1;
            }

            memcpy(fases[f], inicio, longitud);
            fases[f][longitud] = '\0';

            // Recorta saltos de linea o espacios sobrantes al final
            while (longitud > 0 && (fases[f][longitud - 1] == '\n' || fases[f][longitud - 1] == '\r' || fases[f][longitud - 1] == ' ')) {
                fases[f][longitud - 1] = '\0';
                longitud--;
            }

            fasesCargadas++;
        }
    }

    return fasesCargadas;
}

// Despliega una fase especifica (0 a 6) ya cargada en el arreglo fases
static inline void DesplegarFase(const char fases[MAX_FASES][TAM_BUFFER_ARCHIVO], int fase) {
    if (fase < 0 || fase >= MAX_FASES) {
        printf("Fase fuera de rango (%d).\n", fase);
        return;
    }
    printf("%s\n", fases[fase]);
}

#endif // DESPLIEGUE_H
int main(void) {
    char fases[MAX_FASES][TAM_BUFFER_ARCHIVO];

    if (CargarFasesDesdeArchivo(fases) <= 0) {
        return 1;
    }

    LimpiarTerminal();

    for (int f = 0; f < MAX_FASES; f++) {
        DesplegarFase(fases, f);
        printf("\n");
    }

    return 0;
}