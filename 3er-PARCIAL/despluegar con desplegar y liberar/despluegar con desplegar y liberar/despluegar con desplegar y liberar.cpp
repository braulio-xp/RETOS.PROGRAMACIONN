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
#include <ctype.h>

#define MAX_PALABRA 100
#define MAX_ERRORES (MAX_FASES - 1) /* 6 errores = Fase 6 */

static void limpiar_salto(char* texto) {
    size_t len = strlen(texto);
    while (len > 0 && (texto[len - 1] == '\n' || texto[len - 1] == '\r')) {
        texto[len - 1] = '\0';
        len--;
    }
}

static char normalizar_letra(char c) {
    return (char)tolower((unsigned char)c);
}

static void mostrar_tablero(const char fases[MAX_FASES][TAM_BUFFER_ARCHIVO],
    int errores,
    const char* palabra,
    const int descubiertas[],
    const int letras_usadas[26],
    const char* mensaje) {
    LimpiarTerminal();
    DesplegarFase(fases, errores);

    printf("\nPalabra: ");
    size_t n = strlen(palabra);
    for (size_t i = 0; i < n; i++) {
        if (palabra[i] == ' ') {
            printf("  ");
        }
        else if (descubiertas[i]) {
            printf("%c ", palabra[i]);
        }
        else {
            printf("_ ");
        }
    }

    printf("\nErrores: %d / %d\n", errores, MAX_ERRORES);

    printf("Letras usadas: ");
    int hay_usadas = 0;
    for (int i = 0; i < 26; i++) {
        if (letras_usadas[i]) {
            printf("%c ", (char)('a' + i));
            hay_usadas = 1;
        }
    }
    if (!hay_usadas) {
        printf("ninguna");
    }
    printf("\n");

    if (mensaje != NULL && mensaje[0] != '\0') {
        printf("\n>> %s\n", mensaje);
    }
}

static int palabra_completa(const char* palabra, const int descubiertas[]) {
    size_t n = strlen(palabra);
    for (size_t i = 0; i < n; i++) {
        if (palabra[i] != ' ' && !descubiertas[i]) {
            return 0;
        }
    }
    return 1;
}

int main(void) {
    char fases[MAX_FASES][TAM_BUFFER_ARCHIVO];

    if (CargarFasesDesdeArchivo(fases) <= 0) {
        return 1;
    }

    char palabra[MAX_PALABRA];
    int descubiertas[MAX_PALABRA] = { 0 };
    int letras_usadas[26] = { 0 };
    int errores = 0;
    char mensaje[160] = "Comienza el juego. Ingresa una letra.";

    LimpiarTerminal();
    printf("=== JUEGO DEL AHORCADO ===\n");
    printf("Ingresa la palabra secreta: ");

    if (fgets(palabra, sizeof(palabra), stdin) == NULL) {
        return 1;
    }
    limpiar_salto(palabra);

    int tiene_letras = 0;
    for (size_t i = 0; palabra[i] != '\0'; i++) {
        if (isalpha((unsigned char)palabra[i])) {
            palabra[i] = normalizar_letra(palabra[i]);
            tiene_letras = 1;
        }
        else if (palabra[i] == ' ') {
            descubiertas[i] = 1;
        }
    }

    if (!tiene_letras) {
        printf("La palabra debe contener al menos una letra.\n");
        return 1;
    }

    while (errores < MAX_ERRORES && !palabra_completa(palabra, descubiertas)) {
        mostrar_tablero(fases, errores, palabra, descubiertas, letras_usadas, mensaje);

        char entrada[32];
        printf("\nPon una letra: ");
        if (fgets(entrada, sizeof(entrada), stdin) == NULL) {
            break;
        }

        char letra = 0;
        for (size_t i = 0; entrada[i] != '\0'; i++) {
            if (isalpha((unsigned char)entrada[i])) {
                letra = normalizar_letra(entrada[i]);
                break;
            }
        }

        if (letra == 0) {
            snprintf(mensaje, sizeof(mensaje), "Entrada no valida. Escribe una letra (a-z).");
            continue;
        }

        int idx = letra - 'a';
        if (letras_usadas[idx]) {
            snprintf(mensaje, sizeof(mensaje), "Ya habias usado la letra '%c'. Intenta con otra.", letra);
            continue;
        }

        letras_usadas[idx] = 1;

        int acierto = 0;
        for (size_t i = 0; palabra[i] != '\0'; i++) {
            if (palabra[i] == letra) {
                descubiertas[i] = 1;
                acierto = 1;
            }
        }

        if (acierto) {
            snprintf(mensaje, sizeof(mensaje), "Bien hecho! La letra '%c' si esta. Continua.", letra);
        }
        else {
            errores++;
            snprintf(mensaje, sizeof(mensaje), "Fallaste! La letra '%c' no esta. Avanza a Fase %d.", letra, errores);
        }
    }

    if (palabra_completa(palabra, descubiertas)) {
        for (size_t i = 0; palabra[i] != '\0'; i++) {
            descubiertas[i] = 1;
        }
        mostrar_tablero(fases, errores, palabra, descubiertas, letras_usadas,
            "Felicidades! Adivinaste la palabra.");
    }
    else {
        mostrar_tablero(fases, MAX_ERRORES, palabra, descubiertas, letras_usadas,
            "Te quedaste sin intentos. Mono completo en Fase 6.");
        printf("La palabra era: %s\n", palabra);
    }

    return 0;
}