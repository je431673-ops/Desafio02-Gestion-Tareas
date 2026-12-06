#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* ============================================================================
 * CONSTANTES Y ESTRUCTURAS DE DATOS
 * ============================================================================ */
#define CAPACIDAD_INICIAL 10
#define MAX_NOMBRE 80
#define MAX_ESTADO 25

typedef struct {
    char nombre[MAX_NOMBRE];
    int dias_vencimiento;
    char estado[MAX_ESTADO];
} Tarea;

/* Estructura para gestionar el arreglo dinÃ¡mico mediante punteros */
typedef struct {
    Tarea *datos;
    int cantidad;
    int capacidad;
    int ordenada_por_nombre; /* Bandera de estado para optimizar bÃºsqueda binaria */
} GestorTareas;

/* ============================================================================
 * PROTOTIPOS DE FUNCIONES
 * ============================================================================ */
/* GestiÃ³n de Memoria DinÃ¡mica */
int inicializar_gestor(GestorTareas *gestor, int capacidad_inicial);
int redimensionar_gestor(GestorTareas *gestor);
void liberar_gestor(GestorTareas *gestor);

/* Utilidades y Validaciones */
int comparar_cadenas_sin_mayus(const char *s1, const char *s2);
int comparar_orden_alfabetico(const char *s1, const char *s2);
int validar_nombre_no_vacio(const char *nombre);
int validar_nombre_unico(const char *nombre, const Tarea *lista, int cantidad);
int validar_dias_vencimiento(int dias);
void intercambiar_tareas(Tarea *a, Tarea *b);

/* Operaciones CRUD con Punteros */
int agregar_tarea(GestorTareas *gestor, const char *nombre, int dias_vencimiento);
int actualizar_tarea(GestorTareas *gestor, const char *nombre_actual,
                     const char *nuevo_nombre, int nuevos_dias, const char *nuevo_estado);
int eliminar_tarea(GestorTareas *gestor, const char *nombre_eliminar);
void mostrar_tareas(const GestorTareas *gestor);
void mostrar_resumen(const GestorTareas *gestor);
void cargar_datos_prueba(GestorTareas *gestor);

/* Algoritmos de Ordenamiento (Burbuja / Bubble Sort con mÃ©tricas) */
void ordenar_burbuja_vencimiento(GestorTareas *gestor, int *comparaciones, int *intercambios);
void ordenar_burbuja_nombre(GestorTareas *gestor, int *comparaciones, int *intercambios);

/* Algoritmos de BÃºsqueda (con contador de pasos/comparaciones) */
int busqueda_secuencial(const GestorTareas *gestor, const char *nombre_buscado, int *comparaciones);
int busqueda_binaria(GestorTareas *gestor, const char *nombre_buscado, int *comparaciones);

/* Interfaz de Consola */
void leer_cadena(const char *mensaje, char *buffer, int tamano);
int leer_entero(const char *mensaje);
int confirmar_accion(const char *mensaje);

/* ============================================================================
 * IMPLEMENTACIÃ“N: GESTIÃ“N DE MEMORIA DINÃMICA (PUNTEROS)
 * ============================================================================ */
int inicializar_gestor(GestorTareas *gestor, int capacidad_inicial) {
    gestor->datos = (Tarea *)malloc((size_t)capacidad_inicial * sizeof(Tarea));
    if (gestor->datos == NULL) {
        return 0;
    }
    gestor->cantidad = 0;
    gestor->capacidad = capacidad_inicial;
    gestor->ordenada_por_nombre = 1;
    return 1;
}

int redimensionar_gestor(GestorTareas *gestor) {
    int nueva_capacidad = gestor->capacidad * 2;
    Tarea *nuevo_bloque = (Tarea *)realloc(gestor->datos, (size_t)nueva_capacidad * sizeof(Tarea));
    if (nuevo_bloque == NULL) {
        return 0;
    }
    gestor->datos = nuevo_bloque;
    gestor->capacidad = nueva_capacidad;
    return 1;
}

void liberar_gestor(GestorTareas *gestor) {
    if (gestor->datos != NULL) {
        free(gestor->datos);
        gestor->datos = NULL;
    }
    gestor->cantidad = 0;
    gestor->capacidad = 0;
}

