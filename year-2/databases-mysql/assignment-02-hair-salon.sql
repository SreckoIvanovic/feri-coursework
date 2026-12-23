-- Brisanje stare baze ako postoji
DROP DATABASE IF EXISTS frizerski_salon_SreckoIvanovic;

-- Ustvarjanje baze
CREATE DATABASE frizerski_salon_SreckoIvanovic;
USE frizerski_salon_SreckoIvanovic;

-- Uporabniki in pravice

-- Brisanje starih uporabnikov (ako postoje)
DROP USER IF EXISTS 'srecko'@'%';
DROP USER IF EXISTS 'readonly'@'%';

-- a) uporabnik s mojim imenom, pravice samo na mojoj bazi
CREATE USER 'srecko'@'%' IDENTIFIED BY '<CHANGE_ME>';
GRANT SELECT, INSERT, UPDATE, DELETE ON frizerski_salon_SreckoIvanovic.* TO 'srecko'@'%';

-- b) readonly uporabnik, read-only na vseh bazah
CREATE USER 'readonly'@'%' IDENTIFIED BY '<CHANGE_ME>';
GRANT SELECT ON *.* TO 'readonly'@'%';

FLUSH PRIVILEGES;

-- Izbira baze
USE frizerski_salon_SreckoIvanovic;

-- Brisanje tabel da se skripta moze vise puta pokrenuti

DROP TABLE IF EXISTS PurchaseOrderItem;
DROP TABLE IF EXISTS PurchaseOrder;
DROP TABLE IF EXISTS Payment;
DROP TABLE IF EXISTS InvoiceItem;
DROP TABLE IF EXISTS Invoice;
DROP TABLE IF EXISTS Appointment;
DROP TABLE IF EXISTS EmployeeEducation;
DROP TABLE IF EXISTS EmployeeLeave;
DROP TABLE IF EXISTS ServicePrice;
DROP TABLE IF EXISTS Product;
DROP TABLE IF EXISTS Supplier;

DROP TABLE IF EXISTS PaymentMethod;
DROP TABLE IF EXISTS AppointmentStatus;
DROP TABLE IF EXISTS Service;
DROP TABLE IF EXISTS ServiceType;
DROP TABLE IF EXISTS ProductCategory;
DROP TABLE IF EXISTS Customer;
DROP TABLE IF EXISTS CustomerLevel;
DROP TABLE IF EXISTS LeaveType;
DROP TABLE IF EXISTS Employee;
DROP TABLE IF EXISTS EmployeeRole;

-- Ustvarjanje tabel

CREATE TABLE IF NOT EXISTS EmployeeRole (
  employee_role_id INT NOT NULL AUTO_INCREMENT,
  name VARCHAR(45) NOT NULL,
  PRIMARY KEY (employee_role_id)
) ENGINE = InnoDB;

CREATE TABLE IF NOT EXISTS Employee (
  employee_id INT NOT NULL AUTO_INCREMENT,
  first_name VARCHAR(45) NOT NULL,
  last_name VARCHAR(45) NOT NULL,
  email VARCHAR(100) NULL,
  phone VARCHAR(45) NULL,
  hire_date DATE NOT NULL,
  active TINYINT NOT NULL,
  TK_employee_role INT NOT NULL,
  PRIMARY KEY (employee_id)
) ENGINE = InnoDB;
CREATE INDEX TK_employee_role_idx ON Employee (TK_employee_role ASC);

CREATE TABLE IF NOT EXISTS LeaveType (
  leave_type_id INT NOT NULL AUTO_INCREMENT,
  name VARCHAR(45) NOT NULL,
  PRIMARY KEY (leave_type_id)
) ENGINE = InnoDB;

CREATE TABLE IF NOT EXISTS EmployeeLeave (
  employee_leave_id INT NOT NULL AUTO_INCREMENT,
  TK_employee INT NOT NULL,
  TK_leave_type INT NOT NULL,
  date_from DATE NOT NULL,
  date_to DATE NOT NULL,
  TK_approved_by INT NULL,
  PRIMARY KEY (employee_leave_id)
) ENGINE = InnoDB;
CREATE INDEX TK_employee_idx ON EmployeeLeave (TK_employee ASC);
CREATE INDEX TK_leave_type_idx ON EmployeeLeave (TK_leave_type ASC);
CREATE INDEX TK_approved_by_idx ON EmployeeLeave (TK_approved_by ASC);

