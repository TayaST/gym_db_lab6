#include "gym_app.h"
#include <iostream>

PGconn* connectToDB(const std::string& conninfo) {
    PGconn* conn = PQconnectdb(conninfo.c_str());
    if (PQstatus(conn) != CONNECTION_OK) {
        std::cerr << "Connection failed: " << PQerrorMessage(conn) << std::endl;
        PQfinish(conn);
        return nullptr;
    }
    return conn;
}

void disconnectDB(PGconn* conn) {
    if (conn) PQfinish(conn);
}

void runQuery(PGconn* conn, const std::string& sql) {
    PGresult* res = PQexec(conn, sql.c_str());
    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        std::cerr << "Query failed: " << PQerrorMessage(conn) << std::endl;
        PQclear(res);
        return;
    }

    int rows = PQntuples(res);
    int cols = PQnfields(res);

    for (int i = 0; i < cols; ++i)
        std::cout << PQfname(res, i) << "\t";
    std::cout << std::endl;

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c)
            std::cout << PQgetvalue(res, r, c) << "\t";
        std::cout << std::endl;
    }
    std::cout << std::endl;

    PQclear(res);
}