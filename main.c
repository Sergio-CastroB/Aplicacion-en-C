#include <stdio.h>

/* CONSTANTES */
#define NUM_PRODUCTOS    6
#define MAX_CARRITO     20
#define TARIFA_DOMICILIO 5000.0

/* ESTRUCTURAS */
typedef struct {
    int    id;
    char   nombre[40];
    double precio;
    int    stock;
} Producto;

typedef struct {
    Producto producto;
    int      cantidad;
} ItemCarrito;

/* CATALOGO */
Producto catalogo[NUM_PRODUCTOS] = {
    {1, "Hamburguesa Clasica",     12000.0, 20},
    {2, "Hamburguesa BBQ Doble",   18500.0, 20},
    {3, "Perro Caliente Sencillo",  8500.0, 20},
    {4, "Papa Francesa Grande",     7000.0, 20},
    {5, "Alitas (6 unidades)",     15000.0, 20},
    {6, "Gaseosa 400ml",            4000.0, 20}
};

/* CARRITO */
ItemCarrito carrito[MAX_CARRITO];
int totalItems = 0;

/* Descarta lo que quede en el buffer (letras, Enter)
   para que el siguiente scanf no lea basura */
void limpiarBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/* Intenta leer un entero y limpia el buffer.
   Retorna 1 si tuvo exito, 0 si el usuario escribio letras */
int leerEntero(int *valor) {
    int resultado = scanf("%d", valor);
    limpiarBuffer();
    return resultado == 1;
}

void separador() {
    printf("--------------------------------------------\n");
}

/* Busca un producto por id, retorna su indice o -1 si no existe */
int buscarProducto(int id) {
    for (int i = 0; i < NUM_PRODUCTOS; i++) {
        if (catalogo[i].id == id) return i;
    }
    return -1;
}

/* OPCION 1: Ver catalogo */
void verCatalogo() {
    separador();
    printf("          MENU BURGERRUN\n");
    separador();
    printf("%-4s %-26s %-18s %s\n", "ID", "Producto", "Precio (IVA inc.)", "Stock");
    separador();
    for (int i = 0; i < NUM_PRODUCTOS; i++) {
        printf("%-4d %-26s $%8.0f         %d\n",
               catalogo[i].id,
               catalogo[i].nombre,
               catalogo[i].precio,
               catalogo[i].stock);
    }
    separador();
    printf("* Precios en pesos colombianos con IVA incluido\n\n");
}

/* OPCION 2: Agregar producto al carrito */
void agregarAlCarrito() {
    int id, cantidad;

    verCatalogo();

    printf("Ingrese el ID del producto: ");
    if (!leerEntero(&id)) {
        printf("\n[!] Entrada invalida. Debes ingresar un numero.\n\n");
        return;
    }

    int indice = buscarProducto(id);
    if (indice == -1) {
        printf("\n[!] Producto no encontrado. Revisa el ID.\n\n");
        return;
    }

    /* if/else: verificar que haya stock disponible */
    if (catalogo[indice].stock == 0) {
        printf("\n[!] Lo sentimos, ese producto esta agotado.\n\n");
        return;
    }

    printf("Ingrese la cantidad (disponibles: %d): ", catalogo[indice].stock);
    if (!leerEntero(&cantidad)) {
        printf("\n[!] Entrada invalida. Debes ingresar un numero.\n\n");
        return;
    }

    if (cantidad <= 0) {
        printf("\n[!] La cantidad debe ser mayor a 0.\n\n");
        return;
    }

    /* if/else: no pedir mas de lo que hay en stock */
    if (cantidad > catalogo[indice].stock) {
        printf("\n[!] Solo hay %d unidades disponibles de ese producto.\n\n",
               catalogo[indice].stock);
        return;
    }

    /* Si el producto ya esta en el carrito, solo suma la cantidad */
    int yaEsta = 0;
    for (int i = 0; i < totalItems; i++) {
        if (carrito[i].producto.id == id) {
            /* Verificar que la suma tampoco supere el stock */
            if (carrito[i].cantidad + cantidad > catalogo[indice].stock) {
                printf("\n[!] No puedes agregar mas. Stock disponible: %d, ya tienes %d en el carrito.\n\n",
                       catalogo[indice].stock, carrito[i].cantidad);
                return;
            }
            carrito[i].cantidad += cantidad;
            yaEsta = 1;
            break;
        }
    }

    if (!yaEsta) {
        if (totalItems >= MAX_CARRITO) {
            printf("\n[!] El carrito esta lleno.\n\n");
            return;
        }
        carrito[totalItems].producto = catalogo[indice];
        carrito[totalItems].cantidad = cantidad;
        totalItems++;
    }

    printf("\n[OK] %d x %s agregado(s) al carrito.\n\n",
           cantidad, catalogo[indice].nombre);
}

