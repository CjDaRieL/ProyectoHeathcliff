#ifndef MODELOS_H
#define MODELOS_H

#include <vector>
#include <string>
using namespace std;

//         Constantes compartidas 
const int UMBRAL_BAJO_STOCK = 5;   
const int SIN_CLIENTE = -1;        // los ids ingresados por el usuario deben ser > 0

//       Origen de una Transaccion de caja. Valores validos: SOLO estos 3.
const int ORIGEN_MANUAL = 0;       // ingreso/gasto registrado a mano 
const int ORIGEN_VENTA = 1;        // generada por una venta
const int ORIGEN_COMPRA = 2;       // generada por una compra

//        Entidades con id ingresado por el usuario 
struct Producto {
    int id = 0;
    string nombre_del_producto;
    string categoria;
    double precio_de_compra = 0.0;
    double precio_de_venta = 0.0;
    int cantidad_disponible_actual = 0;
    bool activo = true;              // false = eliminado (borrado logico)
};

struct Proveedor {
    int id = 0;
    string nombre;
    string datos_de_contacto;
    bool activo = true;              // false = eliminado
};

struct Cliente {
    int id = 0;
    string nombre;
    string datos_de_contacto;   
    bool activo = true;              // false = eliminado
};

//        Registro de inventario (RF-18) 
struct Movimiento {
    int id_movimiento = 0;           // autoincremental
    int id_producto = 0;
    int cantidad = 0;
    bool es_entrada = true;          // true = entrada, false = salida
    string motivo;
};

//         Compras y ventas 
struct Linea {
    int id_producto = 0;
    int cantidad = 0;
    double precio_unitario = 0.0;    // precio al momento de la operacion
    double costo_unitario = 0.0;     // costo del producto al momento (en compras se rellena igual que precio_unitario)
};

// El total NO se guarda: se calcula sumando las lineas (cantidad * precio_unitario)
struct Compra {
    int id_compra = 0;               // autoincremental
    int id_proveedor = 0;
    vector<Linea> lineas;
    bool activa = true;              // false = anulada
};

struct Venta {
    int id_venta = 0;                // autoincremental
    int id_cliente = SIN_CLIENTE;
    vector<Linea> lineas;
    bool activa = true;              // false = anulada
};

//          Caja (RF-32 a RF-35) 
struct Transaccion {
    int id_transaccion = 0;          // autoincremental
    bool es_ingreso = true;          // true = ingreso, false = gasto
    int origen = ORIGEN_MANUAL;      // uno de los ORIGEN_* de arriba
    int id_operacion = 0;            // id de la venta/compra que la origino (0 si es manual)
    string concepto;
    string categoria;
    double importe = 0.0;
    bool activa = true;              // false = anulada (la venta/compra de origen se anulo)
};

//  Datos globales (definidos en modelos.cpp) 
extern vector<Producto> lista_de_productos;
extern vector<Proveedor> lista_de_proveedores;
extern vector<Cliente> lista_de_clientes;
extern vector<Movimiento> lista_de_movimientos;
extern vector<Compra> lista_de_compras;
extern vector<Venta> lista_de_ventas;
extern vector<Transaccion> lista_de_transacciones;

extern int siguienteIdMovimiento;
extern int siguienteIdCompra;
extern int siguienteIdVenta;
extern int siguienteIdTransaccion;

#endif