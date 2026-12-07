#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct {
    char nombre[30];
    float nota;
} Alumno;

void quitarSaltoDeLinea(char * cadena) {
    char * posicion = strchr(cadena, '\n');
    if (posicion != NULL) {
        *posicion = '\0';
    }
}

float notaMedia(Alumno * v, int n) {
    float nota_media = 0.0;

    for (int i = 0; i < n; i++) {
        nota_media += v[i].nota;
    }

    nota_media = nota_media / n;
    return nota_media;
}

int main() {
    int num_alumnos;
    float nota_alumno;

    printf("Introduce un numero de alumnos : ");
    scanf("%d", &num_alumnos);
    while (getchar() != '\n'); // esto me lo ha añadido gemini para limpiar el buffer

    Alumno * p_arr = NULL;
    p_arr = malloc(sizeof(Alumno) * num_alumnos);

    for (int i = 0; i < num_alumnos; i++) {
        printf("Introduzca el nombre del alumno : ");
        fgets(p_arr[i].nombre, 30, stdin);

        printf("Introduzca la nota del alumno [0.0 - 10.0] : ");
        scanf("%f", &nota_alumno);
        while (getchar() != '\n'); // aqui igual

        while (nota_alumno < 0.0 || nota_alumno > 10.0) {
            printf("ERROR : la nota tiene que estar entre 0.0 y 10.0\n");
            printf("Introduzca la nota del alumno [0.0 - 10.0] : ");
            scanf("%f", &nota_alumno);
            while (getchar() != '\n'); // y aqui tambien iguañ
        }

        p_arr[i].nota = nota_alumno;
    }

    for (int i = 0; i < num_alumnos; i++) {
        printf("Alumno %s -> %f\n", p_arr[i].nombre, p_arr[i].nota);
    }

    printf("\nNota media final : %f\n", notaMedia(p_arr, num_alumnos));
}