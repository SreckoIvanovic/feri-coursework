# Database Coursework SQL

SQL coursework archive focused on relational database modeling and MySQL schema design.

The main model is a hair-salon database with employees, customers, services, appointments, invoices, payments, products, suppliers, purchase orders, and supporting lookup tables. Scripts were cleaned for portfolio publication: local user passwords were replaced with placeholders, and duplicate local copies were removed.

## Contents

```text
assignment-02-hair-salon.sql          Database creation, tables, indexes, sample data, users, grants
assignment-03-hair-salon.sql          Extended database script with additional data and queries
workbench-forward-engineering.sql     MySQL Workbench forward-engineering export
```

## Topics

- Relational database design
- Primary and foreign keys
- Indexes
- Lookup tables
- Sample seed data
- MySQL users and grants
- MySQL Workbench forward engineering

## Safety Note

The scripts contain placeholder passwords in `CREATE USER` statements:

```sql
IDENTIFIED BY '<CHANGE_ME>'
```

Replace those placeholders before running the scripts locally.
