#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>

/*
    Es posible que este programa de error si intentas ejecutar directamente 
    el ejecutable en tu ordenador si tenemos arquitecturas diferentes. Para
    que funcione tendrias que volver a compilar este archivo con el mismo 
    nombre pero para tu arquitectura de ordenador para que funcione
*/

bool isNumber(const char *s) {
    // 1. Si es NULL o está vacío "", no es un número
    if (s == NULL || s[0] == '\0') {
        return false;
    }

    int i = 0;
    // 2. Si empieza por '+' o '-', debe haber al menos un dígito detrás
    if (s[0] == '+' || s[0] == '-') {
        if (s[1] == '\0') return false;
        i = 1;
    }

    // 3. Todos los caracteres restantes deben ser dígitos ('0'..'9')
    for (; s[i] != '\0'; i++) {
        if (!isdigit((unsigned char)s[i])) {
            return false; // En cuanto encuentra una letra o símbolo, devuelve false
        }
    }

    return true;
}

int main(int argc, char * argv[]) {
    if (argc != 2 || !isNumber(argv[1])) {
        exit(1);
    }

    int n = atoi(argv[1]);
    if (n % 2 == 0) {
        exit(0); 
    } else {
        exit(1);
    }
}