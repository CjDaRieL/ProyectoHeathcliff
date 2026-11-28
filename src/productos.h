#ifndef PRODUCTOS_H
#define PRODUCTOS_H

#include "modelos.h"

//Verificar si ya existe un producto con ese id introducido (cuenta activos y eliminados)
bool verificar_id_producto(int id_producto);        

//Buscar producto por id y devuelve su indice, devuelve -1 si no existe o esta eliminado
int buscar_producto_por_id(int id_producto);        

//Buscar producto por su nombre y los muestra(busqueda exacta por ahora ignorando el case); 
void buscar_producto_por_nombre(string nombre_del_producto);          

//Registrar un producto en el vector "lista_de_productos"
void registrar_producto(void);          

//Imprime todos los productos del vector "lista_de_productos" (ignora los eliminados)
void listar_todos_los_productos(void);          

//Modificar un producto del vector "lista_de_productos" (no c puede modificar su id)
void modificar_producto(void);          

//Eliminar un producto del vector "lista_de_productos" con un cambio de estado
void eliminar_producto(void);           

//Imprime todos los productos del vector "lista_de_productos" q cumpla con la categoria (ignora los eliminados)
void filtrar_producto_por_categoria(string categoria_del_producto);         

//Imprime todos los productos del vector "lista_de_productos" q tenga su valor dentro del rango (ignora los eliminados)
void filtrar_producto_por_precio(double valor_minimo, double valor_maximo);        

//Imprime un producto por su indice en el vector(c reutiliza en las otras funciones)
void imprimir_producto(int indice);        

#endif