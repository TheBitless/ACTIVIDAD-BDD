#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mysql.h>

#define HOST "10.101.0.12"
#define USER "user19"      // tu legajo
#define PASS "user19"
#define DB   "SEGUNDA_EVALUACION19"
#define PORT 3306

MYSQL *conn;

void conectar() {
    conn = mysql_init(NULL);
    if (conn == NULL) {
        fprintf(stderr, "mysql_init() falló\n");
        exit(EXIT_FAILURE);
    }
    if (mysql_real_connect(conn, HOST, USER, PASS, DB, PORT, NULL, 0) == NULL) {
        fprintf(stderr, "Error de conexión: %s\n", mysql_error(conn));
        mysql_close(conn);
        exit(EXIT_FAILURE);
    }
    printf("Conectado a la base de datos %s.\n\n", DB);
}

/* ========================= CLIENTES ========================= */

void alta_cliente() {
    int dni;
    char nombre[100];
    char query[256];

    printf("Ingrese DNI: ");
    scanf("%d", &dni); getchar();
    printf("Ingrese nombre: ");
    fgets(nombre, sizeof(nombre), stdin);
    nombre[strcspn(nombre, "\n")] = '\0';

    snprintf(query, sizeof(query), "CALL alta_cliente(%d, '%s')", dni, nombre);

    if (mysql_query(conn, query))
        fprintf(stderr, "Error en alta_cliente: %s\n", mysql_error(conn));
    else
        printf("Cliente agregado correctamente.\n");
}

void baja_cliente() {
    int dni;
    char query[256];
    printf("Ingrese DNI a eliminar: ");
    scanf("%d", &dni);

    snprintf(query, sizeof(query), "CALL baja_cliente(%d)", dni);

    if (mysql_query(conn, query))
        fprintf(stderr, "Error en baja_cliente: %s\n", mysql_error(conn));
    else
        printf("Cliente eliminado correctamente.\n");
}

void modificar_cliente() {
    int dni;
    char nombre[100];
    char query[256];

    printf("Ingrese DNI del cliente: ");
    scanf("%d", &dni); getchar();
    printf("Ingrese nuevo nombre: ");
    fgets(nombre, sizeof(nombre), stdin);
    nombre[strcspn(nombre, "\n")] = '\0';

    snprintf(query, sizeof(query), "CALL modificar_cliente(%d, '%s')", dni, nombre);

    if (mysql_query(conn, query))
        fprintf(stderr, "Error en modificar_cliente: %s\n", mysql_error(conn));
    else
        printf("Cliente modificado correctamente.\n");
}

/* ========================= PRODUCTOS ========================= */

void alta_producto() {
    int nro, stock;
    char query[256];
    printf("Ingrese nro producto: ");
    scanf("%d", &nro);
    printf("Ingrese stock: ");
    scanf("%d", &stock);

    snprintf(query, sizeof(query), "CALL alta_producto(%d, %d)", nro, stock);

    if (mysql_query(conn, query))
        fprintf(stderr, "Error en alta_producto: %s\n", mysql_error(conn));
    else
        printf("Producto agregado correctamente.\n");
}

void baja_producto() {
    int nro;
    char query[256];
    printf("Ingrese nro producto a eliminar: ");
    scanf("%d", &nro);

    snprintf(query, sizeof(query), "CALL baja_producto(%d)", nro);

    if (mysql_query(conn, query))
        fprintf(stderr, "Error en baja_producto: %s\n", mysql_error(conn));
    else
        printf("Producto eliminado correctamente.\n");
}

void modificar_producto() {
    int nro, stock;
    char query[256];
    printf("Ingrese nro producto: ");
    scanf("%d", &nro);
    printf("Ingrese nuevo stock: ");
    scanf("%d", &stock);

    snprintf(query, sizeof(query), "CALL modificar_producto(%d, %d)", nro, stock);

    if (mysql_query(conn, query))
        fprintf(stderr, "Error en modificar_producto: %s\n", mysql_error(conn));
    else
        printf("Producto modificado correctamente.\n");
}

/* ========================= FACTURAS ========================= */