/* OPCION 3: Ver carrito y total */
void verCarrito() {
    separador();
    printf("            TU CARRITO\n");
    separador();

    if (totalItems == 0) {
        printf("  El carrito esta vacio.\n\n");
        return;
    }

    printf("%-4s %-24s %8s %10s\n", "Cant", "Producto", "Precio", "Subtotal");
    separador();

    double subtotal = 0.0;
    for (int i = 0; i < totalItems; i++) {
        double linea = carrito[i].producto.precio * carrito[i].cantidad;
        subtotal += linea;
        printf("%-4d %-24s %8.0f %10.0f\n",
               carrito[i].cantidad,
               carrito[i].producto.nombre,
               carrito[i].producto.precio,
               linea);
    }

    separador();
    printf("%-30s %10.0f\n", "Subtotal productos:", subtotal);
    printf("%-30s %10.0f\n", "Tarifa de domicilio:", TARIFA_DOMICILIO);
    separador();
    printf("%-30s %10.0f\n", "TOTAL A PAGAR:", subtotal + TARIFA_DOMICILIO);
    separador();
    printf("* Precios en COP. IVA ya incluido en cada producto.\n\n");
}

/* OPCION 4: Confirmar pedido */
void confirmarPedido() {
    if (totalItems == 0) {
        printf("\n[!] No puedes confirmar un pedido sin productos.\n\n");
        return;
    }

    verCarrito();

    char respuesta;

    /* do...while: repite hasta recibir 's' o 'n' */
    do {
        printf("Confirmar pedido? (s/n): ");
        scanf(" %c", &respuesta);
        limpiarBuffer();
        if (respuesta != 's' && respuesta != 'n') {
            printf("[!] Ingresa 's' para confirmar o 'n' para cancelar.\n");
        }
    } while (respuesta != 's' && respuesta != 'n');

    switch (respuesta) {
        case 's':
            /* Descontar del stock los productos pedidos */
            for (int i = 0; i < totalItems; i++) {
                int indice = buscarProducto(carrito[i].producto.id);
                if (indice != -1) {
                    catalogo[indice].stock -= carrito[i].cantidad;
                }
            }
            separador();
            printf("  PEDIDO CONFIRMADO!\n");
            printf("  Tu orden esta en camino. Tiempo estimado: 30 min\n");
            separador();
            totalItems = 0;
            printf("\n");
            break;
        case 'n':
            printf("\n[*] Pedido cancelado. Tu carrito sigue guardado.\n\n");
            break;
    }
}

/* PROGRAMA PRINCIPAL */
int main() {
    int opcion;

    printf("\n");
    separador();
    printf("    Bienvenido a BURGERRUN\n");
    printf("    Domicilios de comida rapida\n");
    separador();
    printf("\n");

    /* while: repite el menu hasta que el usuario elija Salir */
    while (1) {
        printf("MENU PRINCIPAL\n");
        separador();
        printf("  1. Ver menu de productos\n");
        printf("  2. Agregar producto al carrito\n");
        printf("  3. Ver carrito y total\n");
        printf("  4. Confirmar pedido\n");
        printf("  5. Salir\n");
        separador();
        printf("Elige una opcion: ");

        if (!leerEntero(&opcion)) {
            printf("\n[!] Opcion invalida. Ingresa un numero entre 1 y 5.\n\n");
            continue;
        }

        printf("\n");

        /* switch: enruta cada opcion del menu */
        switch (opcion) {
            case 1: verCatalogo();      break;
            case 2: agregarAlCarrito(); break;
            case 3: verCarrito();       break;
            case 4: confirmarPedido();  break;
            case 5:
                printf("Gracias por usar BurgerRun. Hasta pronto!\n\n");
                return 0;
            default:
                printf("[!] Opcion invalida. Elige un numero entre 1 y 5.\n\n");
                break;
        }
    }

    return 0;
}