DROP TABLE IF EXISTS gdm_dates;
DROP TABLE IF EXISTS gdm_sheikhs;
DROP TABLE IF EXISTS gdm_students;
DROP TABLE IF EXISTS gdm_cities;

DROP FUNCTION IF EXISTS fn_check_dates() CASCADE;
DROP FUNCTION IF EXISTS fn_sheikh_gender_change() CASCADE;
DROP FUNCTION IF EXISTS fn_student_gender_change() CASCADE;

CREATE TABLE gdm_cities (
    name    VARCHAR(100) PRIMARY KEY,
    country VARCHAR(100) NOT NULL
);

CREATE TABLE gdm_sheikhs (
    username         VARCHAR(100) PRIMARY KEY,
    gender           VARCHAR(10)  NOT NULL CHECK (gender IN ('male', 'female')),
    registration_fee DECIMAL(10,2) DEFAULT 10000.00,
    country          VARCHAR(100) NOT NULL
);

CREATE TABLE gdm_students (
    username       VARCHAR(100) PRIMARY KEY,
    gender         VARCHAR(10)  NOT NULL CHECK (gender IN ('male', 'female')),
    university     VARCHAR(100),
    origin_country VARCHAR(100) NOT NULL
);

CREATE TABLE gdm_dates (
    sheikh_username  VARCHAR(100) NOT NULL REFERENCES gdm_sheikhs(username)  ON DELETE CASCADE,
    student_username VARCHAR(100) NOT NULL REFERENCES gdm_students(username) ON DELETE CASCADE,
    city_name        VARCHAR(100) NOT NULL REFERENCES gdm_cities(name)       ON DELETE CASCADE,
    start_time       TIMESTAMP    NOT NULL,
    end_time         TIMESTAMP    NOT NULL,
    CHECK (end_time > start_time),
    PRIMARY KEY (sheikh_username, student_username, start_time)
);

INSERT INTO gdm_cities (name, country) VALUES
('Dubai',     'UAE'),
('Abu Dhabi', 'UAE'),
('London',    'UK'),
('Paris',     'France'),
('Moscow',    'Russia'),
('New York',  'USA'),
('Istanbul',  'Turkey'),
('Tokyo',     'Japan'),
('Riyadh',    'Saudi Arabia'),
('Doha',      'Qatar');

INSERT INTO gdm_sheikhs (username, gender, country)
SELECT
    'Sheikh_' || n,
    CASE WHEN n % 3 = 0 THEN 'female' ELSE 'male' END,
    (ARRAY['UAE','Saudi Arabia','Qatar','Kuwait','Bahrain'])[(n % 5) + 1]
FROM generate_series(1, 200000) AS n;

INSERT INTO gdm_students (username, gender, university, origin_country)
SELECT
    'Student_' || n,
    CASE WHEN n % 3 = 0 THEN 'male' ELSE 'female' END,
    'University_' || ((n % 500) + 1),
    (ARRAY['Russia','Ukraine','Kazakhstan','Belarus','Poland',
           'Germany','France','Italy','Spain','Brazil',
           'Turkey','India','Egypt','Sweden','Finland',
           'Portugal','Czech Republic','Hungary','Romania','Serbia'])[(n % 20) + 1]
FROM generate_series(1, 200000) AS n;

INSERT INTO gdm_dates (sheikh_username, student_username, city_name, start_time, end_time)
SELECT
    'Sheikh_'  || sheikh_n,
    'Student_' || student_n,
    (ARRAY['Dubai','Abu Dhabi','London','Paris','Moscow',
           'New York','Istanbul','Tokyo','Riyadh','Doha'])[(row_num % 10) + 1],
    '2020-01-01'::timestamp
        + (((row_num - 1) / 6) * interval '1 day')
        + (((row_num - 1) % 6) * interval '4 hours'),
    '2020-01-01'::timestamp
        + (((row_num - 1) / 6) * interval '1 day')
        + (((row_num - 1) % 6) * interval '4 hours')
        + interval '3 hours'
FROM (
    SELECT
        n                              AS sheikh_n,
        ((n + 99998) % 200000) + 1    AS student_n,
        row_number() OVER ()          AS row_num
    FROM generate_series(1, 200000) AS n
    WHERE n % 3 <> 0
) sub
WHERE student_n % 3 <> 0;

