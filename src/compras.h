#ifndef COMPRAS_H
#define COMPRAS_H

#include "modelos.h"

// Busca un proveedor activo por id y devuelve su indice en "lista_de_proveedores", o -1 si no existe o esta eliminado
int buscar_proveedor_por_id(int id_proveedor);

// Pide los datos y registra un proveedor (valida q el id no este repetido, cuenta eliminados tambien)
void registrar_proveedor(void);

// Imprime todos los proveedores activos
void listar_proveedores(void);

// Busca proveedores activos por nombre (busqueda exacta ignorando mayusculas) y los muestra
void buscar_proveedor_por_nombre(string nombre_del_proveedor);

// Calcula el total de una compra sumando cantidad * precio_unitario de sus lineas
double calcular_total_compra(int indice_compra);

// Registra una compra: valida todo primero, muestra resumen, pide confirmacion y solo entonces sube el stock y registra el gasto
void registrar_compra(void);

// Imprime todas las compras registradas
void listar_compras(void);

// Pide el id de una compra y muestra su detalle
void mostrar_detalle_compra(void);

#endif