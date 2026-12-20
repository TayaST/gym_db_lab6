-- ============================================================
-- Лабораторная работа №6. База данных "Спортзал" (gym_db)
-- 10 запросов к БД
-- ============================================================

-- Query 1: Клиенты, родившиеся после 1995-01-01 (WHERE)
SELECT client_id, full_name, birth_day
FROM clients
WHERE birth_day > '1995-01-01';

-- Query 2: Тренировки с именами клиентов и тренеров (INNER JOIN)
SELECT t.training_id, c.full_name AS client, tr.full_name AS trainer,
       t.training_date, t.training_type, t.duration_min
FROM trainings t
INNER JOIN clients c ON t.client_id = c.client_id
INNER JOIN trainers tr ON t.trainer_id = tr.trainer_id;

-- Query 3: Все клиенты и их абонементы (LEFT JOIN)
SELECT c.full_name, m.title, cm.start_date, cm.end_date
FROM clients c
LEFT JOIN client_memberships cm ON c.client_id = cm.client_id
LEFT JOIN memberships m ON cm.membership_id = m.membership_id;

-- Query 4: Количество тренировок у каждого клиента (COUNT + GROUP BY)
SELECT c.full_name, COUNT(t.training_id) AS training_count
FROM clients c
LEFT JOIN trainings t ON c.client_id = t.client_id
GROUP BY c.client_id, c.full_name
ORDER BY training_count DESC;

-- Query 5: Суммарная и средняя длительность по типам тренировок (SUM, AVG)
SELECT training_type,
       COUNT(*) AS count,
       SUM(duration_min) AS total_min,
       AVG(duration_min) AS avg_min
FROM trainings
GROUP BY training_type
ORDER BY total_min DESC;

-- Query 6: Типы тренировок с суммарной длительностью > 100 минут (HAVING)
SELECT training_type, SUM(duration_min) AS total_min
FROM trainings
GROUP BY training_type
HAVING SUM(duration_min) > 100;

-- Query 7: Клиенты с активным абонементом на текущую дату (подзапрос)
SELECT full_name
FROM clients
WHERE client_id IN (
    SELECT client_id
    FROM client_memberships
    WHERE CURRENT_DATE BETWEEN start_date AND end_date
);

-- Query 8: Тренировки тренера Орлова за 2025 год (JOIN + WHERE)
SELECT c.full_name AS client, t.training_date, t.training_type, t.duration_min
FROM trainings t
JOIN clients c ON t.client_id = c.client_id
JOIN trainers tr ON t.trainer_id = tr.trainer_id
WHERE tr.full_name = 'Орлов Сергей Викторович'
  AND t.training_date >= '2025-01-01'
  AND t.training_date < '2026-01-01';

-- Query 9: Все тренеры и количество их тренировок (RIGHT JOIN + COUNT)
SELECT tr.full_name, COUNT(t.training_id) AS trainings_count
FROM trainings t
RIGHT JOIN trainers tr ON t.trainer_id = tr.trainer_id
GROUP BY tr.trainer_id, tr.full_name;

-- Query 10: Клиенты, потратившие на абонементы больше 5000 (HAVING + SUM)
SELECT c.full_name, SUM(m.price) AS total_spent
FROM clients c
JOIN client_memberships cm ON c.client_id = cm.client_id
JOIN memberships m ON cm.membership_id = m.membership_id
GROUP BY c.client_id, c.full_name
HAVING SUM(m.price) > 5000
ORDER BY total_spent DESC;