CREATE TABLE IF NOT EXISTS CustomerLevel (
  customer_level_id INT NOT NULL AUTO_INCREMENT,
  name VARCHAR(45) NOT NULL,
  PRIMARY KEY (customer_level_id)
) ENGINE = InnoDB;

CREATE TABLE IF NOT EXISTS Customer (
  customer_id INT NOT NULL AUTO_INCREMENT,
  first_name VARCHAR(50) NOT NULL,
  last_name VARCHAR(50) NOT NULL,
  phone VARCHAR(45) NULL,
  email VARCHAR(45) NULL,
  TK_customer_level INT NOT NULL,
  PRIMARY KEY (customer_id)
) ENGINE = InnoDB;
CREATE INDEX TK_customer_level_idx ON Customer (TK_customer_level ASC);

CREATE TABLE IF NOT EXISTS ServiceType (
  service_type_id INT NOT NULL AUTO_INCREMENT,
  name VARCHAR(50) NOT NULL,
  PRIMARY KEY (service_type_id)
) ENGINE = InnoDB;

CREATE TABLE IF NOT EXISTS Service (
  service_id INT NOT NULL AUTO_INCREMENT,
  TK_service_type INT NOT NULL,
  name VARCHAR(100) NOT NULL,
  description VARCHAR(255) NULL,
  duration_min SMALLINT NOT NULL,
  PRIMARY KEY (service_id)
) ENGINE = InnoDB;
CREATE INDEX TK_service_type_idx ON Service (TK_service_type ASC);

CREATE TABLE IF NOT EXISTS ServicePrice (
  service_price_id INT NOT NULL AUTO_INCREMENT,
  TK_service INT NOT NULL,
  price DECIMAL(10,2) NOT NULL,
  valid_from DATE NOT NULL,
  valid_to DATE NULL,
  PRIMARY KEY (service_price_id)
) ENGINE = InnoDB;
CREATE INDEX TK_service_idx ON ServicePrice (TK_service ASC);

CREATE TABLE IF NOT EXISTS AppointmentStatus (
  appointment_status_id INT NOT NULL AUTO_INCREMENT,
  name VARCHAR(45) NOT NULL,
  PRIMARY KEY (appointment_status_id)
) ENGINE = InnoDB;

CREATE TABLE IF NOT EXISTS Appointment (
  appointment_id INT NOT NULL AUTO_INCREMENT,
  TK_customer INT NOT NULL,
  TK_employee INT NOT NULL,
  TK_service INT NOT NULL,
  start_time DATETIME NOT NULL,
  end_time DATETIME NOT NULL,
  TK_appointment_status INT NOT NULL,
  PRIMARY KEY (appointment_id)
) ENGINE = InnoDB;
CREATE INDEX TK_customer_idx ON Appointment (TK_customer ASC);
CREATE INDEX TK_employee_idx ON Appointment (TK_employee ASC);
CREATE INDEX TK_service_idx ON Appointment (TK_service ASC);
CREATE INDEX TK_appointment_status_idx ON Appointment (TK_appointment_status ASC);

CREATE TABLE IF NOT EXISTS Invoice (
  invoice_id INT NOT NULL AUTO_INCREMENT,
  TK_customer INT NOT NULL,
  invoice_date DATE NOT NULL,
  TK_issued_by_employee INT NOT NULL,
  note VARCHAR(255) NULL,
  total_amount DECIMAL(10,2) NOT NULL,
  PRIMARY KEY (invoice_id)
) ENGINE = InnoDB;
CREATE INDEX TK_customer_idx ON Invoice (TK_customer ASC);
CREATE INDEX issued_by_employee_idx ON Invoice (TK_issued_by_employee ASC);

CREATE TABLE IF NOT EXISTS ProductCategory (
  product_category_id INT NOT NULL AUTO_INCREMENT,
  name VARCHAR(45) NOT NULL,
  PRIMARY KEY (product_category_id)
) ENGINE = InnoDB;