/* ============================================================================
 * IMPLEMENTACIÃ“N: UTILIDADES Y VALIDACIONES
 * ============================================================================ */
int comparar_cadenas_sin_mayus(const char *s1, const char *s2) {
    while (*s1 && *s2) {
        if (tolower((unsigned char)*s1) != tolower((unsigned char)*s2)) {
            return 0;
        }
        s1++;
        s2++;
    }
    return (*s1 == '\0' && *s2 == '\0');
}

int comparar_orden_alfabetico(const char *s1, const char *s2) {
    while (*s1 && *s2) {
        int c1 = tolower((unsigned char)*s1);
        int c2 = tolower((unsigned char)*s2);
        if (c1 != c2) {
            return c1 - c2;
        }
        s1++;
        s2++;
    }
    return tolower((unsigned char)*s1) - tolower((unsigned char)*s2);
}

int validar_nombre_no_vacio(const char *nombre) {
    if (nombre == NULL) return 0;
    while (*nombre != '\0') {
        if (!isspace((unsigned char)*nombre)) {
            return 1;
        }
        nombre++;
    }
    return 0;
}

int validar_nombre_unico(const char *nombre, const Tarea *lista, int cantidad) {
    const Tarea *ptr = lista;
    const Tarea *fin = lista + cantidad;
    while (ptr < fin) {
        if (comparar_cadenas_sin_mayus(ptr->nombre, nombre)) {
            return 0;
        }
        ptr++;
    }
    return 1;
}

int validar_dias_vencimiento(int dias) {
    return (dias > 0) ? 1 : 0;
}

void intercambiar_tareas(Tarea *a, Tarea *b) {
    Tarea temp = *a;
    *a = *b;
    *b = temp;
}

/* ============================================================================
 * IMPLEMENTACIÃ“N: OPERACIONES CRUD CON PUNTEROS
 * ============================================================================ */
int agregar_tarea(GestorTareas *gestor, const char *nombre, int dias_vencimiento) {
    Tarea *destino;

    if (!validar_nombre_no_vacio(nombre)) return -2;
    if (!validar_nombre_unico(nombre, gestor->datos, gestor->cantidad)) return -3;
    if (!validar_dias_vencimiento(dias_vencimiento)) return -4;

    /* Expandir memoria dinÃ¡micamente si se alcanzÃ³ la capacidad actual */
    if (gestor->cantidad >= gestor->capacidad) {
        if (!redimensionar_gestor(gestor)) {
            return -1; /* Error de asignaciÃ³n de memoria */
        }
    }

    destino = gestor->datos + gestor->cantidad;

    strncpy(destino->nombre, nombre, MAX_NOMBRE - 1);
    destino->nombre[MAX_NOMBRE - 1] = '\0';

    destino->dias_vencimiento = dias_vencimiento;

    strncpy(destino->estado, "Pendiente", MAX_ESTADO - 1);
    destino->estado[MAX_ESTADO - 1] = '\0';

    gestor->cantidad++;
    gestor->ordenada_por_nombre = 0;
    return 0;
}

int actualizar_tarea(GestorTareas *gestor, const char *nombre_actual,
                     const char *nuevo_nombre, int nuevos_dias, const char *nuevo_estado) {
    int dummy_cmp = 0;
    int indice = busqueda_secuencial(gestor, nombre_actual, &dummy_cmp);
    Tarea *objetivo;

    if (indice == -1) return -1;

    objetivo = gestor->datos + indice;

    if (nuevo_nombre != NULL && nuevo_nombre[0] != '\0') {
        if (!validar_nombre_no_vacio(nuevo_nombre)) return -2;
        if (!comparar_cadenas_sin_mayus(objetivo->nombre, nuevo_nombre)) {
            if (!validar_nombre_unico(nuevo_nombre, gestor->datos, gestor->cantidad)) return -2;
        }
    }

    if (nuevos_dias != -1) {
        if (!validar_dias_vencimiento(nuevos_dias)) return -3;
    }

    if (nuevo_nombre != NULL && nuevo_nombre[0] != '\0') {
        strncpy(objetivo->nombre, nuevo_nombre, MAX_NOMBRE - 1);
        objetivo->nombre[MAX_NOMBRE - 1] = '\0';
        gestor->ordenada_por_nombre = 0;
    }
    if (nuevos_dias != -1) {
        objetivo->dias_vencimiento = nuevos_dias;
    }
    if (nuevo_estado != NULL && validar_nombre_no_vacio(nuevo_estado)) {
        strncpy(objetivo->estado, nuevo_estado, MAX_ESTADO - 1);
        objetivo->estado[MAX_ESTADO - 1] = '\0';
    }

    return 0;
}

