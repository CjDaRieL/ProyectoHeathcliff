#include "datos_prueba.h"
#include "modelos.h"
#include "finanzas.h"

// Agrega un producto directo a la lista (se reutiliza para todos los de prueba)
static void agregar_producto(int id, string nombre, string categoria, double precio_compra, double precio_venta, int stock)
{
    Producto nuevo;
    nuevo.id = id;
    nuevo.nombre_del_producto = nombre;
    nuevo.categoria = categoria;
    nuevo.precio_de_compra = precio_compra;
    nuevo.precio_de_venta = precio_venta;
    nuevo.cantidad_disponible_actual = stock;
    lista_de_productos.push_back(nuevo);
}

static void agregar_proveedor(int id, string nombre, string contacto)
{
    Proveedor nuevo;
    nuevo.id = id;
    nuevo.nombre = nombre;
    nuevo.datos_de_contacto = contacto;
    lista_de_proveedores.push_back(nuevo);
}

static void agregar_cliente(int id, string nombre, string contacto)
{
    Cliente nuevo;
    nuevo.id = id;
    nuevo.nombre = nombre;
    nuevo.datos_de_contacto = contacto;
    lista_de_clientes.push_back(nuevo);
}

void cargar_datos_de_prueba(void)
{
    // Ganaderia
    agregar_producto(1, "Caballo de tiro", "Ganaderia", 400, 650, 4);
    agregar_producto(2, "Oveja", "Ganaderia", 45, 80, 20);
    agregar_producto(3, "Vaca lechera", "Ganaderia", 250, 420, 6);
    // Mercancias
    agregar_producto(4, "Saco de trigo", "Mercancias", 8, 15, 60);
    agregar_producto(5, "Fardo de lana", "Mercancias", 30, 55, 25);
    agregar_producto(6, "Barril de ginebra", "Mercancias", 20, 38, 12);
    // Armeria de caza
    agregar_producto(7, "Escopeta de caza", "Armeria de caza", 90, 150, 5);
    agregar_producto(8, "Barril de polvora", "Armeria de caza", 12, 22, 3);
    agregar_producto(9, "Caja de cartuchos", "Armeria de caza", 5, 9, 40);
    // Suministros de la casa
    agregar_producto(10, "Farol de aceite", "Suministros de la casa", 4, 8, 30);
    agregar_producto(11, "Carga de lena", "Suministros de la casa", 2, 4, 50);
    agregar_producto(12, "Caja de velas", "Suministros de la casa", 1.5, 3, 2);
    // Objetos con valor sentimental
    agregar_producto(13, "Retrato de Catherine", "Valor sentimental", 15, 300, 1);
    agregar_producto(14, "Medallon de Hindley", "Valor sentimental", 10, 120, 2);

    agregar_proveedor(1, "Granja Thrushcross", "Thrushcross Grange, tel 555-0101");
    agregar_proveedor(2, "Mercader Earnshaw e Hijos", "Camino de Gimmerton, tel 555-0102");
    agregar_proveedor(3, "Armeria de Gimmerton", "Plaza del pueblo, tel 555-0103");

    agregar_cliente(1, "Hindley Earnshaw", "Cumbres Borrascosas");
    agregar_cliente(2, "Edgar Linton", "Thrushcross Grange");
    agregar_cliente(3, "Joseph", "");
    agregar_cliente(4, "Nelly Dean", "Cumbres Borrascosas");

    // Sin dinero en caja, la primera compra se rechazaria
    registrar_ingreso("Herencia de Heathcliff", 5000, ORIGEN_MANUAL, 0);
}