#include <stdio.h>
#include <string.h>

#define MAX_LIBROS 10

// Estructura para los libros
struct Libro {
    int id;
    char titulo[100];
    char autor[50];
    int anio;
    char estado[20];
};

struct Libro biblioteca[MAX_LIBROS];
int totalLibros = 0;

// Prototipos de funciones
void registrarLibro();
void mostrarLibros();
void buscarLibro();
void actualizarEstado();
void eliminarLibro();

int main() {
    int opcion;

    printf("  SISTEMA DE BIBLIOTECA\n");

    do {
        printf("\n--- MENU ---\n");
        printf("1. Registrar libro\n");
        printf("2. Mostrar libros\n");
        printf("3. Buscar libro\n");
        printf("4. Actualizar estado\n");
        printf("5. Eliminar libro\n");
        printf("6. Salir\n");
        printf("Opcion: ");
        scanf("%d", &opcion);

        switch(opcion) {
            case 1:
                registrarLibro();
                break;
            case 2:
                mostrarLibros();
                break;
            case 3:
                buscarLibro();
                break;
            case 4:
                actualizarEstado();
                break;
            case 5:
                eliminarLibro();
                break;
            case 6:
                printf("\nGracias por usar el sistema!\n");
                break;
            default:
                printf("\nOpcion no valida.\n");
        }

    } while(opcion != 6);

    return 0;
}

void registrarLibro() {
    if(totalLibros >= MAX_LIBROS) {
        printf("\nNo se pueden agregar mas libros. Limite alcanzado.\n");
        return;
    }

    struct Libro nuevo;
    int idRepetido;

    printf("\n--- REGISTRAR LIBRO ---\n");

    // Validar ID unico
    do {
        idRepetido = 0;
        printf("ID: ");
        scanf("%d", &nuevo.id);

        for(int i = 0; i < totalLibros; i++) {
            if(biblioteca[i].id == nuevo.id) {
                idRepetido = 1;
                printf("Error: el ID ya existe. Ingrese otro.\n");
                break;
            }
        }
    } while(idRepetido);

    getchar(); // limpiar buffer

    printf("Titulo: ");
    fgets(nuevo.titulo, 100, stdin);
    nuevo.titulo[strlen(nuevo.titulo) - 1] = '\0';

    printf("Autor: ");
    fgets(nuevo.autor, 50, stdin);
    nuevo.autor[strlen(nuevo.autor) - 1] = '\0';

    // Validar año positivo
    do {
        printf("Año: ");
        scanf("%d", &nuevo.anio);

        if(nuevo.anio <= 0) {
            printf("Error: el año debe ser un numero positivo.\n");
        }
    } while(nuevo.anio <= 0);

    strcpy(nuevo.estado, "Disponible");

    biblioteca[totalLibros] = nuevo;
    totalLibros++;

    printf("\nLibro registrado correctamente!\n");
}

void mostrarLibros() {
    if(totalLibros == 0) {
        printf("\nNo hay libros registrados.\n");
        return;
    }

    printf("\n--- LISTA DE LIBROS ---\n");
    printf("%-5s %-30s %-20s %-10s %-12s\n", "ID", "TITULO", "AUTOR", "AÑO", "ESTADO");
    printf("-------------------------------------------------------------------------------\n");

    for(int i = 0; i < totalLibros; i++) {
        printf("%-5d %-30s %-20s %-10d %-12s\n",
               biblioteca[i].id,
               biblioteca[i].titulo,
               biblioteca[i].autor,
               biblioteca[i].anio,
               biblioteca[i].estado);
    }
}

void buscarLibro() {
    if(totalLibros == 0) {
        printf("\nNo hay libros registrados.\n");
        return;
    }

    int opcion;
    printf("\n--- BUSCAR LIBRO ---\n");
    printf("1. Buscar por ID\n");
    printf("2. Buscar por titulo\n");
    printf("Opcion: ");
    scanf("%d", &opcion);

    if(opcion == 1) {
        int idBuscar;
        printf("Ingrese ID: ");
        scanf("%d", &idBuscar);

        for(int i = 0; i < totalLibros; i++) {
            if(biblioteca[i].id == idBuscar) {
                printf("\n--- LIBRO ENCONTRADO ---\n");
                printf("ID: %d\n", biblioteca[i].id);
                printf("Titulo: %s\n", biblioteca[i].titulo);
                printf("Autor: %s\n", biblioteca[i].autor);
                printf("Año: %d\n", biblioteca[i].anio);
                printf("Estado: %s\n", biblioteca[i].estado);
                return;
            }
        }
        printf("\nLibro no encontrado.\n");

    } else if(opcion == 2) {
        char tituloBuscar[100];
        getchar();
        printf("Ingrese titulo: ");
        fgets(tituloBuscar, 100, stdin);
        tituloBuscar[strlen(tituloBuscar) - 1] = '\0';

        for(int i = 0; i < totalLibros; i++) {
            if(strcmp(biblioteca[i].titulo, tituloBuscar) == 0) {
                printf("\n--- LIBRO ENCONTRADO ---\n");
                printf("ID: %d\n", biblioteca[i].id);
                printf("Titulo: %s\n", biblioteca[i].titulo);
                printf("Autor: %s\n", biblioteca[i].autor);
                printf("Año: %d\n", biblioteca[i].anio);
                printf("Estado: %s\n", biblioteca[i].estado);
                return;
            }
        }
        printf("\nLibro no encontrado.\n");
    } else {
        printf("\nOpcion no valida.\n");
    }
}

void actualizarEstado() {
    if(totalLibros == 0) {
        printf("\nNo hay libros registrados.\n");
        return;
    }

    int idActualizar;
    printf("\n--- ACTUALIZAR ESTADO ---\n");
    printf("Ingrese ID del libro: ");
    scanf("%d", &idActualizar);

    for(int i = 0; i < totalLibros; i++) {
        if(biblioteca[i].id == idActualizar) {
            printf("Libro: %s\n", biblioteca[i].titulo);
            printf("Estado actual: %s\n", biblioteca[i].estado);

            if(strcmp(biblioteca[i].estado, "Disponible") == 0) {
                strcpy(biblioteca[i].estado, "Prestado");
                printf("Nuevo estado: Prestado\n");
            } else {
                strcpy(biblioteca[i].estado, "Disponible");
                printf("Nuevo estado: Disponible\n");
            }
            return;
        }
    }

    printf("\nLibro no encontrado.\n");
}

void eliminarLibro() {
    if(totalLibros == 0) {
        printf("\nNo hay libros registrados.\n");
        return;
    }

    int idEliminar;
    printf("\n--- ELIMINAR LIBRO ---\n");
    printf("Ingrese ID del libro: ");
    scanf("%d", &idEliminar);

    for(int i = 0; i < totalLibros; i++) {
        if(biblioteca[i].id == idEliminar) {
            printf("Libro: %s\n", biblioteca[i].titulo);

            for(int j = i; j < totalLibros - 1; j++) {
                biblioteca[j] = biblioteca[j + 1];
            }

            totalLibros--;
            printf("Libro eliminado correctamente.\n");
            return;
        }
    }

    printf("\nLibro no encontrado.\n");
}