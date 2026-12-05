//ESCUELA--UNIVERSIDAD POLITECNICA DE TULANCINGO
//CARRERA--SISTEMAS ELECTRONICOS Y TELECOMUNICACIONES
//MATERIA--PROGRAMACION ESTRUCTURADA
//NOMBRE--BRAULIO GABRIEL RAMIREZ MARTINEZ
//Aplicacion secuencial de figuras del ahorcado con lectura por linea, arreglo dinamico de structs y apuntadores

#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#ifdef _WIN32
#include <windows.h>
#endif

#define ARCHIVO_FIGURAS "ahorcado.txt"
#define MAX_LINEA_ARCHIVO 256
#define MAX_TITULO 64

typedef struct {
    int numero_fase;
    char titulo[MAX_TITULO];
    char** lineas;       // Arreglo dinamico de apuntadores a cada linea del dibujo
    int num_lineas;      // Cantidad de lineas que conforman esta figura
    int cap_lineas;      // Capacidad reservada para lineas
} FiguraAhorcado;

static void ConfigurarConsolaUTF8(void) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}

static void LimpiarTerminal(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

static void LimpiarFinDeLinea(char* cadena) {
    size_t len = strlen(cadena);

    // Elimina BOM UTF-8 si existe al inicio del archivo
    if (len >= 3 &&
        (unsigned char)cadena[0] == 0xEF &&
        (unsigned char)cadena[1] == 0xBB &&
        (unsigned char)cadena[2] == 0xBF) {
        memmove(cadena, cadena + 3, len - 2);
        len -= 3;
    }

    while (len > 0 && (cadena[len - 1] == '\n' || cadena[len - 1] == '\r')) {
        cadena[len - 1] = '\0';
        len--;
    }
}

static int EsLineaVacia(const char* cadena) {
    for (size_t i = 0; cadena[i] != '\0'; i++) {
        if (cadena[i] != ' ' && cadena[i] != '\t') {
            return 0;
        }
    }
    return 1;
}

static int EsEncabezadoFase(const char* linea, int* fase_out) {
    int num = 0;
    if (sscanf(linea, "Fase %d:", &num) == 1) {
        *fase_out = num;
        return 1;
    }
    return 0;
}

static int AgregarLineaAFigura(FiguraAhorcado* fig, const char* linea) {
    if (fig->num_lineas >= fig->cap_lineas) {
        int nueva_cap = (fig->cap_lineas == 0) ? 8 : fig->cap_lineas * 2;
        char** nuevo_bloque = (char**)realloc(fig->lineas, (size_t)nueva_cap * sizeof(char*));
        if (nuevo_bloque == NULL) {
            return -1;
        }
        fig->lineas = nuevo_bloque;
        fig->cap_lineas = nueva_cap;
    }

    size_t tam = strlen(linea) + 1;
    char* copia = (char*)malloc(tam);
    if (copia == NULL) {
        return -1;
    }
    memcpy(copia, linea, tam);

    fig->lineas[fig->num_lineas] = copia;
    fig->num_lineas++;
    return 0;
}

static void LiberarFiguras(FiguraAhorcado** arreglos_ptr, int* total_ptr) {
    if (arreglos_ptr == NULL || *arreglos_ptr == NULL) {
        return;
    }

    FiguraAhorcado* base = *arreglos_ptr;
    for (int i = 0; i < *total_ptr; i++) {
        FiguraAhorcado* actual = base + i;
        for (int j = 0; j < actual->num_lineas; j++) {
            free(actual->lineas[j]);
        }
        free(actual->lineas);
        actual->lineas = NULL;
        actual->num_lineas = 0;
        actual->cap_lineas = 0;
    }

    free(base);
    *arreglos_ptr = NULL;
    *total_ptr = 0;
}

// Lee ARCHIVO_FIGURAS linea por linea y construye un arreglo dinamico de estructuras FiguraAhorcado
static int CargarSecuenciaFiguras(FiguraAhorcado** arreglos_ptr, int* total_out) {
    FILE* archivo = fopen(ARCHIVO_FIGURAS, "rb");
    if (archivo == NULL) {
        printf("Error: No se pudo abrir \"%s\".\n", ARCHIVO_FIGURAS);
        printf("Asegurate de colocar \"%s\" en la carpeta de trabajo del proyecto.\n", ARCHIVO_FIGURAS);
        return -1;
    }

    FiguraAhorcado* lista = NULL;
    int total = 0;
    int capacidad = 0;
    int indice_actual = -1;

    char linea[MAX_LINEA_ARCHIVO];
    while (fgets(linea, sizeof(linea), archivo) != NULL) {
        LimpiarFinDeLinea(linea);

        int fase_num = 0;
        if (EsEncabezadoFase(linea, &fase_num)) {
            if (total >= capacidad) {
                int nueva_cap = (capacidad == 0) ? 4 : capacidad * 2;
                FiguraAhorcado* crecido = (FiguraAhorcado*)realloc(lista, (size_t)nueva_cap * sizeof(FiguraAhorcado));
                if (crecido == NULL) {
                    fclose(archivo);
                    LiberarFiguras(&lista, &total);
                    return -1;
                }
                lista = crecido;
                capacidad = nueva_cap;
            }

            indice_actual = total;
            FiguraAhorcado* nueva_fig = lista + indice_actual;
            nueva_fig->numero_fase = fase_num;
            snprintf(nueva_fig->titulo, sizeof(nueva_fig->titulo), "%s", linea);
            nueva_fig->lineas = NULL;
            nueva_fig->num_lineas = 0;
            nueva_fig->cap_lineas = 0;
            total++;
        }
        else if (indice_actual >= 0 && !EsLineaVacia(linea)) {
            FiguraAhorcado* fig_activa = lista + indice_actual;
            if (AgregarLineaAFigura(fig_activa, linea) != 0) {
                fclose(archivo);
                LiberarFiguras(&lista, &total);
                return -1;
            }
        }
    }

    if (ferror(archivo)) {
        printf("Error durante la lectura de \"%s\".\n", ARCHIVO_FIGURAS);
        fclose(archivo);
        LiberarFiguras(&lista, &total);
        return -1;
    }

    fclose(archivo);
    *arreglos_ptr = lista;
    *total_out = total;
    return total;
}

// Despliega una estructura FiguraAhorcado mediante un apuntador
static void DesplegarFiguraConApuntador(const FiguraAhorcado* fig, int paso_actual, int total_fases) {
    printf("============================================================\n");
    printf("SECUENCIA DEL AHORCADO | Paso %d de %d | %s\n", paso_actual + 1, total_fases, fig->titulo);
    printf("Dir. struct: %p | Dir. lineas**: %p | Lineas: %d\n",
        (const void*)fig,
        (const void*)fig->lineas,
        fig->num_lineas);
    printf("============================================================\n\n");

    for (int i = 0; i < fig->num_lineas; i++) {
        const char* ptr_linea = *(fig->lineas + i);
        printf("%s\n", ptr_linea);
    }
    printf("\n");
}

static void MostrarResumenMemoria(const FiguraAhorcado* base, int total) {
    printf("=== RESUMEN DE ARREGLO DINAMICO DE ESTRUCTURAS ===\n");
    printf("Direccion base del arreglo dinamico : %p\n", (const void*)base);
    printf("Tamano de cada struct FiguraAhorcado: %zu bytes\n", sizeof(FiguraAhorcado));
    printf("Total de fases cargadas             : %d\n\n", total);

    for (int i = 0; i < total; i++) {
        const FiguraAhorcado* p = base + i;
        printf("  [Elemento %d] ptr=%p | Fase=%d | Lineas=%d | ptr_lineas=%p\n",
            i,
            (const void*)p,
            p->numero_fase,
            p->num_lineas,
            (const void*)p->lineas);
    }
    printf("\nPresiona ENTER para iniciar la secuencia...");
    getchar();
}

int main(void) {
    ConfigurarConsolaUTF8();

    FiguraAhorcado* figuras = NULL;
    int total_figuras = 0;

    if (CargarSecuenciaFiguras(&figuras, &total_figuras) <= 0) {
        return 1;
    }

    LimpiarTerminal();
    MostrarResumenMemoria(figuras, total_figuras);

    int indice = 0;
    int salir = 0;

    while (!salir) {
        LimpiarTerminal();
        FiguraAhorcado* ptr_actual = figuras + indice; // Aritmetica de apuntadores sobre el arreglo dinamico
        DesplegarFiguraConApuntador(ptr_actual, indice, total_figuras);

        printf("[ENTER] Siguiente fase | [a] Anterior | [r] Reiniciar secuencia | [s] Salir\n");
        printf("Opcion: ");

        char entrada[32];
        if (fgets(entrada, sizeof(entrada), stdin) == NULL) {
            break;
        }

        char cmd = 0;
        for (size_t i = 0; entrada[i] != '\0'; i++) {
            if (!isspace((unsigned char)entrada[i])) {
                cmd = (char)tolower((unsigned char)entrada[i]);
                break;
            }
        }

        if (cmd == 0) {
            // ENTER: avanza de forma secuencial
            if (indice + 1 < total_figuras) {
                indice++;
            }
            else {
                printf("\nHas llegado al final de la secuencia (Fase %d). Presiona ENTER para salir o 'r' para repetir: ",
                    ptr_actual->numero_fase);
                char fin_buf[16];
                if (fgets(fin_buf, sizeof(fin_buf), stdin) != NULL &&
                    tolower((unsigned char)fin_buf[0]) == 'r') {
                    indice = 0;
                }
                else {
                    salir = 1;
                }
            }
        }
        else if (cmd == 'a') {
            if (indice > 0) {
                indice--;
            }
            else {
                indice = 0;
            }
        }
        else if (cmd == 'r') {
            indice = 0;
        }
        else if (cmd == 's') {
            salir = 1;
        }
    }

    LiberarFiguras(&figuras, &total_figuras);
    printf("\nMemoria dinamica liberada correctamente.\n");
    return 0;
}