#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* ============================================================================
 * CONSTANTES Y ESTRUCTURAS DE DATOS
 * ============================================================================ */
#define MAX_TAREAS 100
#define MAX_NOMBRE 100
#define MAX_ESTADO 30

typedef struct {
    char nombre[MAX_NOMBRE];
    int dias_vencimiento;
    char estado[MAX_ESTADO];
} Tarea;

/* ============================================================================
 * PROTOTIPOS DE FUNCIONES (MODULARIZACI�N)
 * ============================================================================ */
/* M�dulo de Validaciones */
int comparar_cadenas_sin_mayus(const char *s1, const char *s2);
int validar_nombre_no_vacio(const char *nombre);
int validar_nombre_unico(const char *nombre, const Tarea lista[], int cantidad);
int validar_dias_vencimiento(int dias);

/* M�dulo de Gesti�n de Tareas */
int agregar_tarea(Tarea lista[], int *cantidad, const char *nombre, int dias_vencimiento);
int actualizar_tarea(Tarea lista[], int cantidad, const char *nombre_actual,
                     const char *nuevo_nombre, int nuevos_dias, const char *nuevo_estado);
int mostrar_tareas(const Tarea lista[], int cantidad);

/* M�dulo de Interfaz de Consola */
void leer_cadena(const char *mensaje, char *buffer, int tamano);
int leer_entero(const char *mensaje);

/* ============================================================================
 * IMPLEMENTACI�N: M�DULO DE VALIDACIONES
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

int validar_nombre_no_vacio(const char *nombre) {
    int i;
    if (nombre == NULL) return 0;
    for (i = 0; nombre[i] != '\0'; i++) {
        if (!isspace((unsigned char)nombre[i])) {
            return 1;
        }
    }
    return 0;
}

int validar_nombre_unico(const char *nombre, const Tarea lista[], int cantidad) {
    int i;
    for (i = 0; i < cantidad; i++) {
        if (comparar_cadenas_sin_mayus(lista[i].nombre, nombre)) {
            return 0;
        }
    }
    return 1;
}

int validar_dias_vencimiento(int dias) {
    return (dias > 0) ? 1 : 0;
}

/* ============================================================================
 * IMPLEMENTACI�N: M�DULO DE GESTI�N DE TAREAS
 * ============================================================================ */
int agregar_tarea(Tarea lista[], int *cantidad, const char *nombre, int dias_vencimiento) {
    if (*cantidad >= MAX_TAREAS) {
        return -1; /* Lista llena */
    }
    if (!validar_nombre_no_vacio(nombre)) {
        return -2; /* Nombre vac�o */
    }
    if (!validar_nombre_unico(nombre, lista, *cantidad)) {
        return -3; /* Nombre duplicado */
    }
    if (!validar_dias_vencimiento(dias_vencimiento)) {
        return -4; /* D�as inv�lidos */
    }

    strncpy(lista[*cantidad].nombre, nombre, MAX_NOMBRE - 1);
    lista[*cantidad].nombre[MAX_NOMBRE - 1] = '\0';

    lista[*cantidad].dias_vencimiento = dias_vencimiento;

    strncpy(lista[*cantidad].estado, "Pendiente", MAX_ESTADO - 1);
    lista[*cantidad].estado[MAX_ESTADO - 1] = '\0';

    (*cantidad)++;
    return 0;
}

int actualizar_tarea(Tarea lista[], int cantidad, const char *nombre_actual,
                     const char *nuevo_nombre, int nuevos_dias, const char *nuevo_estado) {
    int i;
    int indice = -1;

    for (i = 0; i < cantidad; i++) {
        if (comparar_cadenas_sin_mayus(lista[i].nombre, nombre_actual)) {
            indice = i;
            break;
        }
    }

    if (indice == -1) {
        return -1; /* Tarea no encontrada */
    }

    if (nuevo_nombre != NULL && nuevo_nombre[0] != '\0') {
        if (!validar_nombre_no_vacio(nuevo_nombre)) {
            return -2;
        }
        if (!comparar_cadenas_sin_mayus(lista[indice].nombre, nuevo_nombre)) {
            if (!validar_nombre_unico(nuevo_nombre, lista, cantidad)) {
                return -2;
            }
        }
    }

    if (nuevos_dias != -1) {
        if (!validar_dias_vencimiento(nuevos_dias)) {
            return -3;
        }
    }

    if (nuevo_nombre != NULL && nuevo_nombre[0] != '\0') {
        strncpy(lista[indice].nombre, nuevo_nombre, MAX_NOMBRE - 1);
        lista[indice].nombre[MAX_NOMBRE - 1] = '\0';
    }
    if (nuevos_dias != -1) {
        lista[indice].dias_vencimiento = nuevos_dias;
    }
    if (nuevo_estado != NULL && validar_nombre_no_vacio(nuevo_estado)) {
        strncpy(lista[indice].estado, nuevo_estado, MAX_ESTADO - 1);
        lista[indice].estado[MAX_ESTADO - 1] = '\0';
    }

    return 0;
}

