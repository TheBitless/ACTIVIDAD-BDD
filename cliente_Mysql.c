// cliente_mysql.c
#include <mysql.h>
#include <stdio.h>
#include <stdlib.h>

#define HOST "10.101.0.12"
#define USER "195347"      // reemplaza por tu legajo
#define PASS "MundoCruel"
#define DB   "PRIMER_EVALUACION"
#define PORT 3306

int main() {
    MYSQL *conn = mysql_init(NULL);
    if (!conn) {
        fprintf(stderr, "Error inicializando conexión\n");
        return 1;
    }

    if (!mysql_real_connect(conn, HOST, USER, PASS, DB, PORT, NULL, 0)) {
        fprintf(stderr, "Error al conectar: %s\n", mysql_error(conn));
        mysql_close(conn);
        return 1;
    }

    // ejemplo: consultar estudiante
    const char *query = "CALL PRO_AGREGAR_CONSULTAR_ESTUDIANTE(196668, 'Falco', 'Joaquin', 'A')";
    if (mysql_query(conn, query)) {
        fprintf(stderr, "Error en query: %s\n", mysql_error(conn));
        mysql_close(conn);
        return 1;
    }

    MYSQL_RES *res = mysql_store_result(conn);
    if (res) {
        MYSQL_ROW row;
        while ((row = mysql_fetch_row(res))) {
            for (int i = 0; i < mysql_num_fields(res); i++) {
                printf("%s\t", row[i] ? row[i] : "NULL");
            }
            printf("\n");
        }
        mysql_free_result(res);
    }

    mysql_close(conn);
    return 0;
}
