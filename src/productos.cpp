#include "productos.h"
#include "validaciones.h"
#include <iostream>
#include <cctype>
#include <climits>

// Pasa un texto a minusculas (para comparar nombres y categorias sin importar mayusculas)
static string a_minusculas(string texto)
{
    for(size_t i = 0; i < texto.size(); i++)
    {
        texto[i] = tolower((unsigned char)texto[i]);
    }
    return texto;
}

// Pide un precio hasta q sea mayor q 0 (validar_decimal_positivo acepta el 0 y un precio de 0 no tiene sentido)
static double pedir_precio(string mensaje)
{
    while(true)
    {
        double precio = validar_decimal_positivo(mensaje);
        if(precio > 0)
        {
            return precio;
        }
        cout << "El precio tiene q ser mayor q 0" << "\n";
    }
}

bool verificar_id_producto(int id_producto)
{
    for(size_t i = 0; i < lista_de_productos.size(); i++)
    {
        if(lista_de_productos[i].id == id_producto)
        {
            return true;
        }
    }
    return false;
}

int buscar_producto_por_id(int id_producto)
{
    for(size_t i = 0; i < lista_de_productos.size(); i++)
    {
        if(lista_de_productos[i].id == id_producto && lista_de_productos[i].activo)
        {
            return i;
        }
    }
    return -1;
}

void imprimir_producto(int indice)
{
    cout << lista_de_productos[indice].id << " | "
         << lista_de_productos[indice].nombre_del_producto << " | "
         << lista_de_productos[indice].categoria << " | Compra: "
         << lista_de_productos[indice].precio_de_compra << " | Venta: "
         << lista_de_productos[indice].precio_de_venta << " | Stock: "
         << lista_de_productos[indice].cantidad_disponible_actual << "\n";
}

void listar_todos_los_productos(void)
{
    int mostrados = 0;
    for(size_t i = 0; i < lista_de_productos.size(); i++)
    {
        if(lista_de_productos[i].activo)
        {
            imprimir_producto(i);
            mostrados++;
        }
    }
    if(mostrados == 0)
    {
        cout << "No hay productos registrados" << "\n";
    }
}

void buscar_producto_por_nombre(string nombre_del_producto)
{
    int encontrados = 0;
    string buscado = a_minusculas(nombre_del_producto);
    for(size_t i = 0; i < lista_de_productos.size(); i++)
    {
        if(lista_de_productos[i].activo && a_minusculas(lista_de_productos[i].nombre_del_producto) == buscado)
        {
            imprimir_producto(i);
            encontrados++;
        }
    }
    if(encontrados == 0)
    {
        cout << "No se encontro ningun producto con ese nombre" << "\n";
    }
}

void registrar_producto(void)
{
    int id = validar_numero_entero_positivo("Id del producto: ");
    if(verificar_id_producto(id))
    {
        cout << "Ya existe un producto con ese id (activo o eliminado)" << "\n";
        return;
    }
    Producto nuevo;
    nuevo.id = id;
    nuevo.nombre_del_producto = validar_texto_no_vacio("Nombre del producto: ");
    nuevo.categoria = validar_texto_no_vacio("Categoria: ");
    nuevo.precio_de_compra = pedir_precio("Precio de compra: ");
    nuevo.precio_de_venta = pedir_precio("Precio de venta: ");
    nuevo.cantidad_disponible_actual = validar_numero_en_rango("Cantidad inicial: ", 0, INT_MAX);
    lista_de_productos.push_back(nuevo);
    cout << "Producto registrado correctamente" << "\n";
}

void modificar_producto(void)
{
    int id = validar_numero_entero_positivo("Id del producto a modificar: ");
    int indice = buscar_producto_por_id(id);
    if(indice == -1)
    {
        cout << "No existe un producto activo con ese id" << "\n";
        return;
    }
    cout << "Producto actual: " << "\n";
    imprimir_producto(indice);
    lista_de_productos[indice].nombre_del_producto = validar_texto_no_vacio("Nuevo nombre: ");
    lista_de_productos[indice].categoria = validar_texto_no_vacio("Nueva categoria: ");
    lista_de_productos[indice].precio_de_compra = pedir_precio("Nuevo precio de compra: ");
    lista_de_productos[indice].precio_de_venta = pedir_precio("Nuevo precio de venta: ");
    cout << "Producto modificado correctamente" << "\n";
}

void eliminar_producto(void)
{
    int id = validar_numero_entero_positivo("Id del producto a eliminar: ");
    int indice = buscar_producto_por_id(id);
    if(indice == -1)
    {
        cout << "No existe un producto activo con ese id" << "\n";
        return;
    }
    imprimir_producto(indice);
    if(confirmacion("Seguro q quieres eliminar este producto?"))
    {
        lista_de_productos[indice].activo = false;
        cout << "Producto eliminado correctamente" << "\n";
    }
    else
    {
        cout << "Operacion cancelada" << "\n";
    }
}

void filtrar_producto_por_categoria(string categoria_del_producto)
{
    int encontrados = 0;
    string buscada = a_minusculas(categoria_del_producto);
    for(size_t i = 0; i < lista_de_productos.size(); i++)
    {
        if(lista_de_productos[i].activo && a_minusculas(lista_de_productos[i].categoria) == buscada)
        {
            imprimir_producto(i);
            encontrados++;
        }
    }
    if(encontrados == 0)
    {
        cout << "No hay productos en esa categoria" << "\n";
    }
}

void filtrar_producto_por_precio(double valor_minimo, double valor_maximo)
{
    if(valor_minimo > valor_maximo)
    {
        cout << "El precio minimo no puede ser mayor q el maximo" << "\n";
        return;
    }
    int encontrados = 0;
    for(size_t i = 0; i < lista_de_productos.size(); i++)
    {
        if(lista_de_productos[i].activo && lista_de_productos[i].precio_de_venta >= valor_minimo && lista_de_productos[i].precio_de_venta <= valor_maximo)
        {
            imprimir_producto(i);
            encontrados++;
        }
    }
    if(encontrados == 0)
    {
        cout << "No hay productos en ese rango de precios" << "\n";
    }
}