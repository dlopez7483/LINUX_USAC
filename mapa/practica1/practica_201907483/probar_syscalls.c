#include <stdio.h>
#include <unistd.h>
#include <sys/syscall.h>
#include <stdlib.h>

#define SYS_GET_PROCESS_CPU_TIME 548
#define SYS_WAIT_FOR_KEY 549
#define SYS_GET_CPU_TEMPERATURE 550

void mostrar_menu() {
    printf("\n--- MENU ---\n");
    printf("1. Obtener tiempo de CPU de un proceso\n");
    printf("2. Esperar una tecla especifica\n");
    printf("3. Obtener temperatura de la CPU\n");
    printf("4. Salir\n");
    printf("Seleccione una opción: ");
}

int main() {
    int opcion;
    pid_t pid = getpid();

    while (1) {
        mostrar_menu();
        scanf("%d", &opcion);

        switch (opcion) {
            case 1: {
                long cpu_time = syscall(SYS_GET_PROCESS_CPU_TIME, pid);
                if (cpu_time < 0) {
                    perror("Error en get_process_cpu_time");
                } else {
                    printf("Tiempo de CPU usado por PID %d: %ld ms\n", pid, cpu_time);
                }
                break;
            }
            case 2: {
                char key;
                printf("Ingrese la tecla a esperar: ");
                scanf(" %c", &key);
                printf("Presiona '%c' para continuar...\n", key);
                syscall(SYS_WAIT_FOR_KEY, key);
                printf("Tecla detectada, continuando...\n");
                break;
            }
            case 3: {
                long temp = syscall(SYS_GET_CPU_TEMPERATURE);
                if (temp < 0) {
                    perror("Error en get_cpu_temperature");
                } else {
                    printf("Temperatura de la CPU: %ld °C\n", temp);
                }
                break;
            }
            case 4:
                printf("Saliendo del programa...\n");
                return 0;
            default:
                printf("Opción no válida, intenta de nuevo.\n");
        }
    }

    return 0;
}
