//ESCUELA--UNIVERSIDAD POLITECNICA DE TULANCINGO
//CARRERA--SISTEMAS ELECTRONICOS Y TELECOMUNICACIONES
//MATERIA--PROGRAMACION ESTRUCTURADA
//NOMBRE--BRAULIO GABRIEL RAMIREZ MARTINEZ
//Juego del ahorcado completo con lectura UTF-8 de diccionario.csv y despliegue desde ahorcado.txt

#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#ifdef _WIN32
#include <windows.h>
#endif

#define ARCHIVO_AHORCADO "ahorcado.txt"
#define ARCHIVO_DICCIONARIO "diccionario.csv"

#define MAX_FASES 7
#define MAX_ERRORES (MAX_FASES - 1) /* 6 errores = Fase 6 */
#define TAM_BUFFER_ARCHIVO 4096
#define MAX_LINEA_DICT 256
#define MAX_BYTES_PALABRA 256
#define MAX_CARACTERES 64

typedef struct {
    char utf8[8];     // Representacion en minuscula UTF-8 (ej. "ñ", "ü", "á", "a")
    char base;        // Letra base ascii para facilitar adivinar (ej. 'a', 'e', 'i', 'o', 'u', 'n')
    int es_letra;     // 1 si es letra, 0 si es espacio/guion/etc.
    int descubierta;  // 1 si ya fue adivinada
} CaracterPalabra;

static void LimpiarTerminal(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

static void ConfigurarConsolaUTF8(void) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}

static void LimpiarSaltoYBom(char* linea) {
    size_t len = strlen(linea);

    if (len >= 3 &&
        (unsigned char)linea[0] == 0xEF &&
        (unsigned char)linea[1] == 0xBB &&
        (unsigned char)linea[2] == 0xBF) {
        memmove(linea, linea + 3, len - 2);
        len -= 3;
    }

    while (len > 0 &&
        (linea[len - 1] == '\n' || linea[len - 1] == '\r' ||
            linea[len - 1] == ' ' || linea[len - 1] == '\t')) {
        linea[len - 1] = '\0';
        len--;
    }
}

// Lee ARCHIVO_AHORCADO y extrae cada "Fase X:" en fases[0..6]
static int CargarFasesDesdeArchivo(char fases[MAX_FASES][TAM_BUFFER_ARCHIVO]) {
    FILE* archivo = fopen(ARCHIVO_AHORCADO, "rb");
    if (archivo == NULL) {
        printf("Error: No se pudo abrir \"%s\".\n", ARCHIVO_AHORCADO);
        printf("Asegurate de que este en la misma carpeta que el programa.\n");
        return -1;
    }

    char contenido[TAM_BUFFER_ARCHIVO];
    size_t bytesLeidos = fread(contenido, 1, sizeof(contenido) - 1, archivo);
    contenido[bytesLeidos] = '\0';
    fclose(archivo);

    LimpiarSaltoYBom(contenido);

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

            while (longitud > 0 &&
                (fases[f][longitud - 1] == '\n' ||
                    fases[f][longitud - 1] == '\r' ||
                    fases[f][longitud - 1] == ' ')) {
                fases[f][longitud - 1] = '\0';
                longitud--;
            }

            fasesCargadas++;
        }
    }

    return fasesCargadas;
}

static void DesplegarFase(const char fases[MAX_FASES][TAM_BUFFER_ARCHIVO], int fase) {
    if (fase < 0 || fase >= MAX_FASES) {
        printf("Fase fuera de rango (%d).\n", fase);
        return;
    }
    printf("%s\n", fases[fase]);
}

// Obtiene una palabra aleatoria de ARCHIVO_DICCIONARIO usando muestreo por reservorio
static int ObtenerPalabraAleatoria(char* palabra_salida, size_t tam_salida) {
    FILE* archivo = fopen(ARCHIVO_DICCIONARIO, "rb");
    if (archivo == NULL) {
        printf("Error: No se pudo abrir \"%s\".\n", ARCHIVO_DICCIONARIO);
        printf("Asegurate de que este en la misma carpeta que el programa.\n");
        return -1;
    }

    char buffer[MAX_LINEA_DICT];
    int total_validas = 0;
    palabra_salida[0] = '\0';

    while (fgets(buffer, sizeof(buffer), archivo) != NULL) {
        LimpiarSaltoYBom(buffer);
        if (buffer[0] == '\0') {
            continue;
        }

        total_validas++;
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
        printf("El archivo \"%s\" no tiene palabras validas.\n", ARCHIVO_DICCIONARIO);
        return -1;
    }

    return 0;
}

