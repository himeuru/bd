DROP TABLE IF EXISTS dates;
DROP TABLE IF EXISTS sheikhs;
DROP TABLE IF EXISTS students;
DROP TABLE IF EXISTS cities;

CREATE TABLE cities (
    name    VARCHAR(100) PRIMARY KEY,
    country VARCHAR(100) NOT NULL
);

CREATE TABLE sheikhs (
    username         VARCHAR(100) PRIMARY KEY,
    registration_fee DECIMAL(10,2) DEFAULT 10000.00,
    country          VARCHAR(100) NOT NULL
);

CREATE TABLE students (
    username       VARCHAR(100) PRIMARY KEY,
    university     VARCHAR(100),
    origin_country VARCHAR(100) NOT NULL
);

CREATE TABLE dates (
    sheikh_username  VARCHAR(100) NOT NULL REFERENCES sheikhs(username)  ON DELETE CASCADE,
    student_username VARCHAR(100) NOT NULL REFERENCES students(username) ON DELETE CASCADE,
    city_name        VARCHAR(100) NOT NULL REFERENCES cities(name)       ON DELETE CASCADE,
    start_time       TIMESTAMP    NOT NULL,
    end_time         TIMESTAMP    NOT NULL,
    CHECK (end_time > start_time),
    PRIMARY KEY (sheikh_username, student_username, start_time)
);

INSERT INTO cities (name, country) VALUES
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

INSERT INTO sheikhs (username, country) VALUES
('Sheikh_Abdullah',  'UAE'),
('Sheikh_Mohammed',  'UAE'),
('Sheikh_Khalid',    'Saudi Arabia'),
('Sheikh_Faisal',    'Saudi Arabia'),
('Sheikh_Hamdan',    'UAE'),
('Sheikh_Rashid',    'UAE'),
('Sheikh_Tariq',     'Qatar'),
('Sheikh_Zayed',     'UAE'),
('Sheikh_Mansour',   'UAE'),
('Sheikh_Ibrahim',   'Kuwait'),
('Sheikh_Nasser',    'Qatar'),
('Sheikh_Saeed',     'Bahrain'),
('Sheikh_Omar',      'Saudi Arabia'),
('Sheikh_Yousef',    'Kuwait'),
('Sheikh_Majid',     'UAE'),
('Sheikh_Waleed',    'Saudi Arabia'),
('Sheikh_Hatem',     'Qatar'),
('Sheikh_Bilal',     'Bahrain'),
('Sheikh_Adel',      'Qatar'),
('Sheikh_Kareem',    'Saudi Arabia'),
('Sheikh_Fahad',     'Saudi Arabia'),
('Sheikh_Sultan',    'UAE'),
('Sheikh_Marwan',    'UAE'),
('Sheikh_Saqr',      'UAE'),
('Sheikh_Ahmad',     'Kuwait'),
('Sheikh_Jasim',     'Qatar'),
('Sheikh_Nawaf',     'Kuwait'),
('Sheikh_Badr',      'Saudi Arabia'),
('Sheikh_Talal',     'Saudi Arabia'),
('Sheikh_Turki',     'Saudi Arabia');

INSERT INTO students (username, university, origin_country) VALUES
('Anna_Ivanova',        'Moscow State University',      'Russia'),
('Olga_Petrova',        'St. Petersburg Polytechnic',   'Russia'),
('Elena_Sidorova',      'Lomonosov University',         'Russia'),
('Maria_Kozlova',       'Higher School of Economics',   'Russia'),
('Natasha_Volkova',     'RUDN University',              'Russia'),
('Darya_Morozova',      'Kazan Federal University',     'Russia'),
('Oksana_Kovalenko',    'Kyiv Polytechnic Institute',   'Ukraine'),
('Yulia_Bondarenko',    'Taras Shevchenko University',  'Ukraine'),
('Iryna_Shevchenko',    'Kharkiv National University',  'Ukraine'),
('Alina_Melnyk',        'Lviv Polytechnic',             'Ukraine'),
('Asel_Nurlanovna',     'Al-Farabi University',         'Kazakhstan'),
('Dinara_Bekova',       'Nazarbayev University',        'Kazakhstan'),
('Madina_Akhmetova',    'Eurasian National University', 'Kazakhstan'),
('Yana_Karpova',        'Belarusian State University',  'Belarus'),
('Viktoria_Lukashenko', 'BSU Economics',                'Belarus'),
('Sophie_Mueller',      'LMU Munich',                   'Germany'),
('Hannah_Schmidt',      'TU Berlin',                    'Germany'),
('Clara_Fischer',       'Heidelberg University',        'Germany'),
('Camille_Dubois',      'Sorbonne University',          'France'),
('Amelie_Laurent',      'Sciences Po Paris',            'France'),
('Isabella_Rossi',      'University of Bologna',        'Italy'),
('Giulia_Ferrari',      'La Sapienza Rome',             'Italy'),
('Sofia_Garcia',        'Complutense University',       'Spain'),
('Valentina_Diaz',      'University of Barcelona',      'Spain'),
('Ana_Carvalho',        'University of Lisbon',         'Portugal'),
('Katarzyna_Kowalski',  'Warsaw University',            'Poland'),
('Agnieszka_Nowak',     'Jagiellonian University',      'Poland'),
('Mia_Johansson',       'Stockholm University',         'Sweden'),
('Emma_Lindqvist',      'Uppsala University',           'Sweden'),
('Laura_Virtanen',      'University of Helsinki',       'Finland'),
('Zeynep_Yilmaz',       'Bogazici University',          'Turkey'),
('Elif_Demir',          'Istanbul Technical University','Turkey'),
('Priya_Sharma',        'Delhi University',             'India'),
('Divya_Patel',         'Mumbai University',            'India'),
('Sara_Ahmed',          'Cairo University',             'Egypt'),
('Nadia_Hassan',        'Alexandria University',        'Egypt'),
('Lena_Braun',          'Goethe University Frankfurt',  'Germany'),
('Petra_Novak',         'Charles University Prague',    'Czech Republic'),
('Monika_Horvath',      'ELTE Budapest',                'Hungary'),
('Anastasia_Popova',    'Novosibirsk State University', 'Russia');

