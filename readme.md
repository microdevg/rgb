# Configuración con menuconfig
Los pines GPIO para controlar los colores del LED RGB se pueden configurar directamente desde el menú gráfico del ESP-IDF.

Abre la terminal en la raíz de tu proyecto.

Ejecuta el comando:

```Bash
idf.py menuconfig
```
## Configuracion mediante menuconfig:


 Component config  --->
        Configuración de LED RGB  ---> Define los pines GPIO según tus conexiones de hardware:




![alt text](./imgs/{7C4A4B4D-0FDB-4FFF-81B9-401AEC68C53A}.png)


Presiona S para guardar los cambios y Esc para salir.

#### Importante: modulo no compatible con ESP-IDF v6 O superior.


## Se agrego compatibilidad con NEOPIXEL (ws2812 o similar)
Se debe habilitar en configuraciones. Utiliza un GPIO y hardware RMT.