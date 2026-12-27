DROP TABLE IF EXISTS Views;

CREATE TABLE Views (
    article_id INTEGER,
    author_id INTEGER,
    viewer_id INTEGER,
    view_date DATE
);

-- Problem statement example, including duplicate rows.
INSERT INTO Views (article_id, author_id, viewer_id, view_date) VALUES (1, 3, 5, '2019-08-01');
INSERT INTO Views (article_id, author_id, viewer_id, view_date) VALUES (1, 3, 6, '2019-08-02');
INSERT INTO Views (article_id, author_id, viewer_id, view_date) VALUES (2, 7, 7, '2019-08-01');
INSERT INTO Views (article_id, author_id, viewer_id, view_date) VALUES (2, 7, 6, '2019-08-02');
INSERT INTO Views (article_id, author_id, viewer_id, view_date) VALUES (4, 7, 1, '2019-07-22');
INSERT INTO Views (article_id, author_id, viewer_id, view_date) VALUES (3, 4, 4, '2019-07-21');
INSERT INTO Views (article_id, author_id, viewer_id, view_date) VALUES (3, 4, 4, '2019-07-21');

-- The same author views their articles on multiple dates and across articles.
INSERT INTO Views (article_id, author_id, viewer_id, view_date) VALUES (2, 7, 7, '2019-08-03');
INSERT INTO Views (article_id, author_id, viewer_id, view_date) VALUES (5, 7, 7, '2019-08-04');

-- IDs are deliberately out of order, including a two-digit ID.
INSERT INTO Views (article_id, author_id, viewer_id, view_date) VALUES (6, 12, 12, '2019-08-05');
INSERT INTO Views (article_id, author_id, viewer_id, view_date) VALUES (7, 2, 2, '2019-08-06');

-- Viewing somebody else's article does not qualify its author.
INSERT INTO Views (article_id, author_id, viewer_id, view_date) VALUES (8, 9, 7, '2019-08-07');
