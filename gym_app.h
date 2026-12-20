#ifndef GYM_APP_H
#define GYM_APP_H

#include <libpq-fe.h>
#include <string>

PGconn* connectToDB(const std::string& conninfo);
void disconnectDB(PGconn* conn);
void runQuery(PGconn* conn, const std::string& sql);

#endif