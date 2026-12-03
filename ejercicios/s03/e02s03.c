#include <stdio.h>
#include <stdlib.h>

int * ampliarArray(int * v, int tamActual, int tamNuevo) {
    int * nuevaDireccion = NULL;
    nuevaDireccion = realloc(v, sizeof(int) * tamNuevo);

    if (nuevaDireccion == NULL) { // realloc ha fallado
        return v;
    } else {
        return nuevaDireccion;
    }
}

int main() {
    int n;
    int contador = 0;
    int numIntroducido = 0;
    int suma = 0; 

    printf("Introduce el tamanio inicial del array : ");
    scanf("%d", &n);

    // reservamos memoria dinamicamente

    int * arr = NULL;
    int * nuevoArr;
    arr = malloc(sizeof(int) * n);

    while (numIntroducido != -1) {

        if (n == contador) {
            nuevoArr = ampliarArray(arr, n, 2*n);
            arr = nuevoArr;
            n = 2*n;
        }

        printf("Introduce el numero de la posicion %d del vector : ", contador);
        scanf("%d", &numIntroducido);

        if (numIntroducido != -1) {
            arr[contador] = numIntroducido;
            contador += 1;
            suma += numIntroducido;
        }
    }

    printf("Total de numeros introducidos : %d\n", contador);
    printf("Suma total : %d\n", suma);

    free(arr);
}