CREATE TABLE IF NOT EXISTS Product (
  product_id INT NOT NULL AUTO_INCREMENT,
  TK_product_category INT NOT NULL,
  name VARCHAR(45) NOT NULL,
  brand VARCHAR(45) NULL,
  unit VARCHAR(20) NULL,
  PRIMARY KEY (product_id)
) ENGINE = InnoDB;
CREATE INDEX TK_product_category_idx ON Product (TK_product_category ASC);

CREATE TABLE IF NOT EXISTS InvoiceItem (
  invoice_item_id INT NOT NULL AUTO_INCREMENT,
  TK_invoice INT NOT NULL,
  item_type ENUM('SERVICE', 'PRODUCT') NOT NULL,
  TK_service INT NULL,
  TK_product INT NULL,
  quantity DECIMAL(10,2) NOT NULL,
  unit_price DECIMAL(10,2) NOT NULL,
  line_total DECIMAL(10,2) NOT NULL,
  PRIMARY KEY (invoice_item_id)
) ENGINE = InnoDB;
CREATE INDEX TK_invoice_idx ON InvoiceItem (TK_invoice ASC);
CREATE INDEX TK_service_idx ON InvoiceItem (TK_service ASC);
CREATE INDEX TK_product_idx ON InvoiceItem (TK_product ASC);

CREATE TABLE IF NOT EXISTS PaymentMethod (
  payment_method_id INT NOT NULL AUTO_INCREMENT,
  name VARCHAR(45) NOT NULL,
  PRIMARY KEY (payment_method_id)
) ENGINE = InnoDB;

CREATE TABLE IF NOT EXISTS Payment (
  payment_id INT NOT NULL AUTO_INCREMENT,
  TK_invoice INT NOT NULL,
  TK_payment_method INT NOT NULL,
  amount DECIMAL(10,2) NOT NULL,
  paid_at DATETIME NOT NULL,
  PRIMARY KEY (payment_id)
) ENGINE = InnoDB;
CREATE INDEX TK_payment_method_idx ON Payment (TK_payment_method ASC);
CREATE INDEX TK_invoice_payment_idx ON Payment (TK_invoice ASC);

CREATE TABLE IF NOT EXISTS Supplier (
  supplier_id INT NOT NULL AUTO_INCREMENT,
  name VARCHAR(100) NOT NULL,
  phone VARCHAR(20) NULL,
  email VARCHAR(100) NULL,
  PRIMARY KEY (supplier_id)
) ENGINE = InnoDB;

CREATE TABLE IF NOT EXISTS PurchaseOrder (
  purchase_order_id INT NOT NULL AUTO_INCREMENT,
  TK_supplier INT NOT NULL,
  order_date DATE NOT NULL,
  status VARCHAR(20) NOT NULL,
  PRIMARY KEY (purchase_order_id)
) ENGINE = InnoDB;
CREATE INDEX TK_supplier_idx ON PurchaseOrder (TK_supplier ASC);

CREATE TABLE IF NOT EXISTS PurchaseOrderItem (
  purchase_order_item_id INT NOT NULL AUTO_INCREMENT,
  TK_purchase_order INT NOT NULL,
  TK_product INT NOT NULL,
  qty_ordered DECIMAL(10,2) NOT NULL,
  unit_cost DECIMAL(10,2) NOT NULL,
  PRIMARY KEY (purchase_order_item_id)
) ENGINE = InnoDB;
CREATE INDEX TK_purchase_order_idx ON PurchaseOrderItem (TK_purchase_order ASC);
CREATE INDEX TK_product_purchaseorderitem_idx ON PurchaseOrderItem (TK_product ASC);

CREATE TABLE IF NOT EXISTS EmployeeEducation (
  employee_education_id INT NOT NULL AUTO_INCREMENT,
  TK_employee INT NOT NULL,
  title VARCHAR(100) NOT NULL,
  provider VARCHAR(100) NULL,
  hours SMALLINT NULL,
  date_completed DATE NOT NULL,
  PRIMARY KEY (employee_education_id)
) ENGINE = InnoDB;
CREATE INDEX TK_employee_education_idx ON EmployeeEducation (TK_employee ASC);