// Convierte un caracter UTF-8 (1 o 2 bytes comunes en espanol) a minuscula y asigna letra base
static int NormalizarCaracterUTF8(const char* src, char out_utf8[8], char* out_base) {
    unsigned char b0 = (unsigned char)src[0];
    if (b0 == '\0') {
        return 0;
    }

    out_base[0] = 0;

    // ASCII de 1 byte
    if (b0 < 0x80) {
        char c = (char)tolower(b0);
        out_utf8[0] = c;
        out_utf8[1] = '\0';

        if (isalpha((unsigned char)c)) {
            *out_base = c;
            return 1;
        }
        return 1;
    }

    // Secuencia UTF-8 de 2 bytes (incluye acentos, dieresis y enie en espanol: C3 xx)
    unsigned char b1 = (unsigned char)src[1];
    if (b1 == '\0') {
        out_utf8[0] = (char)b0;
        out_utf8[1] = '\0';
        return 1;
    }

    out_utf8[0] = (char)b0;
    out_utf8[1] = (char)b1;
    out_utf8[2] = '\0';

    if (b0 == 0xC3) {
        switch (b1) {
            // Mayusculas -> minusculas
        case 0x81: out_utf8[1] = (char)0xA1; *out_base = 'a'; break; // Á -> á
        case 0x89: out_utf8[1] = (char)0xA9; *out_base = 'e'; break; // É -> é
        case 0x8D: out_utf8[1] = (char)0xAD; *out_base = 'i'; break; // Í -> í
        case 0x93: out_utf8[1] = (char)0xB3; *out_base = 'o'; break; // Ó -> ó
        case 0x9A: out_utf8[1] = (char)0xBA; *out_base = 'u'; break; // Ú -> ú
        case 0x9C: out_utf8[1] = (char)0xBC; *out_base = 'u'; break; // Ü -> ü
        case 0x91: out_utf8[1] = (char)0xB1; *out_base = 'n'; break; // Ñ -> ñ

            // Minusculas con tilde / dieresis / enie
        case 0xA1: *out_base = 'a'; break; // á
        case 0xA9: *out_base = 'e'; break; // é
        case 0xAD: *out_base = 'i'; break; // í
        case 0xB3: *out_base = 'o'; break; // ó
        case 0xBA: *out_base = 'u'; break; // ú
        case 0xBC: *out_base = 'u'; break; // ü
        case 0xB1: *out_base = 'n'; break; // ñ
        default: break;
        }
        return 2;
    }

    // Otros caracteres UTF-8 multibyte (3 o 4 bytes)
    if ((b0 & 0xE0) == 0xC0) return 2;
    if ((b0 & 0xF0) == 0xE0) {
        int len = 1;
        while (len < 3 && src[len] != '\0') {
            out_utf8[len] = src[len];
            len++;
        }
        out_utf8[len] = '\0';
        return len;
    }
    if ((b0 & 0xF8) == 0xF0) {
        int len = 1;
        while (len < 4 && src[len] != '\0') {
            out_utf8[len] = src[len];
            len++;
        }
        out_utf8[len] = '\0';
        return len;
    }

    return 1;
}

static int ParsearPalabra(const char* raw, CaracterPalabra chars_out[MAX_CARACTERES]) {
    int count = 0;
    size_t i = 0;
    size_t len = strlen(raw);

    while (i < len && count < MAX_CARACTERES - 1) {
        char norm[8];
        char base = 0;
        int avanzados = NormalizarCaracterUTF8(raw + i, norm, &base);
        if (avanzados <= 0) {
            break;
        }

        snprintf(chars_out[count].utf8, sizeof(chars_out[count].utf8), "%s", norm);
        chars_out[count].base = base;

        if (strcmp(norm, " ") == 0) {
            chars_out[count].es_letra = 0;
            chars_out[count].descubierta = 1;
        }
        else if (base != 0) {
            chars_out[count].es_letra = 1;
            chars_out[count].descubierta = 0;
        }
        else {
            // Guiones u otros signos se muestran directamente
            chars_out[count].es_letra = 0;
            chars_out[count].descubierta = 1;
        }

        count++;
        i += (size_t)avanzados;
    }

    return count;
}

static int PalabraCompleta(const CaracterPalabra chars[], int total_chars) {
    for (int i = 0; i < total_chars; i++) {
        if (chars[i].es_letra && !chars[i].descubierta) {
            return 0;
        }
    }
    return 1;
}

static void MostrarTablero(const char fases[MAX_FASES][TAM_BUFFER_ARCHIVO],
    int errores,
    const CaracterPalabra chars[],
    int total_chars,
    const char usadas[][8],
    int total_usadas,
    const char* mensaje) {
    LimpiarTerminal();
    DesplegarFase(fases, errores);

    printf("\nPalabra: ");
    for (int i = 0; i < total_chars; i++) {
        if (strcmp(chars[i].utf8, " ") == 0) {
            printf("  ");
        }
        else if (chars[i].descubierta) {
            printf("%s ", chars[i].utf8);
        }
        else {
            printf("_ ");
        }
    }

    printf("\nErrores: %d / %d\n", errores, MAX_ERRORES);

    printf("Letras usadas: ");
    if (total_usadas == 0) {
        printf("ninguna");
    }
    else {
        for (int i = 0; i < total_usadas; i++) {
            printf("%s ", usadas[i]);
        }
    }
    printf("\n");

    if (mensaje != NULL && mensaje[0] != '\0') {
        printf("\n>> %s\n", mensaje);
    }
}

