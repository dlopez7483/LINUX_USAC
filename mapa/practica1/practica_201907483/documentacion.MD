
## Universidad de San Carlos de Guatemala, 6 de marzo 2025

## Universidad de San Carlos de Guatemala, 6 de marzo 2025

## Facultad de Ingeniería

## Escuela de Ciencias y Sistemas

## Sistemas Operativos 2

## Segundo Semestre 2024




---
# Practica 1

```js
David Eduardo Lopez Morales
201907483
```

---
# Informe de la documentacion para configuracion de entorno, USAC Linux. 
---

## CONTENIDO
* [Preparando el entorno](#preparacion)
* [Configuarando el Kernel](#configuracion)
* [Compilando el Kernel](#compilacion)
* [Instalando el Kernel](#instalacion)
* [Mostrar configuraciones del nuevo kernel](#mostrar)
* [Errores Encontrados](#errores)
<!-- toc! -->

---

#   Preparando entorno

### Para este documento se utilizo una maquina virtual VMWARE usando linux mint como distribución


- ### Actualizar paquetes antes de empezar culquier configuracion:

    ```bash
    $   sudo apt update

    $   sudo apt upgrade
    ```

- ###  Instalacion de todas las dependecias necesarias

    ```bash
    $   sudo apt install build-essential libncurses-dev bison flex libssl-dev libelf-dev fakeroot dwarves
    ```
    

- ### Se descargo kernel de la pagina oficial de Linux https://kernel.org/ 

    ![](https://i.ibb.co/Jj86WVf/Captura-de-pantalla-2024-08-15-213113.png)




- ### Luego de Descargarlo procederemos a descomprimirlo, con el siguiente comando  

    ```bash
    $   tar -xf linux-6.6.8.tar.xz
    ```

   

#	Configurando el Kernel

## Nombre del kernel mostrado por uname sea “USAC Linux”

- #### Luego de dirigirnos a la carpeta del kernel previamete descargado, se abrira el archivo uts.h que tiene las especificaciones del sistema

    ```bash
    $   cd linux-6.8

    $   nano include/linux/uts.h
    ```

- ### Una vez ya abierto el archvio debera de buscar la siguiente linea de codigo:


    ```c
        //Buscar
        #define UTS_SYSNAME "Linux-6.8"

        //Remplazar
        #define UTS_SYSNAME "USAC Linux"
    ```

    ![alt text](image.png)

- ### usaremos las combinaciones; Ctrl + O, Enter, Ctrl + x 

## Mensaje personalizado al registro de inicio del kernel.

- ### Siempre ubicandonos en la carpeta del linux proviamente descargado, abriremos el archivo main.c 

    ```bash
    $    nano init/main.c
    ```
- ### Ya abierto el archivo presionamos Ctrl + w para buscar el nombre de la funcion llamada, start_kernel(void), que es donde se inician las rutinas principales del kernel.

    ```c
    printk(KERN_ALERT "mensaje de bienvenida");
    ```

![alt text](imagen_kernel_void.png)


