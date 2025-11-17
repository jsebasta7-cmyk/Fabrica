#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PRODUCTOS 100
#define MAX_NOMBRE 50

void mostrarMenu();
void agregarProducto(char nombres[][MAX_NOMBRE], int cantidades[], float tiempo[], int recurso[], int *n);
int buscarIndicePorNombre(char nombres[][MAX_NOMBRE], int n, const char *nombre);
void mostrarProductos(char nombres[][MAX_NOMBRE], int cantidades[], float tiempo[], int recurso[], int n);
void editarProducto(char nombres[][MAX_NOMBRE], int cantidades[], float tiempo[], int recurso[], int n);
void eliminarProducto(char nombres[][MAX_NOMBRE], int cantidades[], float tiempo[], int recurso[], int *n);
void calcularTotales(char nombres[][MAX_NOMBRE], int cantidades[], float tiempo[], int recurso[], int n,
                     float tiempo_disponible, int recursos_disponibles);

int main() {
    char nombres[MAX_PRODUCTOS][MAX_NOMBRE];
    int cantidades[MAX_PRODUCTOS];
    float tiempo_por_unidad[MAX_PRODUCTOS];
    int recurso_por_unidad[MAX_PRODUCTOS];
    int n = 0;
    int opcion;

    for (int i = 0; i < MAX_PRODUCTOS; i++) {
        nombres[i][0] = '\0';
        cantidades[i] = 0;
        tiempo_por_unidad[i] = 0.0f;
        recurso_por_unidad[i] = 0;
    }

    do {
        mostrarMenu();
        printf("Elija una opcion: ");
        if (scanf("%d", &opcion) != 1) {
            while (getchar() != '\n'); 
            printf("Entrada invalida. Intente de nuevo.\n");
            continue;
        }
        while (getchar() != '\n'); 

        switch (opcion) {
            case 1:
                agregarProducto(nombres, cantidades, tiempo_por_unidad, recurso_por_unidad, &n);
                break;
            case 2:
                editarProducto(nombres, cantidades, tiempo_por_unidad, recurso_por_unidad, n);
                break;
            case 3:
                eliminarProducto(nombres, cantidades, tiempo_por_unidad, recurso_por_unidad, &n);
                break;
            case 4:
                mostrarProductos(nombres, cantidades, tiempo_por_unidad, recurso_por_unidad, n);
                break;
            case 5: {
                float tiempo_disp;
                int recursos_disp;
                printf("Ingrese tiempo disponible total (horas): ");
                if (scanf("%f", &tiempo_disp) != 1) { while (getchar() != '\n'); printf("Entrada inválida.\n"); break; }
                printf("Ingrese recursos disponibles (unidades): ");
                if (scanf("%d", &recursos_disp) != 1) { while (getchar() != '\n'); printf("Entrada inválida.\n"); break; }
                calcularTotales(nombres, cantidades, tiempo_por_unidad, recurso_por_unidad, n, tiempo_disp, recursos_disp);
                while (getchar() != '\n');
                break;
            }
            case 6:
                printf("Saliendo...\n");
                break;
            default:
                printf("Opción no valida. Intente de nuevo.\n");
        }
    } while (opcion != 6);

    return 0;
}



void mostrarMenu() {
    printf("\n===== MENU: Sistema de Produccion =====\n");
    printf("1) Agregar producto\n");
    printf("2) Editar producto\n");
    printf("3) Eliminar producto\n");
    printf("4) Mostrar productos\n");
    printf("5) Calcular totales y verificar disponibilidad\n");
    printf("6) Salir\n");
    printf("=======================================\n");
}

void agregarProducto(char nombres[][MAX_NOMBRE], int cantidades[], float tiempo[], int recurso[], int *n) {
    if (*n >= MAX_PRODUCTOS) {
        printf("Capacidad máxima alcanzada (%d productos).\n", MAX_PRODUCTOS);
        return;
    }
    char nombre[MAX_NOMBRE];
    int cantidad;
    float t;
    int r;

    printf("Ingrese nombre del producto: ");
    fgets(nombre, MAX_NOMBRE, stdin);
    nombre[strcspn(nombre, "\n")] = '\0'; 

    if (strlen(nombre) == 0) {
        printf("Nombre no puede estar vacio.\n");
        return;
    }

    printf("Ingrese cantidad demandada (entero): ");
    if (scanf("%d", &cantidad) != 1) { while (getchar() != '\n'); printf("Entrada inválida.\n"); return; }
    printf("Ingrese tiempo de fabricacion por unidad (horas, ej: 0.5): ");
    if (scanf("%f", &t) != 1) { while (getchar() != '\n'); printf("Entrada inválida.\n"); return; }
    printf("Ingrese recursos por unidad (entero): ");
    if (scanf("%d", &r) != 1) { while (getchar() != '\n'); printf("Entrada inválida.\n"); return; }
    while (getchar() != '\n');

    
    int idx = buscarIndicePorNombre(nombres, *n, nombre);
    if (idx != -1) {
        printf("Producto ya existe en la lista. Si desea, use EDITAR para modificarlo.\n");
        return;
    }

    strncpy(nombres[*n], nombre, MAX_NOMBRE-1);
    nombres[*n][MAX_NOMBRE-1] = '\0';
    cantidades[*n] = cantidad;
    tiempo[*n] = t;
    recurso[*n] = r;
    (*n)++;
    printf("Producto agregado correctamente.\n");
}

int buscarIndicePorNombre(char nombres[][MAX_NOMBRE], int n, const char *nombre) {
    for (int i = 0; i < n; i++) {
        if (strcmp(nombres[i], nombre) == 0) {
            return i;
        }
    }
    return -1;
}

