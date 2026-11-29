#ifndef REPORTES_H
#define REPORTES_H

#include "modelos.h"

// Muestra cantidad de productos, unidades en inventario, numero de ventas y compras, ingresos, gastos y balance
void mostrar_resumen_general(void);

// Muestra el precio de venta promedio de los productos activos
void mostrar_promedio_precios(void);

// Muestra el importe promedio de las ventas activas (avisa si no hay ventas)
void mostrar_promedio_ventas(void);

// Muestra el producto con mas unidades vendidas (ignora ventas anuladas)
void mostrar_producto_mas_vendido(void);

// Muestra unidades vendidas e importe generado por cada producto
void mostrar_ventas_por_producto(void);

// Muestra un ranking de productos por unidades vendidas
void mostrar_ranking(void);

// Muestra cuantos productos estan agotados, con existencias bajas y disponibles
void mostrar_estadisticas_inventario(void);

// Muestra la diferencia entre ingresos por ventas y costo de lo vendido (usa costo_unitario de cada Linea)
void mostrar_informe_rentabilidad(void);

#endif