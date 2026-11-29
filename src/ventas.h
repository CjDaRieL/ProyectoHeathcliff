#ifndef VENTAS_H
#define VENTAS_H

#include "modelos.h"

// Busca un cliente activo por id y devuelve su indice en "lista_de_clientes", o -1 si no existe o esta eliminado
int buscar_cliente_por_id(int id_cliente);

// Pide los datos y registra un cliente (valida q el id no este repetido, cuenta eliminados tambien)
void registrar_cliente(void);

// Imprime todos los clientes activos
void listar_clientes(void);

// Calcula el total de una venta sumando cantidad * precio_unitario de sus lineas
double calcular_total_venta(int indice_venta);

// Registra una venta: valida todo primero (producto activo, stock), muestra resumen, pide confirmacion y solo entonces baja el stock y registra el ingreso
void registrar_venta(void);

// Imprime todas las ventas registradas
void listar_ventas(void);

// Pide el id de una venta y muestra su detalle
void mostrar_detalle_venta(void);

// Anula una venta (activa = false) tras confirmar: restaura el stock y anula su transaccion de caja
void anular_venta(void);

#endif