-- Dodajanje constraint (foreign key) z ALTER TABLE

ALTER TABLE Employee
  ADD CONSTRAINT TK_employee_role
    FOREIGN KEY (TK_employee_role)
    REFERENCES EmployeeRole (employee_role_id)
    ON DELETE RESTRICT ON UPDATE RESTRICT;

ALTER TABLE EmployeeLeave
  ADD CONSTRAINT TK_employee
    FOREIGN KEY (TK_employee)
    REFERENCES Employee (employee_id)
    ON DELETE RESTRICT ON UPDATE RESTRICT,
  ADD CONSTRAINT TK_leave_type
    FOREIGN KEY (TK_leave_type)
    REFERENCES LeaveType (leave_type_id)
    ON DELETE RESTRICT ON UPDATE RESTRICT,
  ADD CONSTRAINT TK_approved_by
    FOREIGN KEY (TK_approved_by)
    REFERENCES Employee (employee_id)
    ON DELETE RESTRICT ON UPDATE RESTRICT;

ALTER TABLE Customer
  ADD CONSTRAINT TK_customer_level
    FOREIGN KEY (TK_customer_level)
    REFERENCES CustomerLevel (customer_level_id)
    ON DELETE RESTRICT ON UPDATE RESTRICT;

ALTER TABLE Service
  ADD CONSTRAINT TK_service_type
    FOREIGN KEY (TK_service_type)
    REFERENCES ServiceType (service_type_id)
    ON DELETE RESTRICT ON UPDATE RESTRICT;

ALTER TABLE ServicePrice
  ADD CONSTRAINT TK_service_serviceprice
    FOREIGN KEY (TK_service)
    REFERENCES Service (service_id)
    ON DELETE RESTRICT ON UPDATE RESTRICT;

ALTER TABLE Appointment
  ADD CONSTRAINT TK_customer_appointment
    FOREIGN KEY (TK_customer)
    REFERENCES Customer (customer_id)
    ON DELETE RESTRICT ON UPDATE RESTRICT,
  ADD CONSTRAINT TK_employee_appointment
    FOREIGN KEY (TK_employee)
    REFERENCES Employee (employee_id)
    ON DELETE RESTRICT ON UPDATE RESTRICT,
  ADD CONSTRAINT TK_service_appointment
    FOREIGN KEY (TK_service)
    REFERENCES Service (service_id)
    ON DELETE RESTRICT ON UPDATE RESTRICT,
  ADD CONSTRAINT TK_appointment_status
    FOREIGN KEY (TK_appointment_status)
    REFERENCES AppointmentStatus (appointment_status_id)
    ON DELETE RESTRICT ON UPDATE RESTRICT;

ALTER TABLE Invoice
  ADD CONSTRAINT TK_customer_invoice
    FOREIGN KEY (TK_customer)
    REFERENCES Customer (customer_id)
    ON DELETE RESTRICT ON UPDATE RESTRICT,
  ADD CONSTRAINT TK_issued_by_employee
    FOREIGN KEY (TK_issued_by_employee)
    REFERENCES Employee (employee_id)
    ON DELETE RESTRICT ON UPDATE RESTRICT;

ALTER TABLE Product
  ADD CONSTRAINT TK_product_category
    FOREIGN KEY (TK_product_category)
    REFERENCES ProductCategory (product_category_id)
    ON DELETE RESTRICT ON UPDATE RESTRICT;

ALTER TABLE InvoiceItem
  ADD CONSTRAINT TK_invoice_invoiceitem
    FOREIGN KEY (TK_invoice)
    REFERENCES Invoice (invoice_id)
    ON DELETE RESTRICT ON UPDATE RESTRICT,
  ADD CONSTRAINT TK_service_invoiceitem
    FOREIGN KEY (TK_service)
    REFERENCES Service (service_id)
    ON DELETE RESTRICT ON UPDATE RESTRICT,
  ADD CONSTRAINT TK_product_invoiceitem
    FOREIGN KEY (TK_product)
    REFERENCES Product (product_id)
    ON DELETE RESTRICT ON UPDATE RESTRICT;

