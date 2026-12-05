/*
 * Autor: Braulio Gabriel Ramirez Martinez
 * Programa: Calculadora con menu en un solo archivo
 */
#include <stdio.h>

void mostrar_menu(void) {
    printf("\n==============================\n");
    printf("      CALCULADORA EN C/C++    \n");
    printf("==============================\n");
    printf("1. Sumar\n");
    printf("2. Restar\n");
    printf("3. Multiplicar\n");
    printf("4. Dividir\n");
    printf("5. Salir\n");
    printf("Elige una opcion: ");
}

double sumar(double a, double b) {
    return a + b;
}

double restar(double a, double b) {
    return a - b;
}

double multiplicar(double a, double b) {
    return a * b;
}

double dividir(double a, double b) {
    return a / b;
}

static void limpiar_entrada(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

int main(void) {
    int opcion = 0;
    double num1 = 0.0, num2 = 0.0, resultado = 0.0;

    do {
        mostrar_menu();

        if (scanf_s("%d", &opcion) != 1) {
            printf("Error: ingresa un numero valido.\n");
            limpiar_entrada();
            opcion = 0;
            continue;
        }
        limpiar_entrada();

        if (opcion >= 1 && opcion <= 4) {
            printf("Ingresa el primer numero: ");
            if (scanf_s("%lf", &num1) != 1) {
                printf("Error: numero invalido.\n");
                limpiar_entrada();
                continue;
            }

            printf("Ingresa el segundo numero: ");
            if (scanf_s("%lf", &num2) != 1) {
                printf("Error: numero invalido.\n");
                limpiar_entrada();
                continue;
            }
            limpiar_entrada();
        }

        switch (opcion) {
        case 1:
            resultado = sumar(num1, num2);
            printf("Resultado: %.2f\n", resultado);
            break;
        case 2:
            resultado = restar(num1, num2);
            printf("Resultado: %.2f\n", resultado);
            break;
        case 3:
            resultado = multiplicar(num1, num2);
            printf("Resultado: %.2f\n", resultado);
            break;
        case 4:
            if (num2 == 0.0) {
                printf("Error: no se puede dividir entre cero.\n");
            }
            else {
                resultado = dividir(num1, num2);
                printf("Resultado: %.2f\n", resultado);
            }
            break;
        case 5:
            printf("Saliendo del programa...\n");
            break;
        default:
            printf("Opcion no valida. Intenta del 1 al 5.\n");
            break;
        }
    } while (opcion != 5);

    return 0;
}