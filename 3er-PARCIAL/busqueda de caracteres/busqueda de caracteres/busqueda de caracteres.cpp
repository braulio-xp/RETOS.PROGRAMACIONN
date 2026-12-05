#include <stdio.h>
#include <string.h>

int main() {
    char texto[200];
    char objetivo;
    int contador = 0;
    size_t longitud;

    printf("Ingresa una cadena de texto: ");
    if (fgets(texto, sizeof(texto), stdin) == NULL) {
        return 1;
    }

    // Elimina el salto de linea '\n' que agrega fgets al final, si existe
    longitud = strlen(texto);
    if (longitud > 0 && texto[longitud - 1] == '\n') {
        texto[longitud - 1] = '\0';
        longitud--;
    }

    printf("Ingresa el caracter a buscar: ");
    scanf(" %c", &objetivo); // El espacio antes de %c ignora espacios o saltos previos

    printf("\nResultados de la busqueda para '%c':\n", objetivo);
    for (size_t i = 0; i < longitud; i++) {
        if (texto[i] == objetivo) {
            printf("- Encontrado en el indice %zu (posicion %zu)\n", i, i + 1);
            contador++;
        }
    }

    if (contador == 0) {
        printf("El caracter '%c' no se encontro en el texto.\n", objetivo);
    }
    else {
        printf("Total de coincidencias: %d\n", contador);
    }

    return 0;
}