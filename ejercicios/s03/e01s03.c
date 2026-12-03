#include <stdio.h>
#include <stdlib.h>

void calcularEstadistica(int * v, int n, float * media, int * maximo, int * minimo) {
    
    *media = v[0];
    *maximo = v[0];
    *minimo = v[0];

    for (int i = 0; i < n; i++) {
        *media += v[i];

        if (v[i] > *maximo) {
            *maximo = v[i];
        }

        if (v[i] < *minimo) {
            *minimo = v[i];
        }
    }

    *media /= n;
}

int main() {
    int n;

    printf("Introduce un numero mayor que 0 : ");
    scanf("%d", &n);

    // reservamos memoria dinamicamente

    int * arr = NULL;
    arr = malloc(sizeof(int) * n);

    for (int i = 0; i < n; i++) {
        printf("Introduce el entero de la posicion %d del vector : ", i);
        scanf("%d", &arr[i]);
    }

    float media;
    int maximo, minimo;

    calcularEstadistica(arr, n, &media, &maximo, &minimo);

    printf("Media : %f\n", media);
    printf("Maximo : %d\n", maximo);
    printf("Minimo : %d\n", minimo);

    free(arr);
    return 0;
}