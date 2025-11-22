#include <stdio.h>
#include <string.h>

#define MAX_PROD 5
#define MAX_NAME 30

typedef struct {
    char nombre[MAX_NAME];
    int cantidad;
    float tiempoUnit;
    float recursoUnit;
    int activo;
} Producto;

void ingresarProductos(Producto *p, int n);
void listarProductos(Producto *p, int n);
int  buscarProducto(Producto *p, int n, char *nombre);
void editarProducto(Producto *p, int n);
void eliminarProducto(Producto *p, int n);
void calcularTotales(Producto *p, int n, float tiempoDisp, float recursoDisp);

int main() {

    Producto productos[MAX_PROD];
    float tiempoDisp, recursoDisp;
    int opcion;

    for(int i = 0; i < MAX_PROD; i++)
        productos[i].activo = 0;

    printf("Tiempo total disponible: ");
    scanf("%f", &tiempoDisp);

    printf("Recursos totales disponibles: ");
    scanf("%f", &recursoDisp);

    ingresarProductos(productos, MAX_PROD);

    do {
        printf("\n--- MENU ---\n");
        printf("1) Listar productos\n");
        printf("2) Editar producto\n");
        printf("3) Eliminar producto\n");
        printf("4) Calcular totales\n");
        printf("0) Salir\n");
        printf("Opcion: ");
        scanf("%d", &opcion);

        switch(opcion) {
            case 1:
                listarProductos(productos, MAX_PROD);
                break;
            case 2:
                editarProducto(productos, MAX_PROD);
                break;
            case 3:
                eliminarProducto(productos, MAX_PROD);
                break;
            case 4:
                calcularTotales(productos, MAX_PROD, tiempoDisp, recursoDisp);
                break;
            case 0:
                printf("Saliendo...\n");
                break;
            default:
                printf("Opcion invalida.\n");
        }

    } while(opcion != 0);

    return 0;
}


// ---------------------------------------------------------------------
// INGRESAR PRODUCTOS
// ---------------------------------------------------------------------
void ingresarProductos(Producto *p, int n) {

    for(int i = 0; i < n; i++) {
        printf("\nProducto %d\n", i + 1);

        printf("Nombre: ");
        scanf("%s", p[i].nombre);

        printf("Cantidad: ");
        scanf("%d", &p[i].cantidad);

        printf("Tiempo por unidad: ");
        scanf("%f", &p[i].tiempoUnit);

        printf("Recurso por unidad: ");
        scanf("%f", &p[i].recursoUnit);

        p[i].activo = 1;
    }
}


// ---------------------------------------------------------------------
// LISTAR PRODUCTOS
// ---------------------------------------------------------------------
void listarProductos(Producto *p, int n) {
    printf("\n--- LISTA DE PRODUCTOS ---\n");

    for(int i = 0; i < n; i++) {
        if(p[i].activo) {
            printf("%s | Cant: %d | t/u: %.2f | r/u: %.2f\n",
                   p[i].nombre, p[i].cantidad, p[i].tiempoUnit, p[i].recursoUnit);
        }
    }
}


// ---------------------------------------------------------------------
// BUSCAR PRODUCTO POR NOMBRE
// ---------------------------------------------------------------------
int buscarProducto(Producto *p, int n, char *nombre) {

    for(int i = 0; i < n; i++) {
        if(p[i].activo && strcmp(p[i].nombre, nombre) == 0)
            return i;
    }
    return -1;
}


// ---------------------------------------------------------------------
// EDITAR PRODUCTO
// ---------------------------------------------------------------------
void editarProducto(Producto *p, int n) {
    char nombreBuscado[MAX_NAME];

    printf("Ingrese el nombre del producto a editar: ");
    scanf("%s", nombreBuscado);

    int pos = buscarProducto(p, n, nombreBuscado);

    if(pos == -1) {
        printf("Producto no encontrado.\n");
        return;
    }

    printf("Nuevo nombre: ");
    scanf("%s", p[pos].nombre);

    printf("Nueva cantidad: ");
    scanf("%d", &p[pos].cantidad);

    printf("Nuevo tiempo/u: ");
    scanf("%f", &p[pos].tiempoUnit);

    printf("Nuevo recurso/u: ");
    scanf("%f", &p[pos].recursoUnit);

    printf("Producto actualizado.\n");
}


// ---------------------------------------------------------------------
// ELIMINAR PRODUCTO
// ---------------------------------------------------------------------
void eliminarProducto(Producto *p, int n) {
    char nombreBuscado[MAX_NAME];

    printf("Nombre del producto a eliminar: ");
    scanf("%s", nombreBuscado);

    int pos = buscarProducto(p, n, nombreBuscado);

    if(pos == -1) {
        printf("Producto no encontrado.\n");
        return;
    }

    p[pos].activo = 0;
    printf("Producto eliminado.\n");
}


// ---------------------------------------------------------------------
// CALCULAR TOTALES Y VALIDAR PRODUCCIÓN
// ---------------------------------------------------------------------
void calcularTotales(Producto *p, int n, float tiempoDisp, float recursoDisp) {

    float totalTiempo = 0, totalRecurso = 0;

    for(int i = 0; i < n; i++) {
        if(p[i].activo) {
            totalTiempo += p[i].cantidad * p[i].tiempoUnit;
            totalRecurso += p[i].cantidad * p[i].recursoUnit;
        }
    }

    printf("\nTiempo total requerido: %.2f\n", totalTiempo);
    printf("Recurso total requerido: %.2f\n", totalRecurso);

    if(totalTiempo <= tiempoDisp && totalRecurso <= recursoDisp)
        printf("La fabrica SI puede producir.\n");
    else
        printf("La fabrica NO puede producir.\n");
}
