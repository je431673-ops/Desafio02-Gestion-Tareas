# Pseudocódigo Actualizado - Sistema de Gestión de Tareas

```text
INICIO PROGRAMA

ESTRUCTURA Tarea
    nombre: Cadena
    dias_vencimiento: Entero
    estado: Cadena
FIN ESTRUCTURA

// --- MÓDULO DE VALIDACIONES ---

FUNCION validar_nombre_no_vacio(nombre: Cadena) -> Entero
    SI nombre ES NULO ENTONCES RETORNAR 0 FIN SI
    PARA CADA caracter EN nombre HACER
        SI caracter NO ES espacio ENTONCES
            RETORNAR 1
        FIN SI
    FIN PARA
    RETORNAR 0
FIN FUNCION

FUNCION validar_nombre_unico(nombre: Cadena, lista: Arreglo de Tarea, cantidad: Entero) -> Entero
    PARA i <- 0 HASTA cantidad - 1 HACER
        SI comparar_sin_mayusculas(lista[i].nombre, nombre) == 1 ENTONCES
            RETORNAR 0
        FIN SI
    FIN PARA
    RETORNAR 1
FIN FUNCION

FUNCION validar_dias_vencimiento(dias: Entero) -> Entero
    SI dias > 0 ENTONCES
        RETORNAR 1
    SINO
        RETORNAR 0
    FIN SI
FIN FUNCION

// --- MÓDULO DE GESTIÓN DE TAREAS ---

FUNCION agregar_tarea(lista: Arreglo de Tarea, cantidad: Referencia Entero, nombre: Cadena, dias: Entero) -> Entero
    SI cantidad >= MAX_TAREAS ENTONCES RETORNAR -1 FIN SI
    SI validar_nombre_no_vacio(nombre) == 0 ENTONCES RETORNAR -2 FIN SI
    SI validar_nombre_unico(nombre, lista, cantidad) == 0 ENTONCES RETORNAR -3 FIN SI
    SI validar_dias_vencimiento(dias) == 0 ENTONCES RETORNAR -4 FIN SI

    lista[cantidad].nombre <- nombre
    lista[cantidad].dias_vencimiento <- dias
    lista[cantidad].estado <- "Pendiente"
    cantidad <- cantidad + 1
    RETORNAR 0
FIN FUNCION

FUNCION actualizar_tarea(lista: Arreglo de Tarea, cantidad: Entero, nombre_actual: Cadena, nuevo_nombre: Cadena, nuevos_dias: Entero, nuevo_estado: Cadena) -> Entero
    indice <- BUSCAR posicion de nombre_actual EN lista (ignorando mayúsculas)
    SI indice == -1 ENTONCES RETORNAR -1 FIN SI

    SI nuevo_nombre NO ESTA VACIO ENTONCES
        SI validar_nombre_no_vacio(nuevo_nombre) == 0 ENTONCES RETORNAR -2 FIN SI
        SI nuevo_nombre != lista[indice].nombre Y validar_nombre_unico(nuevo_nombre, lista, cantidad) == 0 ENTONCES
            RETORNAR -2
        FIN SI
    FIN SI

    SI nuevos_dias != -1 Y validar_dias_vencimiento(nuevos_dias) == 0 ENTONCES
        RETORNAR -3
    FIN SI

    SI nuevo_nombre NO ESTA VACIO ENTONCES lista[indice].nombre <- nuevo_nombre FIN SI
    SI nuevos_dias != -1 ENTONCES lista[indice].dias_vencimiento <- nuevos_dias FIN SI
    SI validar_nombre_no_vacio(nuevo_estado) == 1 ENTONCES lista[indice].estado <- nuevo_estado FIN SI

    RETORNAR 0
FIN FUNCION

FUNCION mostrar_tareas(lista: Arreglo de Tarea, cantidad: Entero) -> Entero
    SI cantidad == 0 ENTONCES
        IMPRIMIR "No hay tareas registradas en el sistema."
        RETORNAR 0
    FIN SI
    PARA i <- 0 HASTA cantidad - 1 HACER
        IMPRIMIR i + 1, lista[i].nombre, lista[i].dias_vencimiento, lista[i].estado
    FIN PARA
    RETORNAR cantidad
FIN FUNCION

// --- PROGRAMA PRINCIPAL ---

PROCEDIMIENTO main()
    DEFINIR lista_tareas[MAX_TAREAS] como Tarea
    DEFINIR cantidad_tareas <- 0
    REPETIR
        IMPRIMIR Menú (1. Agregar, 2. Actualizar, 3. Mostrar, 4. Salir)
        opcion <- leer_entero("Seleccione una opcion (1-4): ")
        SEGUN opcion HACER
            CASO 1:
                nombre <- leer_cadena()
                dias <- leer_entero()
                resultado <- agregar_tarea(lista_tareas, cantidad_tareas, nombre, dias)
                IMPRIMIR mensaje según código de resultado
            CASO 2:
                SI cantidad_tareas == 0 ENTONCES
                    IMPRIMIR "No hay tareas para actualizar"
                SINO
                    Leer nombre_actual, nuevo_nombre, nuevos_dias, nuevo_estado
                    resultado <- actualizar_tarea(lista_tareas, cantidad_tareas, nombre_actual, nuevo_nombre, nuevos_dias, nuevo_estado)
                    IMPRIMIR mensaje según código de resultado
                FIN SI
            CASO 3:
                mostrar_tareas(lista_tareas, cantidad_tareas)
            CASO 4:
                IMPRIMIR "Saliendo del sistema..."
            DEFECTO:
                IMPRIMIR "Opción inválida"
        FIN SEGUN
    HASTA QUE opcion == 4
FIN PROCEDIMIENTO

FIN PROGRAMA
```