ALTER TABLE Payment
  ADD CONSTRAINT TK_payment_method
    FOREIGN KEY (TK_payment_method)
    REFERENCES PaymentMethod (payment_method_id)
    ON DELETE RESTRICT ON UPDATE RESTRICT,
  ADD CONSTRAINT TK_invoice_payment
    FOREIGN KEY (TK_invoice)
    REFERENCES Invoice (invoice_id)
    ON DELETE RESTRICT ON UPDATE RESTRICT;

ALTER TABLE PurchaseOrder
  ADD CONSTRAINT TK_supplier
    FOREIGN KEY (TK_supplier)
    REFERENCES Supplier (supplier_id)
    ON DELETE RESTRICT ON UPDATE RESTRICT;

ALTER TABLE PurchaseOrderItem
  ADD CONSTRAINT TK_purchase_order
    FOREIGN KEY (TK_purchase_order)
    REFERENCES PurchaseOrder (purchase_order_id)
    ON DELETE RESTRICT ON UPDATE RESTRICT,
  ADD CONSTRAINT TK_product_purchaseorderitem
    FOREIGN KEY (TK_product)
    REFERENCES Product (product_id)
    ON DELETE RESTRICT ON UPDATE RESTRICT;

ALTER TABLE EmployeeEducation
  ADD CONSTRAINT TK_employee_education
    FOREIGN KEY (TK_employee)
    REFERENCES Employee (employee_id)
    ON DELETE RESTRICT ON UPDATE RESTRICT;

-- Vstavljanje podatkov

-- Tabele brez tujih kljuÄev

INSERT INTO EmployeeRole (name) VALUES
  ('Junior stylist'),
  ('Senior stylist'),
  ('Receptionist'),
  ('Salon manager'),
  ('Trainee');

INSERT INTO LeaveType (name) VALUES
  ('Annual leave'),
  ('Sick leave'),
  ('Unpaid leave'),
  ('Maternity leave'),
  ('Training leave');

INSERT INTO CustomerLevel (name) VALUES
  ('Regular'),
  ('Silver'),
  ('Gold'),
  ('VIP'),
  ('Student');

INSERT INTO ServiceType (name) VALUES
  ('Haircut'),
  ('Coloring'),
  ('Styling'),
  ('Treatment'),
  ('Other');

INSERT INTO AppointmentStatus (name) VALUES
  ('Scheduled'),
  ('Completed'),
  ('Cancelled'),
  ('No-show'),
  ('Rescheduled');

INSERT INTO ProductCategory (name) VALUES
  ('Shampoo'),
  ('Conditioner'),
  ('Hair color'),
  ('Styling product'),
  ('Treatment product');

INSERT INTO PaymentMethod (name) VALUES
  ('Cash'),
  ('Card'),
  ('Bank transfer'),
  ('Gift card'),
  ('Mobile payment');

INSERT INTO Supplier (name, phone, email) VALUES
  ('Beauty Supplies d.o.o.', '041111111', 'info@beautysupplies.si'),
  ('HairPro Trade',        '042222222', 'sales@hairpro.si'),
  ('ColorMagic d.o.o.',    '043333333', 'info@colormagic.si'),
  ('Style&Care',           '044444444', 'contact@stylecare.si'),
  ('CosmoImport',          '045555555', 'office@cosmoimport.si');

-- Tabele s TK

-- Employee (FK: EmployeeRole)
INSERT INTO Employee (
  first_name, last_name, email, phone, hire_date, active, TK_employee_role
) VALUES
  ('Ana',     'Novak',   'ana.novak@salon.si',   '051111111', '2023-01-10', 1, 1),
  ('Maja',    'Horvat',  'maja.horvat@salon.si', '051111112', '2022-05-15', 1, 2),
  ('Nika',    'Kovac',   'nika.kovac@salon.si',  '051111113', '2024-03-01', 1, 1),
  ('Luka',    'Bizjak',  'luka.bizjak@salon.si', '051111114', '2021-09-20', 1, 4),
  ('Tim',     'Zupan',   'tim.zupan@salon.si',   '051111115', '2023-07-05', 1, 3),
  ('Eva',     'Kranjc',  'eva.kranjc@salon.si',  '051111116', '2020-11-11', 1, 2),
  ('Sara',    'Vidmar',  'sara.vidmar@salon.si', '051111117', '2024-02-18', 1, 5),
  ('Jan',     'Petek',   'jan.petek@salon.si',   '051111118', '2019-06-30', 1, 2),
  ('Neja',    'Rozman',  'neja.rozman@salon.si', '051111119', '2022-10-10', 1, 1),
  ('Miha',    'Kralj',   'miha.kralj@salon.si',  '051111120', '2021-01-25', 0, 3);

