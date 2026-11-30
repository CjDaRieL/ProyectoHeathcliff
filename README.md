# 🏚️ El Gran Almacén de Cumbres Borrascosas
### *El Libro Mayor de Heathcliff*

![C++](https://img.shields.io/badge/C%2B%2B-17-blue?logo=cplusplus)
![Interfaz](https://img.shields.io/badge/interfaz-consola-lightgrey)
![Persistencia](https://img.shields.io/badge/datos-solo%20en%20memoria-orange)

> *«La venganza puede esperar. Las cuentas pendientes, jamás.»*

Sistema de gestión empresarial básico en consola, escrito en C++.
Permite administrar productos, inventario, compras, ventas, caja y reportes.

🇪🇸 Español · [🇬🇧 English](README_EN.md)

---

## 📖 Contexto

Heathcliff acaba de heredar una fortuna, propiedades y almacenes. Su venganza
necesita financiación, y para eso necesita saber cuánto tiene, cuánto debe y
qué se está vendiendo. Este sistema es su libro mayor.

Proyecto final de Programación I. Restricciones del encargo: solo consola,
sin bases de datos, sin interfaz gráfica y sin persistencia de información.

---

## ✨ Funcionalidades implementadas

| Módulo | Qué permite | Requisitos |
|---|---|---|
| **Productos** | Registrar, listar, buscar (id / nombre), modificar, eliminar y filtrar (categoría / precio) | RF-05 a RF-11 |
| **Inventario** | Entradas y salidas, existencias, bajo stock, valor del inventario, más y menos abundante, historial | RF-12 a RF-18 |
| **Compras y proveedores** | Registrar proveedores, compras con varios productos, consulta y detalle | RF-19 a RF-24 |
| **Ventas y clientes** | Registrar clientes, ventas con varios productos, validación de stock, consulta, anulación | RF-25 a RF-31 |
| **Finanzas** | Ingresos y gastos manuales, balance, caja, control de importes | RF-32 a RF-36 |
| **Validaciones** | Lectura segura de enteros, decimales, textos y confirmaciones | RF-45 a RF-48 |
| **Menú principal** | Navegación por módulos y salida segura | RF-01 a RF-04 |
| **Reportes** | 🚧 En desarrollo | RF-37 a RF-44 |

**Consistencia (RF-49):** toda venta o compra valida primero todo (producto,
stock, caja) sin modificar nada, y solo después de confirmarse actualiza el
inventario y la caja.

---

## 🛠️ Requisitos

- Compilador de C++ con soporte C++17 (`g++`)
- Una terminal (PowerShell, CMD, Git Bash o similar)

---

## ▶️ Compilación y ejecución

Desde la raíz del repositorio:

**1. Compilar**
```
g++ -std=c++17 src/*.cpp -o heathcliff
```

**2. Ejecutar**

En Windows (PowerShell o CMD):
```
.\heathcliff.exe
```

En Linux o macOS:
```
./heathcliff
```

Al arrancar, el programa pregunta si quieres cargar los **datos de prueba**
(14 productos, 3 proveedores, 4 clientes y 5000 de caja inicial). Responde
`no` para empezar con el sistema vacío.

---

## 📁 Estructura del proyecto

```
ProyectoHeathcliff/
├── README.md
├── README_EN.md
└── src/
    ├── main.cpp
    ├── menu.cpp / menu.h
    ├── modelos.h / modelos.cpp
    ├── validaciones.cpp / validaciones.h
    ├── productos.cpp / productos.h
    ├── inventario.cpp / inventario.h
    ├── compras.cpp / compras.h
    ├── ventas.cpp / ventas.h
    ├── finanzas.cpp / finanzas.h
    ├── reportes.cpp / reportes.h
    └── datos_prueba.cpp / datos_prueba.h
```

`modelos.cpp` y `datos_prueba` no estaban en la estructura sugerida del
encargo. Se añadieron para definir las variables globales una sola vez y para
cargar los datos de la demostración.

---

## 🧩 Módulos y funciones principales

### Datos compartidos: `modelos.h` / `modelos.cpp`
Define las estructuras (`Producto`, `Proveedor`, `Cliente`, `Movimiento`,
`Linea`, `Compra`, `Venta`, `Transaccion`) y declara los vectores globales
donde vive toda la información. Decisiones de diseño:

- Las entidades se relacionan **por id**, no por posición en el vector.
- El borrado es **lógico**: un campo `activo` / `activa` marca si un registro
  está eliminado o anulado, y el historial se conserva.
- Las líneas de compras y ventas guardan el **precio al momento** de la
  operación, así que cambiar un precio después no altera el historial.
- Los totales **no se guardan**: se calculan sumando las líneas.
- El dinero se maneja como `double`.

### `validaciones`
Funciones que piden un dato por consola y repiten hasta que sea válido:
`validar_numero_en_rango`, `validar_numero_entero_positivo`,
`validar_decimal_positivo` (usa punto como separador), `validar_texto_no_vacio`
y `confirmacion` (acepta si/s/y/yes y no/n).

### `productos`
`buscar_producto_por_id` es la función central: devuelve el índice del producto
activo, o -1. Todos los demás módulos la usan en vez de recorrer el vector por
su cuenta, así el filtro de eliminados vive en un solo sitio.

### `inventario`
`registrar_entrada` y `registrar_salida` son las únicas funciones que modifican
el stock (junto con el stock inicial al registrar un producto). Las usan
compras y ventas, y no piden datos por teclado.

### `finanzas`
Guarda cada movimiento de dinero como una transacción. El balance y la caja se
**calculan** sumando las transacciones activas, no se guardan. `registrar_gasto`
rechaza cualquier gasto que deje la caja en negativo.

### `compras` y `ventas`
Cada operación se hace en dos fases: primero se pide y valida todo sobre una
copia local, y solo al confirmar se modifican inventario y caja. `anular_venta`
restaura el stock y anula el ingreso de caja, pero se bloquea si un producto de
la venta fue eliminado o si la caja ya no alcanza para devolver el dinero.

### `menu`
Menú principal con siete áreas (productos, inventario, compras, ventas,
finanzas, reportes y administración) y un submenú por cada una. El `0` siempre
vuelve al menú anterior.

---

## 🖥️ Ejemplo de uso

> Pendiente: añadir capturas de una ejecución en consola con los datos de prueba.

---

## ⚠️ Limitaciones conocidas

- **Reportes (RF-37 a RF-44):** aún no están implementados; el menú muestra un aviso en su lugar.
- Los datos viven solo en memoria: no hay ningún tipo de persistencia.
- La búsqueda por nombre es exacta (ignora mayúsculas, pero no busca coincidencias parciales).
- Registrar un producto con existencias iniciales no genera un movimiento en el historial.
- Modificar un producto pide de nuevo todos los campos editables.
- Un id de producto, proveedor o cliente eliminado no puede reutilizarse.
- Las compras no se pueden anular (solo las ventas).
- No hay opción en el menú para eliminar proveedores ni clientes.
- Si la entrada estándar se cierra (por ejemplo con Ctrl+Z), las funciones de lectura repiten el mensaje en bucle.
- Los decimales se escriben con punto; con coma se rechazan.
- Algunas funciones auxiliares están repetidas entre módulos (por ejemplo, la conversión a minúsculas).

---

## 👥 Equipo

| Integrante | Responsabilidad principal |
|---|---|
| Carlos Dariel Cruz Peñate | Base, integración, menú |
| Andriel Cabrera Marino | Productos |
| Angel Suárez Maqueira | Inventario |
| Dariel García Montano | Compras y finanzas |
| Maikel Ernesto Serrano Moreno | Ventas |
| Oriel Rodríguez Laza | Reportes y documentación |

---

## 🤖 Uso de herramientas de IA

Durante el desarrollo se utilizó **Claude (Anthropic)** como apoyo en tres frentes:
organización del trabajo, aprendizaje de conceptos nuevos de C++ (archivos de
cabecera, `extern`, compilación de varios archivos, `stoi`/`stod`, excepciones, etc...)

---

## 💾 Aviso sobre los datos

Toda la información se guarda **únicamente en memoria** durante la ejecución.
Al cerrar el programa, los datos se pierden.
