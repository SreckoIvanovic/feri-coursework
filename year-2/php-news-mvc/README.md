# PHP News MVC Coursework

Small PHP/MySQL coursework project that implements a simple MVC-style news application.

The app includes article listing, article detail pages, article creation/editing, user registration/login, profile editing, and password changes. The original local database dump was cleaned for portfolio publication, so this repository includes only the schema and no personal seed data.

## Features

- Lightweight MVC-style folder structure
- Article CRUD flow
- User registration and login
- Password hashing and password change flow
- MySQL persistence through `mysqli`
- Simple routed front controller

## Project Structure

```text
controllers/      Request handlers
models/           Database models
views/            PHP templates
connection.php    Database connection helper
index.php         Front controller
routes.php        Route definitions
schema.sql        Database schema without personal seed data
```

## Configuration

Database configuration can be provided through environment variables:

| Variable | Default |
| --- | --- |
| `DB_HOST` | `localhost` |
| `DB_USER` | `root` |
| `DB_PASSWORD` | empty |
| `DB_NAME` | `news` |

## Setup

1. Create the database schema:

```bash
mysql -u root -p < schema.sql
```

2. Serve the project through a local PHP environment such as Laragon, XAMPP, or Apache/PHP.

## Notes

This project was built as university coursework and cleaned up for portfolio presentation.