void alta_factura() {
    int nro, dni;
    double monto;
    char query[256];
    printf("Ingrese nro factura: ");
    scanf("%d", &nro);
    printf("Ingrese monto total: ");
    scanf("%lf", &monto);
    printf("Ingrese DNI cliente: ");
    scanf("%d", &dni);

    snprintf(query, sizeof(query), "CALL alta_factura(%d, %.2f, %d)", nro, monto, dni);

    if (mysql_query(conn, query))
        fprintf(stderr, "Error en alta_factura: %s\n", mysql_error(conn));
    else
        printf("Factura agregada correctamente.\n");
}

void baja_factura() {
    int nro;
    char query[256];
    printf("Ingrese nro factura a eliminar: ");
    scanf("%d", &nro);

    snprintf(query, sizeof(query), "CALL baja_factura(%d)", nro);

    if (mysql_query(conn, query))
        fprintf(stderr, "Error en baja_factura: %s\n", mysql_error(conn));
    else
        printf("Factura eliminada correctamente.\n");
}

void modificar_factura() {
    int nro;
    double monto;
    char query[256];
    printf("Ingrese nro factura: ");
    scanf("%d", &nro);
    printf("Ingrese nuevo monto total: ");
    scanf("%lf", &monto);

    snprintf(query, sizeof(query), "CALL modificar_factura(%d, %.2f)", nro, monto);

    if (mysql_query(conn, query))
        fprintf(stderr, "Error en modificar_factura: %s\n", mysql_error(conn));
    else
        printf("Factura modificada correctamente.\n");
}

/* ========================= DETALLES ========================= */

void alta_detalle() {
    int id, producto, cantidad, nro_factura;
    char query[256];
    printf("Ingrese id detalle: ");
    scanf("%d", &id);
    printf("Ingrese nro producto: ");
    scanf("%d", &producto);
    printf("Ingrese cantidad: ");
    scanf("%d", &cantidad);
    printf("Ingrese nro factura: ");
    scanf("%d", &nro_factura);

    snprintf(query, sizeof(query), "CALL alta_detalle(%d, %d, %d, %d)", id, producto, cantidad, nro_factura);

    if (mysql_query(conn, query))
        fprintf(stderr, "Error en alta_detalle: %s\n", mysql_error(conn));
    else
        printf("Detalle agregado correctamente.\n");
}

void baja_detalle() {
    int id;
    char query[256];
    printf("Ingrese id detalle a eliminar: ");
    scanf("%d", &id);

    snprintf(query, sizeof(query), "CALL baja_detalle(%d)", id);

    if (mysql_query(conn, query))
        fprintf(stderr, "Error en baja_detalle: %s\n", mysql_error(conn));
    else
        printf("Detalle eliminado correctamente.\n");
}

void modificar_detalle() {
    int id, producto, cantidad, nro_factura;
    char query[256];
    printf("Ingrese id detalle: ");
    scanf("%d", &id);
    printf("Ingrese nro producto: ");
    scanf("%d", &producto);
    printf("Ingrese cantidad: ");
    scanf("%d", &cantidad);
    printf("Ingrese nro factura: ");
    scanf("%d", &nro_factura);

    snprintf(query, sizeof(query), "CALL modificar_detalle(%d, %d, %d, %d)", id, producto, cantidad, nro_factura);

    if (mysql_query(conn, query))
        fprintf(stderr, "Error en modificar_detalle: %s\n", mysql_error(conn));
    else
        printf("Detalle modificado correctamente.\n");
}

/* ========================= PAGOS ========================= */

void alta_pago() {
    int id, nro_factura;
    double monto;
    char fecha[20];
    char query[256];

    printf("Ingrese id pago: ");
    scanf("%d", &id);
    printf("Ingrese nro factura: ");
    scanf("%d", &nro_factura);
    printf("Ingrese monto: ");
    scanf("%lf", &monto); getchar();
    printf("Ingrese fecha (YYYY-MM-DD): ");
    fgets(fecha, sizeof(fecha), stdin);
    fecha[strcspn(fecha, "\n")] = '\0';

    snprintf(query, sizeof(query), "CALL alta_pago(%d, %d, %.2f, '%s')", id, nro_factura, monto, fecha);

    if (mysql_query(conn, query))
        fprintf(stderr, "Error en alta_pago: %s\n", mysql_error(conn));
    else
        printf("Pago agregado correctamente.\n");
}

