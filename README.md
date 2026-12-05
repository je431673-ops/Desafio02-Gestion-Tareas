# Sistema de Gestión de Tareas (Desafío 02 - Lenguaje C)

Aplicación de consola desarrollada en lenguaje C bajo el paradigma de programación estructurada y diseño modular. Permite administrar un listado de tareas aplicando validaciones de integridad de datos.

## Estructura del Proyecto
- `main.c`: Código fuente completo organizado en secciones modulares:
  - **Módulo de Validaciones:** Funciones independientes para comprobar nombre no vacío, unicidad de nombre (sin distinguir mayúsculas/minúsculas) y días de vencimiento mayores a cero.
  - **Módulo de Gestión de Tareas:** Operaciones principales (`agregar_tarea`, `actualizar_tarea` y `mostrar_tareas`) desacopladas de la entrada/salida del menú.
  - **Módulo de Interfaz de Consola:** Lectura segura de datos (`leer_cadena`, `leer_entero`) y menú interactivo en `main`.
- `docs/pseudocodigo.md`: Algoritmo general actualizado del sistema.
- `docs/justificacion.md`: Justificación de las decisiones de diseño modular.

## Compilación y Ejecución
### Desde Dev-C++ (Windows)
1. Abrir el archivo `main.c` en Dev-C++.
2. Presionar **F11** (Compilar y Ejecutar).

### Desde Terminal (GCC)
```bash
gcc -Wall -Wextra main.c -o sistema_tareas
./sistema_tareas
```