int eliminar_tarea(GestorTareas *gestor, const char *nombre_eliminar) {
    int dummy_cmp = 0;
    int indice = busqueda_secuencial(gestor, nombre_eliminar, &dummy_cmp);
    Tarea *actual;
    Tarea *ultimo;

    if (indice == -1) return -1;

    actual = gestor->datos + indice;
    ultimo = gestor->datos + (gestor->cantidad - 1);

    /* Desplazamiento en memoria mediante aritmÃ©tica de punteros */
    while (actual < ultimo) {
        *actual = *(actual + 1);
        actual++;
    }

    gestor->cantidad--;
    return 0;
}

void mostrar_tareas(const GestorTareas *gestor) {
    int i;
    const Tarea *ptr = gestor->datos;

    if (gestor->cantidad == 0) {
        printf("\n[Aviso] No hay tareas registradas en el sistema.\n");
        return;
    }

    printf("\n+-----+----------------------------------+------------+-----------------+-----------+\n");
    printf("| %-3s | %-32s | %-10s | %-15s | %-9s |\n",
           "Nro", "Nombre de la Tarea", "Vence (d)", "Estado", "Prioridad");
    printf("+-----+----------------------------------+------------+-----------------+-----------+\n");

    for (i = 0; i < gestor->cantidad; i++, ptr++) {
        const char *prioridad = "Normal";
        if (comparar_cadenas_sin_mayus(ptr->estado, "Completada")) {
            prioridad = "Listo";
        } else if (ptr->dias_vencimiento <= 2) {
            prioridad = "! URGENTE";
        } else if (ptr->dias_vencimiento <= 5) {
            prioridad = "Media";
        }

        printf("| %-3d | %-32.32s | %-10d | %-15.15s | %-9s |\n",
               i + 1,
               ptr->nombre,
               ptr->dias_vencimiento,
               ptr->estado,
               prioridad);
    }
    printf("+-----+----------------------------------+------------+-----------------+-----------+\n");
}

void mostrar_resumen(const GestorTareas *gestor) {
    const Tarea *ptr = gestor->datos;
    const Tarea *fin = gestor->datos + gestor->cantidad;
    int completadas = 0;
    int urgentes = 0;

    while (ptr < fin) {
        if (comparar_cadenas_sin_mayus(ptr->estado, "Completada")) {
            completadas++;
        } else if (ptr->dias_vencimiento <= 2) {
            urgentes++;
        }
        ptr++;
    }

    printf("[Estado del Sistema: %d tarea(s) | Pendientes: %d | Completadas: %d | Urgentes: %d]\n",
           gestor->cantidad, gestor->cantidad - completadas, completadas, urgentes);
}

void cargar_datos_prueba(GestorTareas *gestor) {
    int agregadas = 0;
    if (agregar_tarea(gestor, "Entregar Desafio 03 en C", 2) == 0) agregadas++;
    if (agregar_tarea(gestor, "Estudiar Punteros y Memoria", 5) == 0) agregadas++;
    if (agregar_tarea(gestor, "Armar Diagramas de Flujo", 1) == 0) agregadas++;
    if (agregar_tarea(gestor, "Subir commits a GitHub", 3) == 0) agregadas++;
    if (agregar_tarea(gestor, "Repasar Complejidad Big-O", 7) == 0) agregadas++;
    if (agregar_tarea(gestor, "Preparar Defensa Oral", 10) == 0) agregadas++;

    printf("\n[OK] Se cargaron %d tareas de prueba correctamente.\n", agregadas);
}

