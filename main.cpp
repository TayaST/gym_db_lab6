#include "gym_app.h"
#include <iostream>

int main() {
    const std::string conninfo =
        "host=localhost dbname=gym_db user=gym_user password=gym_pass";

    PGconn* conn = connectToDB(conninfo);
    if (!conn) return 1;

    std::cout << "====================================================\n";
    std::cout << "  Connected to gym_db successfully!\n";
    std::cout << "  Database: Gym (trainings & memberships)\n";
    std::cout << "====================================================\n\n";

    std::cout << "=== Query 1: Clients born after 1995-01-01 ===\n";
    runQuery(conn,
        "SELECT client_id, full_name, birth_day FROM clients "
        "WHERE birth_day > '1995-01-01';");

    std::cout << "=== Query 2: Trainings with client & trainer names (INNER JOIN) ===\n";
    runQuery(conn,
        "SELECT t.training_id, c.full_name AS client, tr.full_name AS trainer, "
        "t.training_date, t.training_type, t.duration_min "
        "FROM trainings t "
        "INNER JOIN clients c ON t.client_id = c.client_id "
        "INNER JOIN trainers tr ON t.trainer_id = tr.trainer_id;");

    std::cout << "=== Query 3: All clients and their memberships (LEFT JOIN) ===\n";
    runQuery(conn,
        "SELECT c.full_name, m.title, cm.start_date, cm.end_date "
        "FROM clients c "
        "LEFT JOIN client_memberships cm ON c.client_id = cm.client_id "
        "LEFT JOIN memberships m ON cm.membership_id = m.membership_id;");

    std::cout << "=== Query 4: Training count per client (COUNT + GROUP BY) ===\n";
    runQuery(conn,
        "SELECT c.full_name, COUNT(t.training_id) AS training_count "
        "FROM clients c "
        "LEFT JOIN trainings t ON c.client_id = t.client_id "
        "GROUP BY c.client_id, c.full_name "
        "ORDER BY training_count DESC;");

    std::cout << "=== Query 5: Total & average duration by training type (SUM, AVG) ===\n";
    runQuery(conn,
        "SELECT training_type, COUNT(*) AS count, "
        "SUM(duration_min) AS total_min, AVG(duration_min) AS avg_min "
        "FROM trainings GROUP BY training_type ORDER BY total_min DESC;");

    std::cout << "=== Query 6: Training types with total duration > 100 min (HAVING) ===\n";
    runQuery(conn,
        "SELECT training_type, SUM(duration_min) AS total_min "
        "FROM trainings GROUP BY training_type "
        "HAVING SUM(duration_min) > 100;");

    std::cout << "=== Query 7: Clients with active membership today (subquery) ===\n";
    runQuery(conn,
        "SELECT full_name FROM clients "
        "WHERE client_id IN ("
        "  SELECT client_id FROM client_memberships "
        "  WHERE CURRENT_DATE BETWEEN start_date AND end_date"
        ");");

    std::cout << "=== Query 8: Trainings of trainer Orlov in 2025 (JOIN + WHERE) ===\n";
    runQuery(conn,
        "SELECT c.full_name AS client, t.training_date, t.training_type, t.duration_min "
        "FROM trainings t "
        "JOIN clients c ON t.client_id = c.client_id "
        "JOIN trainers tr ON t.trainer_id = tr.trainer_id "
        "WHERE tr.full_name = 'Орлов Сергей Викторович' "
        "  AND t.training_date >= '2025-01-01' "
        "  AND t.training_date < '2026-01-01';");

    std::cout << "=== Query 9: All trainers and their trainings count (RIGHT JOIN) ===\n";
    runQuery(conn,
        "SELECT tr.full_name, COUNT(t.training_id) AS trainings_count "
        "FROM trainings t "
        "RIGHT JOIN trainers tr ON t.trainer_id = tr.trainer_id "
        "GROUP BY tr.trainer_id, tr.full_name;");

    std::cout << "=== Query 10: Clients who spent more than 5000 (HAVING + SUM) ===\n";
    runQuery(conn,
        "SELECT c.full_name, SUM(m.price) AS total_spent "
        "FROM clients c "
        "JOIN client_memberships cm ON c.client_id = cm.client_id "
        "JOIN memberships m ON cm.membership_id = m.membership_id "
        "GROUP BY c.client_id, c.full_name "
        "HAVING SUM(m.price) > 5000 "
        "ORDER BY total_spent DESC;");

    disconnectDB(conn);
    return 0;
}