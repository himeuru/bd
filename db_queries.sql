-- ============================================================
--  AbuDabinder — задание преподавателя
--  Запускать ПОСЛЕ db_init.sql
-- ============================================================

-- ── ЗАПРОСЫ ДО ИНДЕКСОВ ──────────────────────────────────────

EXPLAIN ANALYZE
SELECT
    d.sheikh_username  AS "Шейх",
    d.student_username AS "Студентка",
    d.start_time       AS "Начало",
    d.end_time         AS "Конец"
FROM dates d
WHERE d.city_name = 'Dubai'
ORDER BY d.start_time;

EXPLAIN ANALYZE
SELECT
    d.student_username AS "Студентка",
    d.city_name        AS "Город",
    d.start_time       AS "Начало",
    d.end_time         AS "Конец"
FROM dates d
WHERE d.sheikh_username = 'Sheikh_Hamdan'
ORDER BY d.start_time;

EXPLAIN ANALYZE
SELECT
    st.username               AS "Студентка",
    st.origin_country         AS "Страна",
    COUNT(d.student_username) AS "Свиданий"
FROM students st
LEFT JOIN dates d ON st.username = d.student_username
GROUP BY st.username, st.origin_country
ORDER BY COUNT(d.student_username) ASC
LIMIT 1;

EXPLAIN ANALYZE
SELECT
    s.username               AS "Шейх",
    s.country                AS "Страна",
    COUNT(d.sheikh_username) AS "Свиданий"
FROM sheikhs s
LEFT JOIN dates d ON s.username = d.sheikh_username
GROUP BY s.username, s.country
ORDER BY COUNT(d.sheikh_username) DESC
LIMIT 1;

-- ── СОЗДАНИЕ ИНДЕКСОВ ─────────────────────────────────────────

CREATE INDEX idx_dates_city     ON dates(city_name);
CREATE INDEX idx_dates_sheikh   ON dates(sheikh_username);
CREATE INDEX idx_dates_student  ON dates(student_username);
CREATE INDEX idx_dates_shk_time ON dates(sheikh_username,  start_time, end_time);
CREATE INDEX idx_dates_std_time ON dates(student_username, start_time, end_time);

ANALYZE dates;

-- ── ЗАПРОСЫ ПОСЛЕ ИНДЕКСОВ ───────────────────────────────────

EXPLAIN ANALYZE
SELECT
    d.sheikh_username  AS "Шейх",
    d.student_username AS "Студентка",
    d.start_time       AS "Начало",
    d.end_time         AS "Конец"
FROM dates d
WHERE d.city_name = 'Dubai'
ORDER BY d.start_time;

EXPLAIN ANALYZE
SELECT
    d.student_username AS "Студентка",
    d.city_name        AS "Город",
    d.start_time       AS "Начало",
    d.end_time         AS "Конец"
FROM dates d
WHERE d.sheikh_username = 'Sheikh_Hamdan'
ORDER BY d.start_time;

EXPLAIN ANALYZE
SELECT
    st.username               AS "Студентка",
    st.origin_country         AS "Страна",
    COUNT(d.student_username) AS "Свиданий"
FROM students st
LEFT JOIN dates d ON st.username = d.student_username
GROUP BY st.username, st.origin_country
ORDER BY COUNT(d.student_username) ASC
LIMIT 1;

EXPLAIN ANALYZE
SELECT
    s.username               AS "Шейх",
    s.country                AS "Страна",
    COUNT(d.sheikh_username) AS "Свиданий"
FROM sheikhs s
LEFT JOIN dates d ON s.username = d.sheikh_username
GROUP BY s.username, s.country
ORDER BY COUNT(d.sheikh_username) DESC
LIMIT 1;

-- ── ПРОВЕРКА: индексы действительно существуют ───────────────

SELECT indexname AS "Индекс", indexdef AS "Определение"
FROM pg_indexes
WHERE tablename = 'dates'
ORDER BY indexname;