CREATE INDEX idx_gdm_dates_city     ON gdm_dates(city_name);
CREATE INDEX idx_gdm_dates_sheikh   ON gdm_dates(sheikh_username);
CREATE INDEX idx_gdm_dates_student  ON gdm_dates(student_username);
CREATE INDEX idx_gdm_dates_shk_time ON gdm_dates(sheikh_username,  start_time, end_time);
CREATE INDEX idx_gdm_dates_std_time ON gdm_dates(student_username, start_time, end_time);

ANALYZE gdm_dates;

CREATE OR REPLACE FUNCTION fn_check_dates()
RETURNS TRIGGER AS $$
DECLARE
    v_sheikh_gender  VARCHAR(10);
    v_student_gender VARCHAR(10);
BEGIN
    SELECT gender INTO v_sheikh_gender
    FROM gdm_sheikhs WHERE username = NEW.sheikh_username;

    SELECT gender INTO v_student_gender
    FROM gdm_students WHERE username = NEW.student_username;

    IF v_sheikh_gender = v_student_gender THEN
        RAISE EXCEPTION
            'Свидание запрещено: % и % одного пола (%)',
            NEW.sheikh_username, NEW.student_username, v_sheikh_gender;
    END IF;

    IF EXISTS (
        SELECT 1 FROM gdm_dates
        WHERE sheikh_username = NEW.sheikh_username
          AND (sheikh_username, student_username, start_time)
              <> (NEW.sheikh_username, NEW.student_username, NEW.start_time)
          AND start_time < NEW.end_time
          AND end_time   > NEW.start_time
    ) THEN
        RAISE EXCEPTION 'Шейх % уже занят в этот период', NEW.sheikh_username;
    END IF;

    IF EXISTS (
        SELECT 1 FROM gdm_dates
        WHERE student_username = NEW.student_username
          AND (sheikh_username, student_username, start_time)
              <> (NEW.sheikh_username, NEW.student_username, NEW.start_time)
          AND start_time < NEW.end_time
          AND end_time   > NEW.start_time
    ) THEN
        RAISE EXCEPTION 'Студент % уже занят в этот период', NEW.student_username;
    END IF;

    RETURN NEW;
END;
$$ LANGUAGE plpgsql;

CREATE TRIGGER trg_check_dates
BEFORE INSERT OR UPDATE ON gdm_dates
FOR EACH ROW EXECUTE PROCEDURE fn_check_dates();

CREATE OR REPLACE FUNCTION fn_sheikh_gender_change()
RETURNS TRIGGER AS $$
BEGIN
    IF NEW.gender <> OLD.gender THEN
        IF EXISTS (
            SELECT 1 FROM gdm_dates d
            JOIN gdm_students st ON st.username = d.student_username
            WHERE d.sheikh_username = NEW.username
              AND st.gender = NEW.gender
        ) THEN
            RAISE EXCEPTION
                'Нельзя сменить пол шейха %: существуют однополые свидания',
                NEW.username;
        END IF;
    END IF;
    RETURN NEW;
END;
$$ LANGUAGE plpgsql;

CREATE TRIGGER trg_sheikh_gender_change
BEFORE UPDATE ON gdm_sheikhs
FOR EACH ROW EXECUTE PROCEDURE fn_sheikh_gender_change();

CREATE OR REPLACE FUNCTION fn_student_gender_change()
RETURNS TRIGGER AS $$
BEGIN
    IF NEW.gender <> OLD.gender THEN
        IF EXISTS (
            SELECT 1 FROM gdm_dates d
            JOIN gdm_sheikhs s ON s.username = d.sheikh_username
            WHERE d.student_username = NEW.username
              AND s.gender = NEW.gender
        ) THEN
            RAISE EXCEPTION
                'Нельзя сменить пол студента %: существуют однополые свидания',
                NEW.username;
        END IF;
    END IF;
    RETURN NEW;
END;
$$ LANGUAGE plpgsql;

CREATE TRIGGER trg_student_gender_change
BEFORE UPDATE ON gdm_students
FOR EACH ROW EXECUTE PROCEDURE fn_student_gender_change();