#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <stdbool.h>

int main() {

    int pid, pid2;

    for (int i = 0; i < 4; i++) {
        pid = fork();
        if (pid == -1) { // ERROR
            fprintf(stdout, "Ha habido un problema creando un hijo\n");
            exit(-1);
        } else {
            if (pid == 0) { // soy el hijo
                fprintf(stdout, "Soy un hijo : \n- num : %d\n- pid : %d\n- pid de papá : %d\n\n", i, getpid(), getppid());
				fflush(stdout);
				if (i == 0) {
					pid2 = fork();
					if (pid2 == -1) { // error creando al nieto
						fprintf(stdout, "Error creando al nieto\n");
						exit(-1);
					} else if (pid2 == 0) { // soy el nieto
						fprintf(stdout, "\tSoy un nieto : \n\t- num : %d\n\t- pid : %d\n\t- pid de papá : %d\n\n", i, getpid(), getppid());
						fflush(stdout);
						exit(0);
					} else { // padre del nieto
						wait(NULL); // esperamos a que termine el nieto
					}
				}
				exit(0); // el hijo termina aquí para no crear bisnietos
            }
        }
    }

	for (int i = 0; i < 4; i++) {
		wait(NULL); // el padre espera por cada uno de los hijos
	}

	/*
		Cabe destacar, que la salida de este programa puede no estar sincronizada por falta
		de concurrencia
	*/
}