# Justificación de Decisiones de Modularización

1. **Separación lógica por responsabilidades:** Aunque el código fuente se consolidó en un único archivo (`main.c`) para facilitar su compilación directa en entornos como Dev-C++, la arquitectura mantiene una división estricta en tres capas mediante prototipos e implementaciones bien delimitadas:
   - **Validaciones:** Reglas puras de negocio (`validar_nombre_no_vacio`, `validar_nombre_unico`, `validar_dias_vencimiento`).
   - **Gestión de Tareas:** Operaciones sobre la estructura de datos (`agregar_tarea`, `actualizar_tarea`, `mostrar_tareas`).
   - **Interfaz de Consola:** Captura y sanitización de entradas del usuario (`leer_cadena`, `leer_entero`) y flujo del menú en `main`.

2. **Desacoplamiento mediante paso de parámetros y códigos de retorno:** Las funciones de gestión y validación reciben el arreglo de estructuras `Tarea` y los datos por parámetro (utilizando punteros únicamente cuando se requiere modificar la cantidad de elementos). En lugar de imprimir mensajes de error directamente dentro de la lógica de negocio, devuelven códigos enteros (`0` para éxito, negativos para cada tipo de error), permitiendo que `main` controle la comunicación con el usuario.

3. **Reutilización y consistencia de validaciones:** Centralizar las validaciones en funciones independientes evita duplicar condicionales entre el alta y la modificación de tareas, garantizando que ambas operaciones apliquen exactamente las mismas restricciones de integridad.

4. **Seguridad en la lectura de datos:** Se implementaron las funciones auxiliares `leer_cadena` (basada en `fgets`) y `leer_entero` (basada en `strtol`) para evitar desbordamientos de búfer y errores de bucle infinito provocados por el uso directo de `scanf`.