int mostrar_tareas(const Tarea lista[], int cantidad) {
    int i;
    if (cantidad == 0) {
        printf("\nNo hay tareas registradas en el sistema.\n");
        return 0;
    }

    printf("\n--- LISTADO DE TAREAS ---\n");
    for (i = 0; i < cantidad; i++) {
        printf("%d. %s | Vence en: %d dia(s) | Estado: %s\n",
               i + 1,
               lista[i].nombre,
               lista[i].dias_vencimiento,
               lista[i].estado);
    }
    printf("-------------------------\n");
    return cantidad;
}

/* ============================================================================
 * IMPLEMENTACI�N: INTERFAZ DE CONSOLA Y PROGRAMA PRINCIPAL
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
            printf("Error: Debe ingresar un numero entero.\n");
            continue;
        }
        valor = strtol(buffer, &fin, 10);
        if (*fin == '\0') {
            return (int)valor;
        }
        printf("Error: Entrada no valida. Ingrese un numero entero.\n");
    }
}

int main(void) {
    Tarea lista_tareas[MAX_TAREAS];
    int cantidad_tareas = 0;
    int opcion;

    do {
        printf("\n=== SISTEMA DE GESTION DE TAREAS ===\n");
        printf("1. Agregar tarea\n");
        printf("2. Actualizar tarea\n");
        printf("3. Mostrar tareas\n");
        printf("4. Salir\n");

        opcion = leer_entero("Seleccione una opcion (1-4): ");

        if (opcion == 1) {
            char nombre[MAX_NOMBRE];
            int dias, res;

            leer_cadena("Ingrese el nombre de la tarea: ", nombre, sizeof(nombre));
            dias = leer_entero("Ingrese los dias para el vencimiento: ");

            res = agregar_tarea(lista_tareas, &cantidad_tareas, nombre, dias);
            if (res == 0) {
                printf("Exito: Tarea agregada correctamente.\n");
            } else if (res == -1) {
                printf("Error: Se alcanzo el limite maximo de tareas.\n");
            } else if (res == -2) {
                printf("Error: El nombre de la tarea no puede estar vacio.\n");
            } else if (res == -3) {
                printf("Error: Ya existe una tarea con ese nombre.\n");
            } else if (res == -4) {
                printf("Error: Los dias para el vencimiento deben ser mayores a 0.\n");
            }

        } else if (opcion == 2) {
            char nombre_actual[MAX_NOMBRE];
            char nuevo_nombre[MAX_NOMBRE];
            char dias_str[20];
            char nuevo_estado[MAX_ESTADO];
            int nuevos_dias = -1;
            int res;

            if (cantidad_tareas == 0) {
                printf("Aviso: No hay tareas para actualizar.\n");
                continue;
            }

            leer_cadena("Ingrese el nombre actual de la tarea: ", nombre_actual, sizeof(nombre_actual));
            printf("Presione ENTER sin escribir nada para mantener el valor actual:\n");
            leer_cadena("Nuevo nombre: ", nuevo_nombre, sizeof(nuevo_nombre));
            leer_cadena("Nuevos dias para vencimiento: ", dias_str, sizeof(dias_str));
            leer_cadena("Nuevo estado (ej. Completada): ", nuevo_estado, sizeof(nuevo_estado));

            if (dias_str[0] != '\0') {
                char *fin;
                nuevos_dias = (int)strtol(dias_str, &fin, 10);
                if (*fin != '\0') {
                    printf("Error: Los dias deben ser un numero entero. Operacion cancelada.\n");
                    continue;
                }
            }

            res = actualizar_tarea(lista_tareas, cantidad_tareas, nombre_actual,
                                   nuevo_nombre, nuevos_dias, nuevo_estado);
            if (res == 0) {
                printf("Exito: Tarea actualizada correctamente.\n");
            } else if (res == -1) {
                printf("Error: No se encontro una tarea con ese nombre.\n");
            } else if (res == -2) {
                printf("Error: El nuevo nombre es invalido o ya existe.\n");
            } else if (res == -3) {
                printf("Error: Los dias de vencimiento deben ser mayores a 0.\n");
            }

        } else if (opcion == 3) {
            mostrar_tareas(lista_tareas, cantidad_tareas);

        } else if (opcion == 4) {
            printf("Saliendo del sistema...\n");

        } else {
            printf("Error: Opcion invalida. Elija entre 1 y 4.\n");
        }

    } while (opcion != 4);

    return 0;
}