int main(void) {
    ConfigurarConsolaUTF8();
    srand((unsigned int)time(NULL));

    char fases[MAX_FASES][TAM_BUFFER_ARCHIVO];
    if (CargarFasesDesdeArchivo(fases) <= 0) {
        return 1;
    }

    char jugar_otra = 's';
    do {
        char palabra_cruda[MAX_BYTES_PALABRA];
        if (ObtenerPalabraAleatoria(palabra_cruda, sizeof(palabra_cruda)) != 0) {
            return 1;
        }

        CaracterPalabra chars[MAX_CARACTERES];
        int total_chars = ParsearPalabra(palabra_cruda, chars);
        if (total_chars <= 0) {
            printf("No se pudo procesar la palabra del diccionario.\n");
            return 1;
        }

        char usadas[MAX_CARACTERES][8];
        int total_usadas = 0;
        int errores = 0;
        char mensaje[200] = "Nueva palabra cargada desde el diccionario. Pon una letra.";

        while (errores < MAX_ERRORES && !PalabraCompleta(chars, total_chars)) {
            MostrarTablero(fases, errores, chars, total_chars, usadas, total_usadas, mensaje);

            char entrada[64];
            printf("\nPon una letra: ");
            if (fgets(entrada, sizeof(entrada), stdin) == NULL) {
                break;
            }
            LimpiarSaltoYBom(entrada);

            char letra_norm[8] = { 0 };
            char letra_base = 0;
            size_t pos = 0;
            size_t len_ent = strlen(entrada);

            while (pos < len_ent) {
                char tmp_utf8[8];
                char tmp_base = 0;
                int adv = NormalizarCaracterUTF8(entrada + pos, tmp_utf8, &tmp_base);
                if (adv <= 0) break;

                if (strcmp(tmp_utf8, " ") != 0 && strcmp(tmp_utf8, "\t") != 0) {
                    snprintf(letra_norm, sizeof(letra_norm), "%s", tmp_utf8);
                    letra_base = tmp_base;
                    break;
                }
                pos += (size_t)adv;
            }

            if (letra_norm[0] == '\0') {
                snprintf(mensaje, sizeof(mensaje), "Entrada vacia. Escribe una letra.");
                continue;
            }

            int ya_usada = 0;
            for (int i = 0; i < total_usadas; i++) {
                if (strcmp(usadas[i], letra_norm) == 0) {
                    ya_usada = 1;
                    break;
                }
            }

            if (ya_usada) {
                snprintf(mensaje, sizeof(mensaje), "Ya habias usado '%s'. Intenta con otra.", letra_norm);
                continue;
            }

            if (total_usadas < MAX_CARACTERES) {
                snprintf(usadas[total_usadas], sizeof(usadas[total_usadas]), "%s", letra_norm);
                total_usadas++;
            }

            int acierto = 0;
            for (int i = 0; i < total_chars; i++) {
                if (chars[i].es_letra) {
                    int coincide_exacto = (strcmp(chars[i].utf8, letra_norm) == 0);
                    int coincide_base = (letra_base != 0 && chars[i].base == letra_base);
                    if (coincide_exacto || coincide_base) {
                        chars[i].descubierta = 1;
                        acierto = 1;
                    }
                }
            }

            if (acierto) {
                snprintf(mensaje, sizeof(mensaje), "Bien! La letra '%s' esta en la palabra. Continua.", letra_norm);
            }
            else {
                errores++;
                snprintf(mensaje, sizeof(mensaje), "Error! '%s' no esta. Avanzas a Fase %d.", letra_norm, errores);
            }
        }

        if (PalabraCompleta(chars, total_chars)) {
            for (int i = 0; i < total_chars; i++) {
                chars[i].descubierta = 1;
            }
            MostrarTablero(fases, errores, chars, total_chars, usadas, total_usadas,
                "Ganaste! Adivinaste la palabra.");
        }
        else {
            for (int i = 0; i < total_chars; i++) {
                chars[i].descubierta = 1;
            }
            MostrarTablero(fases, MAX_ERRORES, chars, total_chars, usadas, total_usadas,
                "Perdiste! Llegaste a la Fase 6.");
        }

        printf("\nQuieres jugar otra ronda? (s/n): ");
        char resp[16];
        if (fgets(resp, sizeof(resp), stdin) != NULL) {
            jugar_otra = (char)tolower((unsigned char)resp[0]);
        }
        else {
            jugar_otra = 'n';
        }

    } while (jugar_otra == 's');

    return 0;
}