void baja_pago() {
    int id;
    char query[256];
    printf("Ingrese id pago a eliminar: ");
    scanf("%d", &id);

    snprintf(query, sizeof(query), "CALL baja_pago(%d)", id);

    if (mysql_query(conn, query))
        fprintf(stderr, "Error en baja_pago: %s\n", mysql_error(conn));
    else
        printf("Pago eliminado correctamente.\n");
}

void modificar_pago() {
    int id;
    double monto;
    char fecha[20];
    char query[256];

    printf("Ingrese id pago: ");
    scanf("%d", &id);
    printf("Ingrese nuevo monto: ");
    scanf("%lf", &monto); getchar();
    printf("Ingrese nueva fecha (YYYY-MM-DD): ");
    fgets(fecha, sizeof(fecha), stdin);
    fecha[strcspn(fecha, "\n")] = '\0';

    snprintf(query, sizeof(query), "CALL modificar_pago(%d, %.2f, '%s')", id, monto, fecha);

    if (mysql_query(conn, query))
        fprintf(stderr, "Error en modificar_pago: %s\n", mysql_error(conn));
    else
        printf("Pago modificado correctamente.\n");
}

/* ========================= MENÚS ========================= */

void menu_clientes() {
    int op;
    do {
        printf("\n--- ABM CLIENTES ---\n1. Alta\n2. Baja\n3. Modificar\n0. Volver\nOpción: ");
        scanf("%d", &op); getchar();
        if (op == 1) alta_cliente();
        else if (op == 2) baja_cliente();
        else if (op == 3) modificar_cliente();
    } while (op != 0);
}

void menu_productos() {
    int op;
    do {
        printf("\n--- ABM PRODUCTOS ---\n1. Alta\n2. Baja\n3. Modificar\n0. Volver\nOpción: ");
        scanf("%d", &op);
        if (op == 1) alta_producto();
        else if (op == 2) baja_producto();
        else if (op == 3) modificar_producto();
    } while (op != 0);
}

void menu_facturas() {
    int op;
    do {
        printf("\n--- ABM FACTURAS ---\n1. Alta\n2. Baja\n3. Modificar\n0. Volver\nOpción: ");
        scanf("%d", &op);
        if (op == 1) alta_factura();
        else if (op == 2) baja_factura();
        else if (op == 3) modificar_factura();
    } while (op != 0);
}

void menu_detalles() {
    int op;
    do {
        printf("\n--- ABM DETALLES ---\n1. Alta\n2. Baja\n3. Modificar\n0. Volver\nOpción: ");
        scanf("%d", &op);
        if (op == 1) alta_detalle();
        else if (op == 2) baja_detalle();
        else if (op == 3) modificar_detalle();
    } while (op != 0);
}

void menu_pagos() {
    int op;
    do {
        printf("\n--- ABM PAGOS ---\n1. Alta\n2. Baja\n3. Modificar\n0. Volver\nOpción: ");
        scanf("%d", &op); getchar();
        if (op == 1) alta_pago();
        else if (op == 2) baja_pago();
        else if (op == 3) modificar_pago();
    } while (op != 0);
}

void menu_principal() {
    int op;
    do {
        printf("\n=== MENU PRINCIPAL ===\n");
        printf("1. Clientes\n2. Productos\n3. Facturas\n4. Detalles\n5. Pagos\n0. Salir\nOpción: ");
        scanf("%d", &op); getchar();

        switch (op) {
            case 1: menu_clientes(); break;
            case 2: menu_productos(); break;
            case 3: menu_facturas(); break;
            case 4: menu_detalles(); break;
            case 5: menu_pagos(); break;
            case 0: printf("Saliendo...\n"); break;
            default: printf("Opción inválida\n");
        }
    } while (op != 0);
}

/* ========================= MAIN ========================= */

int main() {
    conectar();
    menu_principal();
    mysql_close(conn);
    return 0;
}
