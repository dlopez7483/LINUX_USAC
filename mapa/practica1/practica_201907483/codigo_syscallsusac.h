ifndef _SYSCALLS_USAC_H
#define _SYSCALLS_USAC_H

#include <linux/kernel.h>
#include <linux/syscalls.h>

asmlinkage long sys_get_process_cpu_time(pid_t pid);
asmlinkage long sys_wait_for_key(char key);
asmlinkage long sys_get_cpu_temperature(void);

#endif