-- Customer (FK: CustomerLevel)
INSERT INTO Customer (
  first_name, last_name, phone, email, TK_customer_level
) VALUES
  ('Tina',   'Oblak',  '070111111', 'tina.oblak@mail.com',   1),
  ('Marko',  'Kovac',  '070111112', 'marko.kovac@mail.com',  2),
  ('Petra',  'Zajc',   '070111113', 'petra.zajc@mail.com',   3),
  ('Jure',   'Erjavec','070111114', 'jure.erjavec@mail.com', 1),
  ('Mina',   'Logar',  '070111115', 'mina.logar@mail.com',   4),
  ('David',  'Vrhovnik','070111116','david.vrhovnik@mail.com',2),
  ('Ana',    'Lah',    '070111117', 'ana.lah@mail.com',      5),
  ('Martin', 'Pirc',   '070111118', 'martin.pirc@mail.com',  3),
  ('Katja',  'Kotnik', '070111119', 'katja.kotnik@mail.com', 1),
  ('Rok',    'Zupan',  '070111120', 'rok.zupan@mail.com',    4);

-- Service (FK: ServiceType)
INSERT INTO Service (
  TK_service_type, name, description, duration_min
) VALUES
  (1, 'Basic haircut',      'Short haircut for men or women',     30),
  (1, 'Advanced haircut',   'Complex haircut and styling',        45),
  (2, 'Full hair coloring', 'Full-head hair dye',                 90),
  (2, 'Highlights',         'Partial highlights',                 80),
  (3, 'Blow dry',           'Styling with blow dryer',            30),
  (3, 'Curls styling',      'Styling with curls',                 45),
  (4, 'Hair treatment',     'Nourishing hair treatment',          40),
  (4, 'Keratin treatment',  'Smoothing keratin treatment',       120),
  (5, 'Updo',               'Special occasion updo',              60),
  (5, 'Consultation',       'Consultation and hair analysis',     20);

-- Product (FK: ProductCategory)
INSERT INTO Product (
  TK_product_category, name, brand, unit
) VALUES
  (1, 'Moisturizing shampoo',  'Loreluxe',    'bottle'),
  (1, 'Color-safe shampoo',    'ColorPro',    'bottle'),
  (2, 'Repair conditioner',    'HairFix',     'bottle'),
  (3, 'Permanent hair color',  'ColorMagic',  'tube'),
  (3, 'Ammonia-free color',    'SoftColor',   'tube'),
  (4, 'Strong hold hairspray', 'StyleLock',   'spray'),
  (4, 'Hair mousse',           'VolumePlus',  'bottle'),
  (5, 'Argan oil treatment',   'ArganCare',   'bottle'),
  (5, 'Keratin mask',          'KeratinPro',  'jar'),
  (5, 'Scalp serum',           'DermaScalp',  'bottle');

-- PurchaseOrder (FK: Supplier)
INSERT INTO PurchaseOrder (TK_supplier, order_date, status) VALUES
  (1, '2025-01-05', 'ordered'),
  (2, '2025-01-10', 'received'),
  (3, '2025-01-15', 'received'),
  (4, '2025-02-01', 'ordered'),
  (5, '2025-02-10', 'received'),
  (1, '2025-02-20', 'ordered'),
  (2, '2025-03-01', 'received'),
  (3, '2025-03-05', 'ordered'),
  (4, '2025-03-12', 'received'),
  (5, '2025-03-20', 'ordered');

