#include "inventario.h"
#include "productos.h"
#include "validaciones.h"
#include <iostream>

// Guarda un movimiento en el historial (se reutiliza en entradas y salidas)
static void guardar_movimiento(int id_producto, int cantidad, bool es_entrada, string motivo)
{
    Movimiento nuevo;
    nuevo.id_movimiento = siguienteIdMovimiento;
    siguienteIdMovimiento++;
    nuevo.id_producto = id_producto;
    nuevo.cantidad = cantidad;
    nuevo.es_entrada = es_entrada;
    nuevo.motivo = motivo;
    lista_de_movimientos.push_back(nuevo);
}

// Devuelve el nombre de un producto por id, incluso si esta eliminado (el historial tiene q poder mostrarlo)
static string buscar_nombre_producto(int id_producto)
{
    for(size_t i = 0; i < lista_de_productos.size(); i++)
    {
        if(lista_de_productos[i].id == id_producto)
        {
            return lista_de_productos[i].nombre_del_producto;
        }
    }
    return "(producto desconocido)";
}

bool hay_stock_suficiente(int id_producto, int cantidad)
{
    int indice = buscar_producto_por_id(id_producto);
    if(indice == -1)
    {
        return false;
    }
    return lista_de_productos[indice].cantidad_disponible_actual >= cantidad;
}

bool registrar_entrada(int id_producto, int cantidad, string motivo)
{
    int indice = buscar_producto_por_id(id_producto);
    if(indice == -1 || cantidad <= 0)
    {
        return false;
    }
    lista_de_productos[indice].cantidad_disponible_actual += cantidad;
    guardar_movimiento(id_producto, cantidad, true, motivo);
    return true;
}

bool registrar_salida(int id_producto, int cantidad, string motivo)
{
    if(cantidad <= 0 || !hay_stock_suficiente(id_producto, cantidad))
    {
        return false;
    }
    int indice = buscar_producto_por_id(id_producto);
    lista_de_productos[indice].cantidad_disponible_actual -= cantidad;
    guardar_movimiento(id_producto, cantidad, false, motivo);
    return true;
}

double calcular_valor_inventario(void)
{
    double total = 0;
    for(size_t i = 0; i < lista_de_productos.size(); i++)
    {
        if(lista_de_productos[i].activo)
        {
            total += lista_de_productos[i].cantidad_disponible_actual * lista_de_productos[i].precio_de_compra;
        }
    }
    return total;
}

void registrar_entrada_mercancia(void)
{
    int id = validar_numero_entero_positivo("Id del producto: ");
    if(buscar_producto_por_id(id) == -1)
    {
        cout << "No existe un producto activo con ese id" << "\n";
        return;
    }
    int cantidad = validar_numero_entero_positivo("Cantidad q entra: ");
    string motivo = validar_texto_no_vacio("Motivo de la entrada: ");
    if(registrar_entrada(id, cantidad, motivo))
    {
        cout << "Entrada registrada correctamente" << "\n";
    }
    else
    {
        cout << "No se pudo registrar la entrada" << "\n";
    }
}

void registrar_salida_mercancia(void)
{
    int id = validar_numero_entero_positivo("Id del producto: ");
    int indice = buscar_producto_por_id(id);
    if(indice == -1)
    {
        cout << "No existe un producto activo con ese id" << "\n";
        return;
    }
    int cantidad = validar_numero_entero_positivo("Cantidad q sale: ");
    if(!hay_stock_suficiente(id, cantidad))
    {
        cout << "No hay suficiente stock. Disponible: " << lista_de_productos[indice].cantidad_disponible_actual << "\n";
        return;
    }
    string motivo = validar_texto_no_vacio("Motivo de la salida: ");
    if(registrar_salida(id, cantidad, motivo))
    {
        cout << "Salida registrada correctamente" << "\n";
    }
    else
    {
        cout << "No se pudo registrar la salida" << "\n";
    }
}

void consultar_existencias(void)
{
    int mostrados = 0;
    for(size_t i = 0; i < lista_de_productos.size(); i++)
    {
        if(lista_de_productos[i].activo)
        {
            cout << lista_de_productos[i].id << " | "
                 << lista_de_productos[i].nombre_del_producto << " | Stock: "
                 << lista_de_productos[i].cantidad_disponible_actual << "\n";
            mostrados++;
        }
    }
    if(mostrados == 0)
    {
        cout << "No hay productos registrados" << "\n";
    }
}

void mostrar_bajo_stock(void)
{
    int encontrados = 0;
    cout << "Productos con menos de " << UMBRAL_BAJO_STOCK << " unidades:" << "\n";
    for(size_t i = 0; i < lista_de_productos.size(); i++)
    {
        if(lista_de_productos[i].activo && lista_de_productos[i].cantidad_disponible_actual < UMBRAL_BAJO_STOCK)
        {
            imprimir_producto(i);
            encontrados++;
        }
    }
    if(encontrados == 0)
    {
        cout << "Ningun producto esta por debajo del umbral" << "\n";
    }
}

void mostrar_mas_y_menos_abundante(void)
{
    bool hay_productos = false;
    int maximo = 0;
    int minimo = 0;
    for(size_t i = 0; i < lista_de_productos.size(); i++)
    {
        if(lista_de_productos[i].activo)
        {
            int stock = lista_de_productos[i].cantidad_disponible_actual;
            if(!hay_productos)
            {
                maximo = stock;
                minimo = stock;
                hay_productos = true;
            }
            else
            {
                if(stock > maximo)
                {
                    maximo = stock;
                }
                if(stock < minimo)
                {
                    minimo = stock;
                }
            }
        }
    }
    if(!hay_productos)
    {
        cout << "No hay productos registrados" << "\n";
        return;
    }
    // Segunda pasada: se muestran todos los q igualen el maximo o el minimo (por los empates)
    cout << "Mayor cantidad disponible (" << maximo << " unidades):" << "\n";
    for(size_t i = 0; i < lista_de_productos.size(); i++)
    {
        if(lista_de_productos[i].activo && lista_de_productos[i].cantidad_disponible_actual == maximo)
        {
            imprimir_producto(i);
        }
    }
    cout << "Menor cantidad disponible (" << minimo << " unidades):" << "\n";
    for(size_t i = 0; i < lista_de_productos.size(); i++)
    {
        if(lista_de_productos[i].activo && lista_de_productos[i].cantidad_disponible_actual == minimo)
        {
            imprimir_producto(i);
        }
    }
}

void mostrar_historial_movimientos(void)
{
    if(lista_de_movimientos.empty())
    {
        cout << "No hay movimientos registrados" << "\n";
        return;
    }
    for(size_t i = 0; i < lista_de_movimientos.size(); i++)
    {
        cout << lista_de_movimientos[i].id_movimiento << " | "
             << (lista_de_movimientos[i].es_entrada ? "Entrada" : "Salida") << " | "
             << buscar_nombre_producto(lista_de_movimientos[i].id_producto) << " | Cantidad: "
             << lista_de_movimientos[i].cantidad << " | Motivo: "
             << lista_de_movimientos[i].motivo << "\n";
    }
}