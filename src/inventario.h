#ifndef INVENTARIO_H
#define INVENTARIO_H

#include "modelos.h"

// Verifica q el producto exista, este activo y tenga al menos "cantidad" unidades. No modifica nada
bool hay_stock_suficiente(int id_producto, int cantidad);

// Suma "cantidad" al stock del producto y guarda un Movimiento de entrada. Devuelve false si el producto no es valido o cantidad <= 0
bool registrar_entrada(int id_producto, int cantidad, string motivo);

// Resta "cantidad" al stock del producto y guarda un Movimiento de salida. Devuelve false si no hay stock suficiente
bool registrar_salida(int id_producto, int cantidad, string motivo);

// Calcula el valor total del inventario (cantidad * precio_de_compra) de los productos activos
double calcular_valor_inventario(void);

// Pide los datos y registra una entrada de mercancia
void registrar_entrada_mercancia(void);

// Pide los datos y registra una salida de mercancia (no permite sacar mas de lo disponible)
void registrar_salida_mercancia(void);

// Muestra la cantidad disponible de cada producto activo
void consultar_existencias(void);

// Muestra los productos activos con existencias por debajo de UMBRAL_BAJO_STOCK
void mostrar_bajo_stock(void);

// Muestra los productos con mayor y menor cantidad disponible (considera empates)
void mostrar_mas_y_menos_abundante(void);

// Muestra el historial de entradas y salidas registradas
void mostrar_historial_movimientos(void);

#endif