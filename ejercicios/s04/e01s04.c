#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char * argv[]) {

    if (argc != 2) {
        fprintf(stderr, "Solo se puede introducir un parametro\n");
        fprintf(stderr, "Uso : a.exe entero\n");
        exit(-1);
    }

    for (int i = 0; i < strlen(argv[1]); i++) {
        if (isdigit(argv[1][i]) == 0) {
            fprintf(stderr, "Solo se puede introducir un numero\n");
            fprintf(stderr, "Uso : a.exe entero\n");
            exit(-1);
        }
    }

    int n = atoi(argv[1]);

    if (n % 2 == 0) {
        fprintf(stdout, "%d es par\n", n);
    } else {
        fprintf(stdout, "%d es impar\n", n);
    }

    int cuadrado = n*n;

    fprintf(stdout, "Cuadrado de %d : %d\n", n, cuadrado);
}