[README.md](https://github.com/user-attachments/files/35940531/README.md)
# Sistema de Gestión de Tareas - Desafío 03 (Lenguaje C)

Aplicación de consola desarrollada en **lenguaje C** que evoluciona el sistema modular anterior incorporando gestión dinámica de memoria mediante **punteros**, baja de registros, **ordenamiento por burbuja** y algoritmos de **búsqueda secuencial y binaria** con medición de rendimiento en tiempo real.

## Características Principales
1. **Gestión Dinámica con Punteros (`GestorTareas`):** Uso de `malloc`, `realloc` y `free` junto con aritmética de punteros (`*(g->datos + i)`) e intercambio directo de estructuras (`intercambiar_tareas(Tarea *a, Tarea *b)`).
2. **Operaciones CRUD Completas:**
   - **Agregar tarea:** Valida nombre no vacío, unicidad (ignorando mayúsculas/minúsculas) y días > 0.
   - **Actualizar tarea:** Modificación parcial o total conservando validaciones.
   - **Eliminar tarea:** Baja con confirmación (`S/N`) y compactación de memoria mediante desplazamiento por punteros.
   - **Mostrar tareas:** Panel estadístico (Pendientes, Completadas, Urgentes) y tabla formateada.
3. **Ordenamiento por Burbuja (Bubble Sort):**
   - Por **días de vencimiento** (priorización de tareas urgentes) con corte anticipado `O(n)` en el mejor caso.
   - Alfabético por **nombre** (precondición para búsqueda binaria).
4. **Algoritmos de Búsqueda con Métricas:**
   - **Búsqueda Secuencial (`O(n)`):** Recorrido lineal con conteo de comparaciones.
   - **Búsqueda Binaria (`O(log n)`):** Ordena alfabéticamente y divide el espacio de búsqueda a la mitad en cada paso.
5. **Carga de Datos de Prueba:** Opción rápida en el menú para poblar 6 tareas de ejemplo y evaluar los algoritmos.

## Compilación y Ejecución
### En Dev-C++ (Windows)
1. Abrir `main_desafio_03_mejorado.c` (o `main.c`).
2. Presionar **F11** (Compilar y Ejecutar).

### En Terminal (GCC)
```bash
gcc -Wall -Wextra main_desafio_03_mejorado.c -o sistema_tareas_v3
./sistema_tareas_v3
```
