#ifndef FINANZAS_H
#define FINANZAS_H

#include "modelos.h"

// Registra un ingreso en caja. Devuelve false si el importe es <= 0. "origen" es uno de los ORIGEN_*, "id_operacion" es 0 si es manual
bool registrar_ingreso(string concepto, double importe, int origen, int id_operacion);

// Registra un gasto en caja. Devuelve false si el importe es <= 0 o si la caja no alcanza
bool registrar_gasto(string concepto, string categoria, double importe, int origen, int id_operacion);

// Suma los importes de los ingresos activos
double calcular_total_ingresos(void);

// Suma los importes de los gastos activos
double calcular_total_gastos(void);

// Calcula el dinero disponible en caja (ingresos - gastos)
double calcular_caja(void);

// Verifica si la caja tiene al menos "importe" disponible
bool caja_alcanza(double importe);

// Marca como anuladas (activa = false) las transacciones generadas por una venta o compra
void anular_transacciones_de_operacion(int origen, int id_operacion);

// Pide los datos y registra un ingreso manual
void registrar_ingreso_manual(void);

// Pide los datos y registra un gasto manual
void registrar_gasto_manual(void);

// Muestra el total de ingresos, el total de gastos y el balance
void mostrar_balance(void);

// Muestra el dinero disponible en caja
void mostrar_caja(void);

#endif