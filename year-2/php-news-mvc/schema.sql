CREATE DATABASE IF NOT EXISTS news CHARACTER SET utf8mb4 COLLATE utf8mb4_slovenian_ci;
USE news;

CREATE TABLE IF NOT EXISTS users (
  id int UNSIGNED NOT NULL AUTO_INCREMENT,
  username text CHARACTER SET utf8mb4 COLLATE utf8mb4_slovenian_ci NOT NULL,
  email text CHARACTER SET utf8mb4 COLLATE utf8mb4_slovenian_ci NOT NULL,
  password text CHARACTER SET utf8mb4 COLLATE utf8mb4_slovenian_ci NOT NULL,
  PRIMARY KEY (id)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_slovenian_ci;

CREATE TABLE IF NOT EXISTS articles (
  id int UNSIGNED NOT NULL AUTO_INCREMENT,
  title text CHARACTER SET utf8mb4 COLLATE utf8mb4_slovenian_ci NOT NULL,
  abstract text CHARACTER SET utf8mb4 COLLATE utf8mb4_slovenian_ci NOT NULL,
  text text CHARACTER SET utf8mb4 COLLATE utf8mb4_slovenian_ci NOT NULL,
  date datetime NOT NULL DEFAULT CURRENT_TIMESTAMP,
  user_id int UNSIGNED NOT NULL DEFAULT '0',
  PRIMARY KEY (id)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_slovenian_ci;
