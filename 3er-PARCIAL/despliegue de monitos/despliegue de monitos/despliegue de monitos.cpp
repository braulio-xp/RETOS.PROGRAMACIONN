#include <stdio.h>
#include <stdlib.h>

#ifdef _WIN32
#define LIMPIAR() system("cls")
#else
#define LIMPIAR() system("clear")
#endif

void esperarEnter(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        // Limpia cualquier caracter residual en el buffer
    }
}

void mostrarFase(int fase) {
    LIMPIAR();
    printf("=== JUEGO DEL AHORCADO - FASE %d de 7 ===\n\n", fase);

    switch (fase) {
    case 1:
        printf("   +---+\n");
        printf("   |   |\n");
        printf("       |\n");
        printf("       |\n");
        printf("       |\n");
        printf("       |\n");
        printf(" =========\n");
        break;

    case 2:
        printf("   +---+\n");
        printf("   |   |\n");
        printf("   O   |\n");
        printf("       |\n");
        printf("       |\n");
        printf("       |\n");
        printf(" =========\n");
        break;

    case 3:
        printf("   +---+\n");
        printf("   |   |\n");
        printf("   O   |\n");
        printf("   |   |\n");
        printf("       |\n");
        printf("       |\n");
        printf(" =========\n");
        break;

    case 4:
        printf("   +---+\n");
        printf("   |   |\n");
        printf("   O   |\n");
        printf("  /|   |\n");
        printf("       |\n");
        printf("       |\n");
        printf(" =========\n");
        break;

    case 5:
        printf("   +---+\n");
        printf("   |   |\n");
        printf("   O   |\n");
        printf("  /|\\  |\n");
        printf("       |\n");
        printf("       |\n");
        printf(" =========\n");
        break;

    case 6:
        printf("   +---+\n");
        printf("   |   |\n");
        printf("   O   |\n");
        printf("  /|\\  |\n");
        printf("  /    |\n");
        printf("       |\n");
        printf(" =========\n");
        break;

    case 7:
        printf("   +---+\n");
        printf("   |   |\n");
        printf("   O   |\n");
        printf("  /|\\  |\n");
        printf("  / \\  |\n");
        printf("       |\n");
        printf(" =========\n");
        printf("\n  ¡AHORCADO! Fin de la secuencia.\n");
        break;
    }

    if (fase < 7) {
        printf("\nPresiona ENTER para avanzar a la siguiente fase...");
    }
    else {
        printf("\nPresiona ENTER para salir...");
    }
}

int main(void) {
    for (int fase = 1; fase <= 7; fase++) {
        mostrarFase(fase);
        esperarEnter();
    }

    return 0;
}