-- EmployeeEducation (FK: Employee)
INSERT INTO EmployeeEducation (
  TK_employee, title, provider, hours, date_completed
) VALUES
  (1, 'Advanced cutting',         'Hair Academy',       16, '2023-06-01'),
  (2, 'Color techniques',         'ColorPro Training',  12, '2022-11-15'),
  (3, 'Customer service',         'Service Institute',   8, '2024-04-10'),
  (4, 'Salon management',         'Salon School',       20, '2021-12-01'),
  (5, 'Reception skills',         'Biz Academy',         6, '2023-09-05'),
  (6, 'Balayage workshop',        'ColorMagic',         10, '2022-03-20'),
  (7, 'Updo masterclass',         'StylePro',           12, '2024-05-02'),
  (8, 'Hair health seminar',      'Hair Health Assoc.',  4, '2020-10-10'),
  (9, 'Keratin treatments',       'KeratinPro',         10, '2023-08-22'),
  (10,'Communication training',   'SoftSkills Center',   8, '2021-02-18');

-- EmployeeLeave (FK: Employee, LeaveType, TK_approved_by: Employee)
INSERT INTO EmployeeLeave (
  TK_employee, TK_leave_type, date_from, date_to, TK_approved_by
) VALUES
  (1, 1, '2024-07-01', '2024-07-07', 4),
  (2, 2, '2024-03-10', '2024-03-12', 4),
  (3, 1, '2024-08-15', '2024-08-20', 4),
  (4, 3, '2024-05-01', '2024-05-03', NULL),
  (5, 2, '2024-02-01', '2024-02-02', 4),
  (6, 1, '2024-09-10', '2024-09-15', 4),
  (7, 5, '2024-10-05', '2024-10-06', 4),
  (8, 1, '2024-11-01', '2024-11-05', 4),
  (9, 4, '2024-12-01', '2024-12-10', 4),
  (10,3, '2024-01-20', '2024-01-22', 4);

-- ServicePrice (FK: Service)
INSERT INTO ServicePrice (TK_service, price, valid_from, valid_to) VALUES
  (1, 20.00, '2024-01-01', NULL),
  (2, 28.00, '2024-01-01', NULL),
  (3, 45.00, '2024-01-01', NULL),
  (4, 55.00, '2024-01-01', NULL),
  (5, 18.00, '2024-01-01', NULL),
  (6, 25.00, '2024-01-01', NULL),
  (7, 30.00, '2024-01-01', NULL),
  (8,120.00, '2024-01-01', NULL),
  (9, 40.00, '2024-01-01', NULL),
  (10,15.00, '2024-01-01', NULL);

-- Appointment (FK: Customer, Employee, Service, AppointmentStatus)
INSERT INTO Appointment (
  TK_customer, TK_employee, TK_service, start_time, end_time, TK_appointment_status
) VALUES
  (1, 1, 1,  '2025-01-05 10:00:00', '2025-01-05 10:30:00', 2),
  (2, 2, 3,  '2025-01-05 11:00:00', '2025-01-05 12:30:00', 2),
  (3, 3, 5,  '2025-01-06 09:00:00', '2025-01-06 09:30:00', 1),
  (4, 4, 2,  '2025-01-06 10:00:00', '2025-01-06 10:45:00', 1),
  (5, 5, 7,  '2025-01-07 14:00:00', '2025-01-07 14:40:00', 2),
  (6, 6, 4,  '2025-01-07 15:00:00', '2025-01-07 16:20:00', 3),
  (7, 7, 9,  '2025-01-08 13:00:00', '2025-01-08 14:00:00', 2),
  (8, 8, 6,  '2025-01-08 15:00:00', '2025-01-08 15:45:00', 4),
  (9, 9, 8,  '2025-01-09 10:00:00', '2025-01-09 12:00:00', 1),
  (10,10,10, '2025-01-09 12:30:00', '2025-01-09 12:50:00', 2);

