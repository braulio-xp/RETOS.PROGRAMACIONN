//ESCUELA--UNIVERSIDAD POLITECNICA DE TULANCINGO
//CARRERA--SISTEMAS ELECTRONICOS Y TELECOMUNICACIONES
//MATERIA--PROGRAMACION ESTRUCTURADA
//NOMBRE--BRAULIO GABRIEL RAMIREZ MARTINEZ
//Aplicacion que demuestra arreglos de estructuras con apuntadores en C

#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif

#include <stdio.h>
#include <stdlib.h>

#ifdef _WIN32
#include <windows.h>
#endif

#define NUM_PRACTICAS 4

typedef struct {
    int id;
    const char* titulo;
    float calificacion;
    float* ptr_calificacion; // Apuntador hacia el campo calificacion de esta misma estructura
} Practica;

static void ConfigurarConsolaUTF8(void) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}

// Recorre el arreglo de estructuras usando un apuntador a Practica
static void MostrarConApuntador(Practica* base, int cantidad) {
    printf("\n--- DESPLIEGUE USANDO ARITMETICA DE APUNTADORES (ptr + i) ---\n");
    for (int i = 0; i < cantidad; i++) {
        Practica* actual = base + i; // Apunta al i-esimo elemento del arreglo de estructuras
        printf("Indice [%d] | Dir. struct: %p | ID: %d | Tema: %-28s | Calificacion: %.2f (via ->: %.2f, via *ptr_cal: %.2f)\n",
            i,
            (void*)actual,
            actual->id,
            actual->titulo,
            (*actual).calificacion,
            actual->calificacion,
            *(actual->ptr_calificacion));
    }
}

// Modifica calificaciones directamente a traves de un apuntador al arreglo de estructuras
static void AplicarBonificacion(Practica* base, int cantidad, float extra) {
    printf("\n--- ACTUALIZACION DE CALIFICACIONES CON APUNTADORES (+%.2f) ---\n", extra);
    for (Practica* p = base; p < base + cantidad; p++) {
        float anterior = p->calificacion;
        *(p->ptr_calificacion) += extra;
        if (*(p->ptr_calificacion) > 10.0f) {
            *(p->ptr_calificacion) = 10.0f;
        }
        printf("ID %d (%s): %.2f -> %.2f [Dir. calificacion: %p]\n",
            p->id,
            p->titulo,
            anterior,
            p->calificacion,
            (void*)p->ptr_calificacion);
    }
}

static float CalcularPromedio(const Practica* base, int cantidad) {
    float suma = 0.0f;
    for (int i = 0; i < cantidad; i++) {
        suma += (base + i)->calificacion;
    }
    return (cantidad > 0) ? (suma / (float)cantidad) : 0.0f;
}

int main(void) {
    ConfigurarConsolaUTF8();

    // 1. Arreglo de estructuras
    Practica practicas[NUM_PRACTICAS] = {
        { 1, "Arreglos unidimensionales", 9.0f, NULL },
        { 2, "Estructuras (struct)",      8.5f, NULL },
        { 3, "Apuntadores y memoria",     9.2f, NULL },
        { 4, "Archivos y cadenas UTF-8",  8.8f, NULL }
    };

    // Enlaza el apuntador interno de cada estructura a su propia calificacion
    for (int i = 0; i < NUM_PRACTICAS; i++) {
        practicas[i].ptr_calificacion = &practicas[i].calificacion;
    }

    // 2. Apuntador que apunta al inicio del arreglo de estructuras
    Practica* ptr_practicas = practicas;

    printf("=== ARREGLOS DE ESTRUCTURAS CON APUNTADORES ===\n");
    printf("Direccion base del arreglo 'practicas': %p\n", (void*)practicas);
    printf("Valor del apuntador 'ptr_practicas'  : %p\n", (void*)ptr_practicas);
    printf("Tamano de una estructura Practica    : %zu bytes\n", sizeof(Practica));

    // Mostrar estado inicial usando apuntadores
    MostrarConApuntador(ptr_practicas, NUM_PRACTICAS);

    // Modificar datos a traves del apuntador
    AplicarBonificacion(ptr_practicas, NUM_PRACTICAS, 0.5f);

    // Mostrar estado final y promedio
    MostrarConApuntador(ptr_practicas, NUM_PRACTICAS);

    float promedio = CalcularPromedio(ptr_practicas, NUM_PRACTICAS);
    printf("\nPromedio general del arreglo: %.2f\n", promedio);

    return 0;
}