#include <linux/kernel.h>
#include <linux/syscalls.h>
#include <linux/sched.h>
#include <linux/pid.h>
#include <linux/input.h>
#include <linux/fs.h>
#include <linux/uaccess.h>

/* Syscall para obtener el tiempo de CPU de un proceso */
SYSCALL_DEFINE1(get_process_cpu_time, pid_t, pid)
{
    struct task_struct *task;
    struct pid *pid_struct;
    unsigned long cpu_time;

    pid_struct = find_get_pid(pid);
    if (!pid_struct)
        return -ESRCH; // Error: Proceso no encontrado

    task = pid_task(pid_struct, PIDTYPE_PID);
    if (!task)
        return -ESRCH;

    // Calcular el tiempo de CPU en milisegundos
    cpu_time = (task->utime + task->stime) * 1000 / HZ;

    return cpu_time;
}

/* Syscall para esperar una tecla específica */
SYSCALL_DEFINE1(wait_for_key, char, key)
{
    struct input_event ev;
    struct file *f;
    int ret;

    // Abrir el dispositivo de teclado
    f = filp_open("/dev/input/event0", O_RDONLY, 0);
    if (IS_ERR(f))
        return -ENOENT; // Error si el dispositivo no existe

    // Leer eventos hasta que se presione la tecla deseada
    while ((ret = kernel_read(f, &ev, sizeof(struct input_event), &f->f_pos)) > 0) {
        if (ev.type == EV_KEY && ev.value == 1) { // Se presionó una tecla
            if (ev.code == key) {
                printk(KERN_INFO "Tecla %c presionada\n", key);
                break;
            }
        }
    }

    filp_close(f, NULL);
    return 0;
}

/* Syscall para obtener la temperatura de la CPU */
SYSCALL_DEFINE0(get_cpu_temperature)
{
    struct file *f;
    char buf[8];
    int temp;
    loff_t pos = 0;

    // Abrir el archivo de temperatura
    f = filp_open("/sys/class/thermal/thermal_zone0/temp", O_RDONLY, 0);
    if (IS_ERR(f))
        return -ENOENT;  // Error si el archivo no existe

    // Leer el valor de temperatura
    kernel_read(f, buf, sizeof(buf) - 1, &pos);
    buf[sizeof(buf) - 1] = '\0'; // Asegurar que el buffer tiene fin de cadena

    filp_close(f, NULL);

    sscanf(buf, "%d", &temp);
    return temp / 1000; // Convertir miligrados Celsius a grados Celsius
}
