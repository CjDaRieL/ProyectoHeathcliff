\# 🏚️ The Great Warehouse of Wuthering Heights

\### \*Heathcliff's Ledger\*

&#x20;

!\[C++](https://img.shields.io/badge/C%2B%2B-17-blue?logo=cplusplus)

!\[Interface](https://img.shields.io/badge/interface-console-lightgrey)

!\[Persistence](https://img.shields.io/badge/data-memory%20only-orange)

&#x20;

> \*"Revenge can wait. Outstanding accounts, never."\*

&#x20;

A basic business management system for the console, written in C++.

It lets you manage products, inventory, purchases, sales, cash and reports.

&#x20;

\[🇪🇸 Español](README.md) · 🇬🇧 English

&#x20;

\---

&#x20;

\## 📖 Background

&#x20;

Heathcliff has just inherited a fortune, properties and warehouses. His revenge

needs funding, and for that he needs to know how much he has, how much he owes

and what is actually selling. This system is his ledger.

&#x20;

Final project for Programming I. Constraints of the assignment: console only,

no databases, no graphical interface and no data persistence.

&#x20;

\---

&#x20;

\## ✨ Implemented features

&#x20;

| Module | What it does | Requirements |

|---|---|---|

| \*\*Products\*\* | Register, list, search (by id / name), edit, delete and filter (by category / price) | RF-05 to RF-11 |

| \*\*Inventory\*\* | Stock in and out, current stock, low-stock alert, inventory value, most and least abundant product, movement history | RF-12 to RF-18 |

| \*\*Purchases and suppliers\*\* | Register suppliers, purchases with several products, listing and details | RF-19 to RF-24 |

| \*\*Sales and customers\*\* | Register customers, sales with several products, stock validation, listing, cancellation | RF-25 to RF-31 |

| \*\*Finance\*\* | Manual income and expenses, balance, cash on hand, amount checks | RF-32 to RF-36 |

| \*\*Reports\*\* | General summary, average prices and sales, best-selling product, sales per product, ranking, inventory statistics and profitability report | RF-37 to RF-44 |

| \*\*Validation\*\* | Safe reading of integers, decimals, text and yes/no confirmations | RF-45 to RF-48 |

| \*\*Main menu\*\* | Navigation between modules and safe exit | RF-01 to RF-04 |

&#x20;

\*\*Consistency (RF-49):\*\* every sale or purchase first validates everything

(product, stock, cash) without changing any data, and only after the user

confirms does it update inventory and cash.

&#x20;

\---

&#x20;

\## 🛠️ Requirements

&#x20;

\- A C++ compiler with C++17 support (`g++`)

\- A terminal (PowerShell, CMD, Git Bash or similar)

\---

&#x20;

\## ▶️ Build and run

&#x20;

From the root of the repository:

&#x20;

\*\*1. Build\*\*

```

g++ -std=c++17 src/\*.cpp -o heathcliff

```

&#x20;

\*\*2. Run\*\*

&#x20;

On Windows (PowerShell or CMD):

```

.\\heathcliff.exe

```

&#x20;

On Linux or macOS:

```

./heathcliff

```

&#x20;

On startup the program asks whether to load the \*\*test data\*\* (14 products,

3 suppliers, 4 customers and 5000 in starting cash). Answer `no` to start with

an empty system.

&#x20;

> The program interface (menus and messages) is in Spanish.

&#x20;

\---

&#x20;

\## 📁 Project structure

&#x20;

```

ProyectoHeathcliff/

├── README.md

├── README\_EN.md

└── src/

&#x20;   ├── main.cpp

&#x20;   ├── menu.cpp / menu.h

&#x20;   ├── modelos.h / modelos.cpp

&#x20;   ├── validaciones.cpp / validaciones.h

&#x20;   ├── productos.cpp / productos.h

&#x20;   ├── inventario.cpp / inventario.h

&#x20;   ├── compras.cpp / compras.h

&#x20;   ├── ventas.cpp / ventas.h

&#x20;   ├── finanzas.cpp / finanzas.h

&#x20;   ├── reportes.cpp / reportes.h

&#x20;   └── datos\_prueba.cpp / datos\_prueba.h

```

&#x20;

File names are in Spanish (`modelos` = models, `productos` = products,

`compras` = purchases, `ventas` = sales, `finanzas` = finance, `reportes` =

reports, `datos\_prueba` = test data).

&#x20;

`modelos.cpp` and `datos\_prueba` were not in the structure suggested by the

assignment. They were added to define the global variables only once and to

load the demonstration data.

&#x20;

\---

&#x20;

\## 🧩 Modules and main functions

&#x20;

\### Shared data: `modelos.h` / `modelos.cpp`

Defines the structures (`Producto`, `Proveedor`, `Cliente`, `Movimiento`,

`Linea`, `Compra`, `Venta`, `Transaccion`) and declares the global vectors

that hold all the information. Design decisions:

&#x20;

\- Entities reference each other \*\*by id\*\*, not by position in the vector.

\- Deletion is \*\*logical\*\*: an `activo` / `activa` field marks whether a record

&#x20; is deleted or cancelled, so the history is preserved.

\- Purchase and sale lines store the \*\*price at the time\*\* of the operation, so

&#x20; changing a price later does not alter past records.

\- Totals are \*\*not stored\*\*: they are computed by adding up the lines.

\- Money is handled as `double`.

\### `validaciones` (validation)

Functions that ask for a value on the console and repeat until it is valid:

`validar\_numero\_en\_rango`, `validar\_numero\_entero\_positivo`,

`validar\_decimal\_positivo` (uses a dot as the decimal separator),

`validar\_texto\_no\_vacio` and `confirmacion` (accepts si/s/y/yes and no/n).

&#x20;

\### `productos` (products)

`buscar\_producto\_por\_id` is the central function: it returns the index of the

active product, or -1. All other modules use it instead of looping over the

vector themselves, so the filter for deleted items lives in a single place.

&#x20;

\### `inventario` (inventory)

`registrar\_entrada` and `registrar\_salida` are the only functions that change

stock (apart from the initial stock when registering a product). Purchases and

sales use them, and they never ask for keyboard input.

&#x20;

\### `finanzas` (finance)

Every money movement is stored as a transaction. The balance and the cash on

hand are \*\*computed\*\* by adding up the active transactions; they are not

stored. `registrar\_gasto` rejects any expense that would leave the cash

negative.

&#x20;

\### `compras` and `ventas` (purchases and sales)

Each operation runs in two phases: first everything is requested and validated

on a local copy, and only after confirmation are inventory and cash modified.

`anular\_venta` restores stock and cancels the cash income, but it is blocked if

a product in the sale has been deleted or if the cash is no longer enough to

refund the money.

&#x20;

\### `reportes` (reports)

It only \*\*reads\*\* data and never modifies anything. An internal helper,

`acumular\_ventas`, goes through the active sales and computes, per product, the

units sold, the revenue generated and the cost of the goods sold; almost every

report relies on it.

&#x20;

\- \*\*Cancelled sales do not count\*\* in any statistic.

\- A deleted product that had sales still appears in the reports, marked

&#x20; `(eliminado)` (deleted).

\- When there is no data (no sales, no products), each report says so instead of

&#x20; printing empty values.

\- For the best-selling product, all products tied at the maximum are shown.

\- The ranking is sorted by units sold, with revenue as the tie-breaker.

\- \*\*Profitability criterion (RF-44):\*\* estimated profit = revenue from active

&#x20; sales − purchase cost of the units sold, using the price and cost each

&#x20; product had at the time of the sale. Other expenses (stock purchases,

&#x20; salaries, etc.) are not subtracted.

\### `menu`

Main menu with seven areas (products, inventory, purchases, sales, finance,

reports and administration) and one submenu for each. Option `0` always goes

back to the previous menu.

&#x20;

\---

&#x20;

\## 🖥️ Usage example

&#x20;

Registering a sale with two products (with the test data loaded). The console

text is in Spanish:

&#x20;

```

Opcion: 1

La venta es para un cliente registrado? (si/no): si

Id del cliente: 1

Id del producto a vender: 2

Cantidad: 3

Agregar otro producto? (si/no): si

Id del producto a vender: 4

Cantidad: 2

Agregar otro producto? (si/no): no

\--- Resumen de la venta ---

Oveja | 3 x 80.00 = 240.00

Saco de trigo | 2 x 15.00 = 30.00

Total: 270.00

Confirmar la venta? (si/no): si

Venta registrada correctamente

```

&#x20;

The system prevents selling more units than are available ("No hay suficiente

stock. Disponible: 4" means "Not enough stock. Available: 4"):

&#x20;

```

Id del producto a vender: 1

Cantidad: 100

No hay suficiente stock. Disponible: 4

```

&#x20;

Reports after also registering a sale of 1 draught horse:

&#x20;

```

\--- RANKING DE PRODUCTOS (por unidades vendidas) ---

1\. Oveja | 3 unidades | Importe: 240.00

2\. Saco de trigo | 2 unidades | Importe: 30.00

3\. Caballo de tiro | 1 unidades | Importe: 650.00

&#x20;

\--- INFORME DE RENTABILIDAD ---

Ingresos por ventas: 920.00

Costo de lo vendido: 551.00

Ganancia estimada: 369.00

Margen: 40.11%

Criterio: ganancia = ingresos de las ventas activas - costo de compra de las unidades vendidas.

Se usa el precio y el costo q tenia cada producto en el momento de la venta.

Las ventas anuladas no cuentan y no se restan otros gastos (sueldos, compras de stock, etc.).

```

&#x20;

\---

&#x20;

\## ⚠️ Known limitations

&#x20;

\- Data lives only in memory: there is no persistence of any kind.

\- Search by name is exact (case-insensitive, but there is no partial matching).

\- The product ranking is by units sold only (there is no revenue-based variant).

\- The profitability report does not subtract expenses other than the cost of the products sold.

\- Registering a product with initial stock does not create an entry in the movement history.

\- Editing a product asks again for all the editable fields.

\- A deleted product, supplier or customer id cannot be reused.

\- Purchases cannot be cancelled (only sales can).

\- There is no menu option to delete suppliers or customers.

\- If standard input is closed (for example with Ctrl+Z), the input functions repeat their prompt in an endless loop.

\- Decimals must be typed with a dot; a comma is rejected.

\- Some helper functions are duplicated across modules (for example, the lowercase conversion).

\---

&#x20;

\## 👥 Team

&#x20;

| Member | Main responsibility |

|---|---|

| Carlos Dariel Cruz Peñate | Base, integration, menu |

| Andriel Cabrera Marino | Products |

| Angel Suárez Maqueira | Inventory |

| Dariel García Montano | Purchases and finance |

| Maikel Ernesto Serrano Moreno | Sales |

| Oriel Rodríguez Laza | Reports and documentation |

&#x20;

\---

&#x20;

\## 🤖 Use of AI tools

&#x20;

\*\*Claude (Anthropic)\*\* was used as support during development for:

&#x20;

\- \*\*Work organization:\*\* splitting the modules among team members and deciding the integration order.

\- \*\*Creative side:\*\* the story setting, the sample product catalog and the test data.

\- \*\*Learning new C++ concepts:\*\* header files, `extern`, include guards, building several source files together, `stoi`/`stod` and exceptions.

\- \*\*Git and GitHub:\*\* team workflow (`pull --rebase`, `stash`, conflict resolution).

&#x20;

\---

&#x20;

\## 💾 Data notice

&#x20;

All information is kept \*\*in memory only\*\* while the program runs. When the

program is closed, the data is lost.

&#x20;

