setup_per_cpu_areas();
smp_prepare_boot_cpu(); /* arch-specific boot-cpu hooks */
boot_cpu_hotplug_init();
printk(KERN_ALERT "Bienvenido a la distribucion de David lopez, 201907483");

pr_notice("Kernel command line: %s\n", saved_command_line);
/* parameters may set static keys */
jump_label_init();
parse_early_param();
after_dashes = parse_args("Booting kernel",
                          static_command_line, __start___param,
                          __stop___param - __start___param,
                          -1, -1, NULL, &unknown_bootoption);