/* ============================================================================
 * IMPLEMENTACIÃ“N: ALGORITMOS DE ORDENAMIENTO (BURBUJA / BUBBLE SORT)
 * ============================================================================ */
void ordenar_burbuja_vencimiento(GestorTareas *gestor, int *comparaciones, int *intercambios) {
    int i, j, hubo_intercambio;
    *comparaciones = 0;
    *intercambios = 0;

    for (i = 0; i < gestor->cantidad - 1; i++) {
        hubo_intercambio = 0;
        for (j = 0; j < gestor->cantidad - i - 1; j++) {
            Tarea *actual = gestor->datos + j;
            Tarea *siguiente = gestor->datos + j + 1;
            (*comparaciones)++;
            if (actual->dias_vencimiento > siguiente->dias_vencimiento) {
                intercambiar_tareas(actual, siguiente);
                (*intercambios)++;
                hubo_intercambio = 1;
            }
        }
        if (!hubo_intercambio) break;
    }
    gestor->ordenada_por_nombre = 0;
}

void ordenar_burbuja_nombre(GestorTareas *gestor, int *comparaciones, int *intercambios) {
    int i, j, hubo_intercambio;
    *comparaciones = 0;
    *intercambios = 0;

    for (i = 0; i < gestor->cantidad - 1; i++) {
        hubo_intercambio = 0;
        for (j = 0; j < gestor->cantidad - i - 1; j++) {
            Tarea *actual = gestor->datos + j;
            Tarea *siguiente = gestor->datos + j + 1;
            (*comparaciones)++;
            if (comparar_orden_alfabetico(actual->nombre, siguiente->nombre) > 0) {
                intercambiar_tareas(actual, siguiente);
                (*intercambios)++;
                hubo_intercambio = 1;
            }
        }
        if (!hubo_intercambio) break;
    }
    gestor->ordenada_por_nombre = 1;
}

/* ============================================================================
 * IMPLEMENTACIÃ“N: ALGORITMOS DE BÃšSQUEDA
 * ============================================================================ */
int busqueda_secuencial(const GestorTareas *gestor, const char *nombre_buscado, int *comparaciones) {
    int i;
    const Tarea *ptr = gestor->datos;
    *comparaciones = 0;

    for (i = 0; i < gestor->cantidad; i++, ptr++) {
        (*comparaciones)++;
        if (comparar_cadenas_sin_mayus(ptr->nombre, nombre_buscado)) {
            return i;
        }
    }
    return -1;
}

int busqueda_binaria(GestorTareas *gestor, const char *nombre_buscado, int *comparaciones) {
    int izquierda = 0;
    int derecha = gestor->cantidad - 1;
    int cmp_orden = 0, swp_orden = 0;

    *comparaciones = 0;
    if (gestor->cantidad == 0) return -1;

    /* Ordenar alfabÃ©ticamente solo si aÃºn no estÃ¡ ordenada por nombre */
    if (!gestor->ordenada_por_nombre) {
        ordenar_burbuja_nombre(gestor, &cmp_orden, &swp_orden);
        printf("[Info] Arreglo ordenado alfabeticamente (%d comparaciones, %d intercambios).\n",
               cmp_orden, swp_orden);
    }

    while (izquierda <= derecha) {
        int medio = izquierda + (derecha - izquierda) / 2;
        Tarea *ptr_medio = gestor->datos + medio;
        int cmp;

        (*comparaciones)++;
        cmp = comparar_orden_alfabetico(ptr_medio->nombre, nombre_buscado);

        if (cmp == 0) {
            return medio;
        } else if (cmp < 0) {
            izquierda = medio + 1;
        } else {
            derecha = medio - 1;
        }
    }
    return -1;
}

/* ============================================================================
 * IMPLEMENTACIÃ“N: INTERFAZ DE CONSOLA Y PROGRAMA PRINCIPAL
 * ============================================================================ */
void leer_cadena(const char *mensaje, char *buffer, int tamano) {
    printf("%s", mensaje);
    if (fgets(buffer, tamano, stdin) != NULL) {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        }
    }
}