INSERT INTO dates (sheikh_username, student_username, city_name, start_time, end_time)
SELECT s.username, st.username, c.name,
       bt::timestamp, bt::timestamp + interval '3 hours'
FROM (VALUES
    ('Sheikh_Mohammed',  'Anna_Ivanova',        'Dubai',     '2024-01-05 10:00'),
    ('Sheikh_Mohammed',  'Sophie_Mueller',      'London',    '2024-01-19 14:00'),
    ('Sheikh_Mohammed',  'Camille_Dubois',      'Paris',     '2024-02-03 18:00'),
    ('Sheikh_Mohammed',  'Giulia_Ferrari',      'Dubai',     '2024-03-15 10:00'),
    ('Sheikh_Mohammed',  'Isabella_Rossi',      'Paris',     '2024-04-20 14:00'),
    ('Sheikh_Mohammed',  'Zeynep_Yilmaz',       'Istanbul',  '2024-05-11 10:00'),

    ('Sheikh_Abdullah',  'Olga_Petrova',        'Dubai',     '2024-01-08 10:00'),
    ('Sheikh_Abdullah',  'Elena_Sidorova',      'Abu Dhabi', '2024-01-22 14:00'),
    ('Sheikh_Abdullah',  'Oksana_Kovalenko',    'Istanbul',  '2024-02-10 10:00'),
    ('Sheikh_Abdullah',  'Sara_Ahmed',          'Dubai',     '2024-04-14 10:00'),

    ('Sheikh_Hamdan',    'Maria_Kozlova',       'Dubai',     '2024-01-10 10:00'),
    ('Sheikh_Hamdan',    'Asel_Nurlanovna',     'Tokyo',     '2024-02-14 14:00'),
    ('Sheikh_Hamdan',    'Hannah_Schmidt',      'London',    '2024-03-01 10:00'),
    ('Sheikh_Hamdan',    'Clara_Fischer',       'Paris',     '2024-04-05 10:00'),
    ('Sheikh_Hamdan',    'Mia_Johansson',       'Dubai',     '2024-05-10 10:00'),
    ('Sheikh_Hamdan',    'Emma_Lindqvist',      'Moscow',    '2024-06-15 10:00'),
    ('Sheikh_Hamdan',    'Elif_Demir',          'Istanbul',  '2024-07-20 10:00'),

    ('Sheikh_Khalid',    'Natasha_Volkova',     'Riyadh',    '2024-01-15 10:00'),
    ('Sheikh_Khalid',    'Darya_Morozova',      'Doha',      '2024-02-20 14:00'),
    ('Sheikh_Khalid',    'Yulia_Bondarenko',    'Dubai',     '2024-03-10 10:00'),
    ('Sheikh_Khalid',    'Sofia_Garcia',        'Istanbul',  '2024-04-15 14:00'),
    ('Sheikh_Khalid',    'Valentina_Diaz',      'Dubai',     '2024-05-20 10:00'),
    ('Sheikh_Khalid',    'Ana_Carvalho',        'London',    '2024-06-25 14:00'),
    ('Sheikh_Khalid',    'Katarzyna_Kowalski',  'Moscow',    '2024-07-10 10:00'),
    ('Sheikh_Khalid',    'Lena_Braun',          'London',    '2024-08-05 10:00'),

    ('Sheikh_Faisal',    'Iryna_Shevchenko',    'Dubai',     '2024-01-20 10:00'),
    ('Sheikh_Faisal',    'Alina_Melnyk',        'Istanbul',  '2024-03-05 14:00'),
    ('Sheikh_Faisal',    'Priya_Sharma',        'Dubai',     '2024-05-18 10:00'),

    ('Sheikh_Rashid',    'Yana_Karpova',        'Dubai',     '2024-02-01 10:00'),
    ('Sheikh_Rashid',    'Viktoria_Lukashenko', 'Moscow',    '2024-02-28 14:00'),
    ('Sheikh_Rashid',    'Dinara_Bekova',       'Doha',      '2024-04-10 10:00'),
    ('Sheikh_Rashid',    'Madina_Akhmetova',    'Dubai',     '2024-05-05 14:00'),
    ('Sheikh_Rashid',    'Nadia_Hassan',        'Dubai',     '2024-07-22 10:00'),

    ('Sheikh_Tariq',     'Agnieszka_Nowak',     'Doha',      '2024-01-25 10:00'),
    ('Sheikh_Tariq',     'Laura_Virtanen',      'Tokyo',     '2024-03-20 14:00'),
    ('Sheikh_Tariq',     'Petra_Novak',         'Doha',      '2024-06-10 10:00'),

    ('Sheikh_Zayed',     'Anna_Ivanova',        'Abu Dhabi', '2024-02-05 10:00'),
    ('Sheikh_Zayed',     'Sophie_Mueller',      'Dubai',     '2024-03-25 14:00'),
    ('Sheikh_Zayed',     'Camille_Dubois',      'London',    '2024-05-15 10:00'),
    ('Sheikh_Zayed',     'Divya_Patel',         'Dubai',     '2024-07-08 10:00'),

    ('Sheikh_Mansour',   'Olga_Petrova',        'New York',  '2024-02-12 10:00'),
    ('Sheikh_Mansour',   'Maria_Kozlova',       'London',    '2024-04-01 14:00'),
    ('Sheikh_Mansour',   'Giulia_Ferrari',      'Istanbul',  '2024-06-01 10:00'),

    ('Sheikh_Ibrahim',   'Natasha_Volkova',     'Dubai',     '2024-03-08 10:00'),
    ('Sheikh_Ibrahim',   'Hannah_Schmidt',      'Dubai',     '2024-05-01 14:00'),
    ('Sheikh_Ibrahim',   'Monika_Horvath',      'Dubai',     '2024-07-15 10:00'),

    ('Sheikh_Nasser',    'Elena_Sidorova',      'Doha',      '2024-02-18 10:00'),
    ('Sheikh_Nasser',    'Asel_Nurlanovna',     'Dubai',     '2024-04-22 14:00'),

    ('Sheikh_Saeed',     'Oksana_Kovalenko',    'Doha',      '2024-03-12 10:00'),
    ('Sheikh_Saeed',     'Iryna_Shevchenko',    'Dubai',     '2024-06-08 14:00'),

    ('Sheikh_Omar',      'Darya_Morozova',      'Riyadh',    '2024-01-30 10:00'),
    ('Sheikh_Omar',      'Clara_Fischer',       'Dubai',     '2024-04-28 14:00'),
    ('Sheikh_Omar',      'Anastasia_Popova',    'Moscow',    '2024-07-03 10:00'),

    ('Sheikh_Yousef',    'Yulia_Bondarenko',    'Doha',      '2024-02-25 10:00'),
    ('Sheikh_Yousef',    'Alina_Melnyk',        'Dubai',     '2024-05-25 14:00'),

    ('Sheikh_Majid',     'Sofia_Garcia',        'Dubai',     '2024-03-18 10:00'),
    ('Sheikh_Majid',     'Valentina_Diaz',      'Abu Dhabi', '2024-06-12 10:00'),
    ('Sheikh_Majid',     'Zeynep_Yilmaz',       'Dubai',     '2024-08-10 10:00'),

    ('Sheikh_Waleed',    'Ana_Carvalho',        'Riyadh',    '2024-04-08 10:00'),
    ('Sheikh_Waleed',    'Mia_Johansson',       'Dubai',     '2024-07-01 14:00'),

    ('Sheikh_Hatem',     'Yana_Karpova',        'Doha',      '2024-02-22 10:00'),
    ('Sheikh_Hatem',     'Katarzyna_Kowalski',  'Dubai',     '2024-05-18 14:00'),

    ('Sheikh_Bilal',     'Viktoria_Lukashenko', 'Doha',      '2024-03-28 10:00'),
    ('Sheikh_Bilal',     'Emma_Lindqvist',      'Dubai',     '2024-07-05 14:00'),

    ('Sheikh_Adel',      'Dinara_Bekova',       'Doha',      '2024-04-18 10:00'),
    ('Sheikh_Adel',      'Laura_Virtanen',      'Dubai',     '2024-07-10 14:00'),

    ('Sheikh_Kareem',    'Madina_Akhmetova',    'Riyadh',    '2024-05-28 10:00'),
    ('Sheikh_Kareem',    'Agnieszka_Nowak',     'Dubai',     '2024-07-15 14:00'),

    ('Sheikh_Fahad',     'Priya_Sharma',        'Riyadh',    '2024-03-22 10:00'),
    ('Sheikh_Fahad',     'Divya_Patel',         'Doha',      '2024-06-05 14:00'),
    ('Sheikh_Fahad',     'Sara_Ahmed',          'Riyadh',    '2024-08-18 10:00'),

    ('Sheikh_Sultan',    'Lena_Braun',          'Dubai',     '2024-02-08 10:00'),
    ('Sheikh_Sultan',    'Petra_Novak',         'Abu Dhabi', '2024-05-03 14:00'),
    ('Sheikh_Sultan',    'Nadia_Hassan',        'Dubai',     '2024-08-22 10:00'),

    ('Sheikh_Marwan',    'Monika_Horvath',      'Istanbul',  '2024-03-15 10:00'),
    ('Sheikh_Marwan',    'Anastasia_Popova',    'Dubai',     '2024-06-20 14:00'),

    ('Sheikh_Saqr',      'Elif_Demir',          'Dubai',     '2024-04-02 10:00'),
    ('Sheikh_Saqr',      'Zeynep_Yilmaz',       'Doha',      '2024-07-25 14:00'),

    ('Sheikh_Ahmad',     'Sara_Ahmed',          'Tokyo',     '2024-02-16 10:00'),
    ('Sheikh_Ahmad',     'Nadia_Hassan',        'London',    '2024-05-30 14:00'),

    ('Sheikh_Jasim',     'Priya_Sharma',        'Doha',      '2024-04-25 10:00'),
    ('Sheikh_Jasim',     'Divya_Patel',         'Doha',      '2024-07-18 14:00'),

    ('Sheikh_Nawaf',     'Lena_Braun',          'Dubai',     '2024-03-30 10:00'),
    ('Sheikh_Nawaf',     'Petra_Novak',         'London',    '2024-07-28 14:00'),

    ('Sheikh_Badr',      'Monika_Horvath',      'Riyadh',    '2024-05-12 10:00'),
    ('Sheikh_Badr',      'Anastasia_Popova',    'Riyadh',    '2024-08-15 14:00'),

    ('Sheikh_Talal',     'Elif_Demir',          'Riyadh',    '2024-04-30 10:00'),
    ('Sheikh_Talal',     'Zeynep_Yilmaz',       'New York',  '2024-08-28 14:00'),

    ('Sheikh_Turki',     'Anna_Ivanova',        'Riyadh',    '2024-06-18 10:00'),
    ('Sheikh_Turki',     'Sophie_Mueller',      'Doha',      '2024-09-05 14:00')
) AS v(sn, stn, cn, bt)
JOIN sheikhs  s  ON s.username  = v.sn
JOIN students st ON st.username = v.stn
JOIN cities   c  ON c.name      = v.cn;

CREATE OR REPLACE FUNCTION fn_check_overlap()
RETURNS TRIGGER AS $$
BEGIN
    IF EXISTS (
        SELECT 1 FROM dates
        WHERE sheikh_username = NEW.sheikh_username
          AND (sheikh_username, student_username, start_time)
              <> (NEW.sheikh_username, NEW.student_username, NEW.start_time)
          AND start_time < NEW.end_time
          AND end_time   > NEW.start_time
    ) THEN
        RAISE EXCEPTION 'Шейх % уже занят в этот период', NEW.sheikh_username;
    END IF;
    IF EXISTS (
        SELECT 1 FROM dates
        WHERE student_username = NEW.student_username
          AND (sheikh_username, student_username, start_time)
              <> (NEW.sheikh_username, NEW.student_username, NEW.start_time)
          AND start_time < NEW.end_time
          AND end_time   > NEW.start_time
    ) THEN
        RAISE EXCEPTION 'Студентка % уже занята в этот период', NEW.student_username;
    END IF;
    RETURN NEW;
END;
$$ LANGUAGE plpgsql;

CREATE TRIGGER trg_no_overlap
BEFORE INSERT OR UPDATE ON dates
FOR EACH ROW EXECUTE FUNCTION fn_check_overlap();
