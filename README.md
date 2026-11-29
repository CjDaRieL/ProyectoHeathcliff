# \# El Gran Almacén de Cumbres Borrascosas

# \### El Libro Mayor de Heathcliff

# 

# Sistema de gestión empresarial básico en consola, escrito en C++.

# Permite administrar productos, inventario, compras, ventas, caja y reportes.

# 

# \## Contexto

# Heathcliff acaba de heredar una fortuna, propiedades y almacenes. Su venganza

# necesita financiación, y para eso necesita saber cuánto tiene, cuánto debe y

# qué se está vendiendo. Este sistema es su libro mayor.

# 

# \## Funcionalidades implementadas

# 

# | Módulo | Estado | Requisitos |

# |---|---|---|

# | Validaciones de entrada | Implementado | RF-45, RF-47 (confirmaciones) |

# | Productos | Implementado | RF-05 a RF-11 |

# | Inventario | Implementado | RF-12 a RF-18 |

# | Finanzas | En desarrollo | RF-32 a RF-36 |

# | Compras y proveedores | En desarrollo | RF-19 a RF-24 |

# | Ventas y clientes | En desarrollo | RF-25 a RF-31 |

# | Reportes | En desarrollo | RF-37 a RF-44 |

# | Menú principal y navegación | En desarrollo | RF-01 a RF-04 |

# 

# (Esta tabla se actualiza conforme se integra cada módulo.)

# 

# \## Requisitos

# \- Compilador de C++ con soporte C++17 (g++)

# \- Una terminal (PowerShell, CMD, Git Bash o similar)

# 

# \## Compilación y ejecución

# Desde la raíz del repositorio:

# 

# ```

# g++ -std=c++17 src/\*.cpp -o heathcliff

# ./heathcliff

# ```

# 

# (En Windows PowerShell: `.\\heathcliff.exe`)

# 

# > Pendiente: confirmar este comando en una máquina limpia cuando todos los módulos estén integrados.

# 

# \## Estructura del proyecto

# 

# ```

# ProyectoHeathcliff/

# ├── README.md

# ├── README\_EN.md

# └── src/

# &#x20;   ├── main.cpp

# &#x20;   ├── menu.cpp / menu.h

# &#x20;   ├── modelos.h / modelos.cpp

# &#x20;   ├── validaciones.cpp / validaciones.h

# &#x20;   ├── productos.cpp / productos.h

# &#x20;   ├── inventario.cpp / inventario.h

# &#x20;   ├── compras.cpp / compras.h

# &#x20;   ├── ventas.cpp / ventas.h

# &#x20;   ├── finanzas.cpp / finanzas.h

# &#x20;   ├── reportes.cpp / reportes.h

# &#x20;   └── datos\_prueba.cpp / datos\_prueba.h

# ```

# 

# `modelos.cpp` y `datos\_prueba` no estaban en la estructura sugerida: se añadieron para definir las variables globales (una sola vez) y para cargar los datos de la demostración.

# 

# \## Módulos y funciones principales

# 

# \### Datos compartidos (`modelos.h` / `modelos.cpp`)

# Define las estructuras (`Producto`, `Proveedor`, `Cliente`, `Movimiento`, `Linea`, `Compra`, `Venta`, `Transaccion`) y declara los vectores globales donde vive toda la información. Decisiones de diseño:

# \- Las entidades se relacionan \*\*por id\*\*, no por posición en el vector.

# \- El borrado es \*\*lógico\*\*: un campo `activo` / `activa` marca si el registro está eliminado o anulado, y el historial se conserva.

# \- Las líneas de compras y ventas guardan el \*\*precio al momento\*\* de la operación.

# \- Los totales \*\*no se guardan\*\*: se calculan sumando las líneas.

# \- El dinero se maneja como `double`.

# 

# \### Validaciones (`validaciones`)

# Funciones que piden un dato por consola y repiten hasta que sea válido:

# \- `validar\_numero\_en\_rango`, `validar\_numero\_entero\_positivo`

# \- `validar\_decimal\_positivo` (usa punto como separador decimal)

# \- `validar\_texto\_no\_vacio`

# \- `confirmacion` (acepta si/s/y/yes y no/n)

# 

# \### Productos (`productos`)

# Registro, listado, búsqueda por id y por nombre, modificación, eliminación con confirmación y filtros por categoría y precio. `buscar\_producto\_por\_id` es la función central que usan los demás módulos: devuelve el índice del producto activo, o -1.

# 

# \### Inventario (`inventario`)

# Entradas y salidas de mercancía con historial de movimientos, validación de stock, alerta de bajo inventario, valor total del inventario y productos con mayor y menor existencia (considerando empates). `registrar\_entrada` y `registrar\_salida` son las únicas funciones que modifican el stock, y las usarán compras y ventas.

# 

# \### Pendientes de documentar

# Finanzas, compras, ventas, reportes y menú se documentan al integrarlos.

# 

# \## Ejemplo de uso

# > Pendiente: capturas de una ejecución en consola con los datos de prueba.

# 

# \## Limitaciones conocidas

# \- Los datos viven solo en memoria: no hay ningún tipo de persistencia.

# \- La búsqueda por nombre es exacta (ignora mayúsculas, pero no busca coincidencias parciales).

# \- Registrar un producto con existencias iniciales no genera un movimiento en el historial de inventario.

# \- Modificar un producto pide de nuevo todos los campos editables.

# \- Un id de producto eliminado no puede reutilizarse.

# \- Si la entrada estándar se cierra (por ejemplo con Ctrl+Z), las funciones de lectura quedan repitiendo el mensaje en bucle.

# \- Los decimales se escriben con punto; con coma se rechazan.

# 

# \## Equipo

# 

# | Integrante | Responsabilidad principal |

# |---|---|

# | Carlos Dariel Cruz Peñate | Base, integración, menú |

# | Andriel Cabrera Marino | Productos |

# | Angel Suárez Maqueira | Inventario |

# | Dariel García Montano | Compras y finanzas |

# | Maikel Ernesto Serrano Moreno | Ventas |

# | Oriel Rodríguez Laza | Reportes y documentación |

# 

# \## Uso de herramientas de IA

# Se utilizó Claude (Anthropic) como apoyo durante el desarrollo:

# \- \*\*Organización:\*\* reparto del trabajo, orden de las fases y planificación.

# \- \*\*Diseño:\*\* revisión de las estructuras de datos y de las firmas de funciones de cada módulo.

# \- \*\*Aprendizaje:\*\* explicación de conceptos de C++ nuevos para el equipo (archivos de cabecera, `extern`, compilación de varios archivos, `stoi`/`stod` y manejo de excepciones).

# \- \*\*Código:\*\* `modelos`, `validaciones` y las cabeceras de `productos` fueron escritos por el equipo y corregidos tras revisión. Las cabeceras de los demás módulos y las primeras versiones de `productos.cpp` e `inventario.cpp` fueron generadas con ayuda de Claude y revisadas por el equipo.

# 

# > Ajustar esta sección al final para que refleje con exactitud quién escribió qué.

# 

# \## Aviso sobre los datos

# Toda la información se guarda únicamente en memoria durante la ejecución.

# Al cerrar el programa, los datos se pierden.