void mostrarProductos(char nombres[][MAX_NOMBRE], int cantidades[], float tiempo[], int recurso[], int n) {
    if (n == 0) {
        printf("No hay productos registrados.\n");
        return;
    }
    printf("\nLista de productos (%d):\n", n);
    printf("%-3s %-20s %-10s %-12s %-10s\n", "ID", "Nombre", "Cantidad", "Tiempo/unid(h)", "Recursos/unid");
    for (int i = 0; i < n; i++) {
        printf("%-3d %-20s %-10d %-12.3f %-10d\n", i+1, nombres[i], cantidades[i], tiempo[i], recurso[i]);
    }
}

void editarProducto(char nombres[][MAX_NOMBRE], int cantidades[], float tiempo[], int recurso[], int n) {
    if (n == 0) { printf("No hay productos para editar.\n"); return; }
    char nombre[MAX_NOMBRE];
    printf("Ingrese nombre del producto a editar: ");
    fgets(nombre, MAX_NOMBRE, stdin);
    nombre[strcspn(nombre, "\n")] = '\0';
    int idx = buscarIndicePorNombre(nombres, n, nombre);
    if (idx == -1) {
        printf("Producto no encontrado.\n");
        return;
    }
    printf("Editando producto '%s' (ID %d)\n", nombres[idx], idx+1);
    printf("Nuevo nombre (enter para mantener '%s'): ", nombres[idx]);
    char nuevoNombre[MAX_NOMBRE];
    fgets(nuevoNombre, MAX_NOMBRE, stdin);
    nuevoNombre[strcspn(nuevoNombre, "\n")] = '\0';
    if (strlen(nuevoNombre) > 0) {
        strncpy(nombres[idx], nuevoNombre, MAX_NOMBRE-1);
        nombres[idx][MAX_NOMBRE-1] = '\0';
    }

    printf("Nueva cantidad (actual %d, -1 para mantener): ", cantidades[idx]);
    int cant;
    if (scanf("%d", &cant) == 1) {
        if (cant >= 0) cantidades[idx] = cant;
    } else { while (getchar() != '\n'); printf("No se cambio la cantidad.\n"); }
    printf("Nuevo tiempo/unid (actual %.3f, -1 para mantener): ", tiempo[idx]);
    float t;
    if (scanf("%f", &t) == 1) {
        if (t >= 0.0f) tiempo[idx] = t;
    } else { while (getchar() != '\n'); printf("No se cambio el tiempo.\n"); }
    printf("Nuevos recursos/unid (actual %d, -1 para mantener): ", recurso[idx]);
    int r;
    if (scanf("%d", &r) == 1) {
        if (r >= 0) recurso[idx] = r;
    } else { while (getchar() != '\n'); printf("No se cambio el recurso por unidad.\n"); }
    while (getchar() != '\n');
    printf("Producto actualizado.\n");
}

void eliminarProducto(char nombres[][MAX_NOMBRE], int cantidades[], float tiempo[], int recurso[], int *n) {
    if (*n == 0) { printf("No hay productos para eliminar.\n"); return; }
    char nombre[MAX_NOMBRE];
    printf("Ingrese nombre del producto a eliminar: ");
    fgets(nombre, MAX_NOMBRE, stdin);
    nombre[strcspn(nombre, "\n")] = '\0';
    int idx = buscarIndicePorNombre(nombres, *n, nombre);
    if (idx == -1) {
        printf("Producto no encontrado.\n");
        return;
    }
    for (int i = idx; i < (*n) - 1; i++) {
        strncpy(nombres[i], nombres[i+1], MAX_NOMBRE);
        cantidades[i] = cantidades[i+1];
        tiempo[i] = tiempo[i+1];
        recurso[i] = recurso[i+1];
    }
    nombres[*n - 1][0] = '\0';
    cantidades[*n - 1] = 0;
    tiempo[*n - 1] = 0.0f;
    recurso[*n - 1] = 0;
    (*n)--;
    printf("Producto eliminado y lista compactada.\n");
}

void calcularTotales(char nombres[][MAX_NOMBRE], int cantidades[], float tiempo[], int recurso[], int n,
                     float tiempo_disponible, int recursos_disponibles) {
    float tiempo_total = 0.0f;
    long recursos_totales = 0;
    for (int i = 0; i < n; i++) {
        tiempo_total += cantidades[i] * tiempo[i];
        recursos_totales += (long)cantidades[i] * recurso[i];
    }
    printf("\n--- Resultados ---\n");
    printf("Tiempo total requerido: %.3f horas\n", tiempo_total);
    printf("Recursos totales requeridos: %ld unidades\n", recursos_totales);
    printf("Tiempo disponible: %.3f horas\n", tiempo_disponible);
    printf("Recursos disponibles: %d unidades\n", recursos_disponibles);

    if (tiempo_total <= tiempo_disponible && recursos_totales <= recursos_disponibles) {
        printf("Estado: La fabrica PUEDE cumplir la demanda con los recursos y tiempo disponibles.\n");
    } else {
        printf("Estado: La fabrica NO PUEDE cumplir la demanda.\n");
        if (tiempo_total > tiempo_disponible)
            printf("  - Falta tiempo: requiere %.3f horas adicionales.\n", tiempo_total - tiempo_disponible);
        if (recursos_totales > recursos_disponibles)
            printf("  - Faltan recursos: requiere %ld unidades adicionales.\n", recursos_totales - (long)recursos_disponibles);
    }
    printf("-------------------\n");
}
