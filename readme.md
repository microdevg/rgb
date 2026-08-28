# Configuración con menuconfig
Los pines GPIO para controlar los colores del LED RGB se pueden configurar directamente desde el menú gráfico del ESP-IDF.

Abre la terminal en la raíz de tu proyecto.

Ejecuta el comando:

```Bash
idf.py menuconfig
```
Navega hacia la opción:


-    Component config  --->
    -    Configuración de LED RGB  ---> Define los pines GPIO según tus conexiones de hardware:

- Número de Pin GPIO para LED Rojo (Por defecto: GPIO 2)
- Número de Pin GPIO para LED Verde (Por defecto: GPIO 0)
- Número de Pin GPIO para LED Azul (Por defecto: GPIO 4)

Presiona S para guardar los cambios y Esc para salir.