-- Invoice (FK: Customer, Employee)
INSERT INTO Invoice (
  TK_customer, invoice_date, TK_issued_by_employee, note, total_amount
) VALUES
  (1,  '2025-01-05', 4, 'Haircut and styling',          38.00),
  (2,  '2025-01-05', 4, 'Color and treatment',          95.00),
  (3,  '2025-01-06', 4, 'Blow dry',                     18.00),
  (4,  '2025-01-06', 4, 'Advanced haircut',             28.00),
  (5,  '2025-01-07', 4, 'Treatment and products',       70.00),
  (6,  '2025-01-07', 4, 'Color correction',             55.00),
  (7,  '2025-01-08', 4, 'Updo and styling',             60.00),
  (8,  '2025-01-08', 4, 'Consultation and products',    45.00),
  (9,  '2025-01-09', 4, 'Keratin + products',          150.00),
  (10, '2025-01-09', 4, 'Student haircut discount',     15.00);

-- InvoiceItem (FK: Invoice, Service, Product)
INSERT INTO InvoiceItem (
  TK_invoice, item_type, TK_service, TK_product, quantity, unit_price, line_total
) VALUES
  (1, 'SERVICE', 1,  NULL, 1.00, 20.00, 20.00),
  (1, 'SERVICE', 5,  NULL, 1.00, 18.00, 18.00),
  (2, 'SERVICE', 3,  NULL, 1.00, 45.00, 45.00),
  (2, 'SERVICE', 7,  NULL, 1.00, 30.00, 30.00),
  (3, 'SERVICE', 5,  NULL, 1.00, 18.00, 18.00),

  (4, 'PRODUCT', NULL, 1, 1.00, 10.00, 10.00),
  (5, 'PRODUCT', NULL, 8, 1.00, 25.00, 25.00),
  (6, 'PRODUCT', NULL, 4, 2.00, 12.50, 25.00),
  (7, 'PRODUCT', NULL, 6, 1.00, 15.00, 15.00),
  (9, 'PRODUCT', NULL, 9, 2.00, 15.00, 30.00);

-- Payment (FK: Invoice, PaymentMethod)
INSERT INTO Payment (
  TK_invoice, TK_payment_method, amount, paid_at
) VALUES
  (1, 1, 38.00,  '2025-01-05 10:35:00'),
  (2, 2, 95.00,  '2025-01-05 12:40:00'),
  (3, 1, 18.00,  '2025-01-06 09:40:00'),
  (4, 1, 28.00,  '2025-01-06 10:50:00'),
  (5, 3, 70.00,  '2025-01-07 14:50:00'),
  (6, 2, 55.00,  '2025-01-07 16:30:00'),
  (7, 1, 60.00,  '2025-01-08 14:10:00'),
  (8, 4, 45.00,  '2025-01-08 16:10:00'),
  (9, 2,150.00,  '2025-01-09 12:10:00'),
  (10,5, 15.00,  '2025-01-09 13:00:00');

-- PurchaseOrderItem (FK -> PurchaseOrder, Product)
INSERT INTO PurchaseOrderItem (
  TK_purchase_order, TK_product, qty_ordered, unit_cost
) VALUES
  (1, 1, 20.00, 6.50),
  (1, 2, 15.00, 7.00),
  (2, 3, 10.00, 8.00),
  (3, 4, 30.00, 4.50),
  (4, 5, 25.00, 5.50),
  (5, 6, 12.00, 6.00),
  (6, 7, 18.00, 4.00),
  (7, 8, 10.00, 9.00),
  (8, 9, 16.00, 7.50),
  (9, 10,12.00, 8.50);

-- Preverjanje izpisa

SELECT * FROM EmployeeRole;
SELECT * FROM Employee;
SELECT * FROM LeaveType;
SELECT * FROM EmployeeLeave;
SELECT * FROM CustomerLevel;
SELECT * FROM Customer;
SELECT * FROM ServiceType;
SELECT * FROM Service;
SELECT * FROM ServicePrice;
SELECT * FROM AppointmentStatus;
SELECT * FROM Appointment;
SELECT * FROM Invoice;
SELECT * FROM ProductCategory;
SELECT * FROM Product;
SELECT * FROM InvoiceItem;
SELECT * FROM PaymentMethod;
SELECT * FROM Payment;
SELECT * FROM Supplier;
SELECT * FROM PurchaseOrder;
SELECT * FROM PurchaseOrderItem;
SELECT * FROM EmployeeEducation;
