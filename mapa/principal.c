#include <stdio.h>
#include <sys/syscall.h>
#include <unistd.h>

#define __NR_my_syscall_get_time 335  
#define __NR_my_syscall_uptime 336   
#define __NR_my_syscall_get_logs 337 

int main()
{
    long time = syscall(__NR_my_syscall_get_time);
    printf("Hora actual en segundos: %ld\n", time);

    long uptime = syscall(__NR_my_syscall_uptime);
    printf("Tiempo de actividad: %ld segundos\n", uptime);

    char logs[1024];
    syscall(__NR_my_syscall_get_logs, logs);
    printf("Últimos 5 mensajes del log:\n%s\n", logs);

    return 0;
}