int leer_entero(const char *mensaje) {
    char buffer[50];
    char *fin;
    long valor;

    while (1) {
        leer_cadena(mensaje, buffer, sizeof(buffer));
        if (buffer[0] == '\0') {
            printf("[Error] Debe ingresar un numero entero.\n");
            continue;
        }
        valor = strtol(buffer, &fin, 10);
        if (*fin == '\0') {
            return (int)valor;
        }
        printf("[Error] Entrada no valida. Ingrese un numero entero.\n");
    }
}

int confirmar_accion(const char *mensaje) {
    char resp[10];
    leer_cadena(mensaje, resp, sizeof(resp));
    return (resp[0] == 's' || resp[0] == 'S');
}

int main(void) {
    GestorTareas gestor;
    int opcion;

    if (!inicializar_gestor(&gestor, CAPACIDAD_INICIAL)) {
        printf("[Error Fatal] No se pudo asignar memoria inicial.\n");
        return 1;
    }

    do {
        printf("\n====================================================================\n");
        printf("              SISTEMA DE GESTION DE TAREAS (DESAFIO 03)             \n");
        printf("====================================================================\n");
        mostrar_resumen(&gestor);
        printf("--------------------------------------------------------------------\n");
        printf("  1. Agregar nueva tarea\n");
        printf("  2. Actualizar tarea existente\n");
        printf("  3. Eliminar tarea\n");
        printf("  4. Mostrar listado de tareas (Tabla)\n");
        printf("  5. Ordenar por vencimiento (Burbuja - Urgencia)\n");
        printf("  6. Ordenar alfabeticamente (Burbuja - Nombre)\n");
        printf("  7. Buscar tarea -> Busqueda Secuencial O(n)\n");
        printf("  8. Buscar tarea -> Busqueda Binaria O(log n)\n");
        printf("  9. Cargar tareas de prueba (Demo rapida)\n");
        printf("  0. Salir\n");
        printf("--------------------------------------------------------------------\n");

        opcion = leer_entero("Seleccione una opcion (0-9): ");

        switch (opcion) {
            case 1: {
                char nombre[MAX_NOMBRE];
                int dias, res;

                leer_cadena("Ingrese el nombre de la tarea: ", nombre, sizeof(nombre));
                dias = leer_entero("Ingrese los dias para el vencimiento: ");

                res = agregar_tarea(&gestor, nombre, dias);
                if (res == 0) printf("[OK] Tarea agregada correctamente.\n");
                else if (res == -1) printf("[Error] Memoria insuficiente para agregar mas tareas.\n");
                else if (res == -2) printf("[Error] El nombre no puede estar vacio.\n");
                else if (res == -3) printf("[Error] Ya existe una tarea con ese nombre.\n");
                else if (res == -4) printf("[Error] Los dias deben ser mayores a 0.\n");
                break;
            }
            case 2: {
                char nombre_actual[MAX_NOMBRE], nuevo_nombre[MAX_NOMBRE];
                char dias_str[20], nuevo_estado[MAX_ESTADO];
                int nuevos_dias = -1, res;

                if (gestor.cantidad == 0) {
                    printf("[Aviso] No hay tareas para actualizar.\n");
                    break;
                }

                leer_cadena("Nombre actual de la tarea: ", nombre_actual, sizeof(nombre_actual));
                printf("Presione ENTER sin escribir nada para mantener el valor actual:\n");
                leer_cadena("Nuevo nombre: ", nuevo_nombre, sizeof(nuevo_nombre));
                leer_cadena("Nuevos dias para vencimiento: ", dias_str, sizeof(dias_str));
                leer_cadena("Nuevo estado (Pendiente / En Progreso / Completada): ", nuevo_estado, sizeof(nuevo_estado));

                if (dias_str[0] != '\0') {
                    char *fin;
                    nuevos_dias = (int)strtol(dias_str, &fin, 10);
                    if (*fin != '\0') {
                        printf("[Error] Los dias deben ser un numero entero.\n");
                        break;
                    }
                }

                res = actualizar_tarea(&gestor, nombre_actual, nuevo_nombre, nuevos_dias, nuevo_estado);
                if (res == 0) printf("[OK] Tarea actualizada correctamente.\n");
                else if (res == -1) printf("[Error] No se encontro la tarea '%s'.\n", nombre_actual);
                else if (res == -2) printf("[Error] El nuevo nombre es invalido o duplicado.\n");
                else if (res == -3) printf("[Error] Los dias deben ser mayores a 0.\n");
                break;
            }
            case 3: {
                char nombre_eliminar[MAX_NOMBRE];
                int res;

                if (gestor.cantidad == 0) {
                    printf("[Aviso] No hay tareas para eliminar.\n");
                    break;
                }

                leer_cadena("Ingrese el nombre de la tarea a eliminar: ", nombre_eliminar, sizeof(nombre_eliminar));
                if (!confirmar_accion("Esta seguro que desea eliminarla? (S/N): ")) {
                    printf("[Cancelado] La tarea no fue eliminada.\n");
                    break;
                }

                res = eliminar_tarea(&gestor, nombre_eliminar);
                if (res == 0) printf("[OK] Tarea eliminada y memoria compactada.\n");
                else printf("[Error] No se encontro la tarea '%s'.\n", nombre_eliminar);
                break;
            }
            case 4:
                mostrar_tareas(&gestor);
                break;

            case 5: {
                int cmp = 0, swp = 0;
                if (gestor.cantidad == 0) {
                    printf("[Aviso] No hay tareas para ordenar.\n");
                } else {
                    ordenar_burbuja_vencimiento(&gestor, &cmp, &swp);
                    printf("[OK] Ordenado por vencimiento (Burbuja) -> Comparaciones: %d | Intercambios: %d\n", cmp, swp);
                    mostrar_tareas(&gestor);
                }
                break;
            }
            case 6: {
                int cmp = 0, swp = 0;
                if (gestor.cantidad == 0) {
                    printf("[Aviso] No hay tareas para ordenar.\n");
                } else {
                    ordenar_burbuja_nombre(&gestor, &cmp, &swp);
                    printf("[OK] Ordenado alfabeticamente (Burbuja) -> Comparaciones: %d | Intercambios: %d\n", cmp, swp);
                    mostrar_tareas(&gestor);
                }
                break;
            }
            case 7: {
                char nombre_buscado[MAX_NOMBRE];
                int idx, cmp = 0;

                if (gestor.cantidad == 0) {
                    printf("[Aviso] No hay tareas registradas.\n");
                    break;
                }

                leer_cadena("Nombre a buscar (Busqueda Secuencial): ", nombre_buscado, sizeof(nombre_buscado));
                idx = busqueda_secuencial(&gestor, nombre_buscado, &cmp);
                if (idx != -1) {
                    Tarea *encontrada = gestor.datos + idx;
                    printf("[Encontrada en fila %d | Comparaciones: %d] %s -> Vence en %d dia(s) (%s)\n",
                           idx + 1, cmp, encontrada->nombre, encontrada->dias_vencimiento, encontrada->estado);
                } else {
                    printf("[No encontrada | Comparaciones realizadas: %d]\n", cmp);
                }
                break;
            }
            case 8: {
                char nombre_buscado[MAX_NOMBRE];
                int idx, cmp = 0;

                if (gestor.cantidad == 0) {
                    printf("[Aviso] No hay tareas registradas.\n");
                    break;
                }

                leer_cadena("Nombre a buscar (Busqueda Binaria): ", nombre_buscado, sizeof(nombre_buscado));
                idx = busqueda_binaria(&gestor, nombre_buscado, &cmp);
                if (idx != -1) {
                    Tarea *encontrada = gestor.datos + idx;
                    printf("[Encontrada en fila %d | Comparaciones: %d] %s -> Vence en %d dia(s) (%s)\n",
                           idx + 1, cmp, encontrada->nombre, encontrada->dias_vencimiento, encontrada->estado);
                } else {
                    printf("[No encontrada | Comparaciones realizadas: %d]\n", cmp);
                }
                break;
            }
            case 9:
                cargar_datos_prueba(&gestor);
                mostrar_tareas(&gestor);
                break;

            case 0:
                printf("Liberando memoria y saliendo del sistema...\n");
                break;

            default:
                printf("[Error] Opcion invalida. Elija un numero entre 0 y 9.\n");
                break;
        }

    } while (opcion != 0);

    liberar_gestor(&gestor);
    return 0;
}
