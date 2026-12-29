DROP TABLE IF EXISTS Employee;

CREATE TABLE Employee (
    id INTEGER PRIMARY KEY,
    name TEXT,
    salary INTEGER,
    managerId INTEGER
);

-- Problem statement example.
INSERT INTO Employee (id, name, salary, managerId) VALUES (1, 'Joe', 70000, 3);
INSERT INTO Employee (id, name, salary, managerId) VALUES (2, 'Henry', 80000, 4);
INSERT INTO Employee (id, name, salary, managerId) VALUES (3, 'Sam', 60000, NULL);
INSERT INTO Employee (id, name, salary, managerId) VALUES (4, 'Max', 90000, NULL);

-- Equal salaries do not qualify; employees without managers are excluded.
INSERT INTO Employee (id, name, salary, managerId) VALUES (5, 'Alice', 90000, 4);
INSERT INTO Employee (id, name, salary, managerId) VALUES (6, 'Bob', 120000, 4);
INSERT INTO Employee (id, name, salary, managerId) VALUES (7, 'Zoe', 200000, NULL);

-- Compare each employee only with their direct manager, including managers themselves.
INSERT INTO Employee (id, name, salary, managerId) VALUES (8, 'Carol', 100000, 6);
INSERT INTO Employee (id, name, salary, managerId) VALUES (9, 'Dave', 130000, 6);

-- Different qualifying employees may share the same name; keep both rows.
INSERT INTO Employee (id, name, salary, managerId) VALUES (10, 'Joe', 75000, 3);
