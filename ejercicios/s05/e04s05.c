#include <stdio.h>
#include <unistd.h>
#include <stdbool.h>
#include <stdlib.h>
#include <sys/wait.h>

int main() {
    int pid, status, codigo;
    char n[64]; // cadena de hasta máximo 64 caracteres
    bool esPar = false;

    printf("Introduce un numero por teclado : ");
    scanf("%s", n);

    char * argumentos[] = {"./par", n, NULL};

    pid = fork();

    if (pid == -1) {
        fprintf(stderr, "Ha habido problemas al crear el proceso hijo\n");
    } else {
        if (pid == 0) {
            execvp("./par", argumentos);
        } else {
            wait(&status);
          	if (WIFEXITED(status)) {
				codigo = WEXITSTATUS(status);
			}

			if (codigo == 0) {
				fprintf(stdout, "El número es par\n");
			} else {
				fprintf(stdout, "El número es impar o inválido\n");
			}
        }
    }
}