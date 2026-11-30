#include "ventas.h"
#include "productos.h"
#include "inventario.h"
#include "finanzas.h"
#include "validaciones.h"
#include <iostream>

// Devuelve el nombre de un producto por id, incluso si esta eliminado (las ventas viejas tienen q poder mostrarlo)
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

// Verifica si ya existe un cliente con ese id (cuenta activos Y eliminados, igual q con los productos)
static bool verificar_id_cliente(int id_cliente)
{
    for(size_t i = 0; i < lista_de_clientes.size(); i++)
    {
        if(lista_de_clientes[i].id == id_cliente)
        {
            return true;
        }
    }
    return false;
}

// Devuelve el indice de una venta por su id, o -1 si no existe
static int buscar_venta_por_id(int id_venta)
{
    for(size_t i = 0; i < lista_de_ventas.size(); i++)
    {
        if(lista_de_ventas[i].id_venta == id_venta)
        {
            return i;
        }
    }
    return -1;
}

// Suma cantidad * precio_unitario de un grupo de lineas (sirve para una venta ya guardada o para una q todavia se esta armando)
static double total_de_lineas(vector<Linea> lineas)
{
    double total = 0;
    for(size_t i = 0; i < lineas.size(); i++)
    {
        total += lineas[i].cantidad * lineas[i].precio_unitario;
    }
    return total;
}

// Cuenta cuantas unidades de un producto ya hay en un grupo de lineas (para validar el stock si el mismo producto se agrega dos veces)
static int cantidad_en_lineas(vector<Linea> lineas, int id_producto)
{
    int cantidad = 0;
    for(size_t i = 0; i < lineas.size(); i++)
    {
        if(lineas[i].id_producto == id_producto)
        {
            cantidad += lineas[i].cantidad;
        }
    }
    return cantidad;
}

// Imprime las lineas de una venta (se reutiliza en el resumen y en el detalle)
static void imprimir_lineas(vector<Linea> lineas)
{
    for(size_t i = 0; i < lineas.size(); i++)
    {
        cout << buscar_nombre_producto(lineas[i].id_producto) << " | "
             << lineas[i].cantidad << " x " << lineas[i].precio_unitario << " = "
             << lineas[i].cantidad * lineas[i].precio_unitario << "\n";
    }
}

// Imprime un cliente dado su indice en "lista_de_clientes"
static void imprimir_cliente(int indice)
{
    cout << lista_de_clientes[indice].id << " | "
         << lista_de_clientes[indice].nombre << " | "
         << lista_de_clientes[indice].datos_de_contacto << "\n";
}

int buscar_cliente_por_id(int id_cliente)
{
    for(size_t i = 0; i < lista_de_clientes.size(); i++)
    {
        if(lista_de_clientes[i].id == id_cliente && lista_de_clientes[i].activo)
        {
            return i;
        }
    }
    return -1;
}

void registrar_cliente(void)
{
    int id = validar_numero_entero_positivo("Id del cliente: ");
    if(verificar_id_cliente(id))
    {
        cout << "Ya existe un cliente con ese id (activo o eliminado)" << "\n";
        return;
    }
    Cliente nuevo;
    nuevo.id = id;
    nuevo.nombre = validar_texto_no_vacio("Nombre del cliente: ");
    // Los datos de contacto son opcionales (RF-25)
    if(confirmacion("Agregar datos de contacto?"))
    {
        nuevo.datos_de_contacto = validar_texto_no_vacio("Datos de contacto: ");
    }
    lista_de_clientes.push_back(nuevo);
    cout << "Cliente registrado correctamente" << "\n";
}

void listar_clientes(void)
{
    int mostrados = 0;
    for(size_t i = 0; i < lista_de_clientes.size(); i++)
    {
        if(lista_de_clientes[i].activo)
        {
            imprimir_cliente(i);
            mostrados++;
        }
    }
    if(mostrados == 0)
    {
        cout << "No hay clientes registrados" << "\n";
    }
}

double calcular_total_venta(int indice_venta)
{
    return total_de_lineas(lista_de_ventas[indice_venta].lineas);
}

void registrar_venta(void)
{
    // FASE 1: pedir y validar todo. Hasta q se confirma, no se modifica nada
    Venta nueva;
    nueva.id_venta = siguienteIdVenta;
    nueva.id_cliente = SIN_CLIENTE;

    if(confirmacion("La venta es para un cliente registrado?"))
    {
        int id_cliente = validar_numero_entero_positivo("Id del cliente: ");
        if(buscar_cliente_por_id(id_cliente) == -1)
        {
            cout << "No existe un cliente activo con ese id" << "\n";
            return;
        }
        nueva.id_cliente = id_cliente;
    }

    bool seguir = true;
    while(seguir)
    {
        int id_producto = validar_numero_entero_positivo("Id del producto a vender: ");
        int indice_producto = buscar_producto_por_id(id_producto);
        if(indice_producto == -1)
        {
            cout << "No existe un producto activo con ese id" << "\n";
        }
        else
        {
            int cantidad = validar_numero_entero_positivo("Cantidad: ");
            // Se suma lo q ya hay en la venta, por si el mismo producto se agrega dos veces
            int total_pedido = cantidad_en_lineas(nueva.lineas, id_producto) + cantidad;
            if(!hay_stock_suficiente(id_producto, total_pedido))
            {
                cout << "No hay suficiente stock. Disponible: " << lista_de_productos[indice_producto].cantidad_disponible_actual << "\n";
            }
            else
            {
                Linea linea;
                linea.id_producto = id_producto;
                linea.cantidad = cantidad;
                linea.precio_unitario = lista_de_productos[indice_producto].precio_de_venta;
                linea.costo_unitario = lista_de_productos[indice_producto].precio_de_compra;
                nueva.lineas.push_back(linea);
            }
        }
        if(nueva.lineas.empty())
        {
            seguir = confirmacion("La venta todavia no tiene productos. Intentar con otro?");
            if(!seguir)
            {
                cout << "Venta cancelada" << "\n";
                return;
            }
        }
        else
        {
            seguir = confirmacion("Agregar otro producto?");
        }
    }

    // Resumen antes de confirmar
    double total = total_de_lineas(nueva.lineas);
    cout << "--- Resumen de la venta ---" << "\n";
    imprimir_lineas(nueva.lineas);
    cout << "Total: " << total << "\n";
    if(!confirmacion("Confirmar la venta?"))
    {
        cout << "Venta cancelada" << "\n";
        return;
    }

    // FASE 2: ya esta todo validado, ahora si se modifica
    // Estas llamadas no pueden fallar: el stock de cada producto se comprobo arriba
    siguienteIdVenta++;
    lista_de_ventas.push_back(nueva);
    string motivo = "Venta #" + to_string(nueva.id_venta);
    for(size_t i = 0; i < nueva.lineas.size(); i++)
    {
        registrar_salida(nueva.lineas[i].id_producto, nueva.lineas[i].cantidad, motivo);
    }
    registrar_ingreso(motivo, total, ORIGEN_VENTA, nueva.id_venta);
    cout << "Venta registrada correctamente" << "\n";
}

void listar_ventas(void)
{
    if(lista_de_ventas.empty())
    {
        cout << "No hay ventas registradas" << "\n";
        return;
    }
    for(size_t i = 0; i < lista_de_ventas.size(); i++)
    {
        cout << lista_de_ventas[i].id_venta << " | Cliente: ";
        if(lista_de_ventas[i].id_cliente == SIN_CLIENTE)
        {
            cout << "sin cliente";
        }
        else
        {
            cout << lista_de_ventas[i].id_cliente;
        }
        cout << " | Total: " << calcular_total_venta(i) << " | "
             << (lista_de_ventas[i].activa ? "Activa" : "Anulada") << "\n";
    }
}

void mostrar_detalle_venta(void)
{
    if(lista_de_ventas.empty())
    {
        cout << "No hay ventas registradas" << "\n";
        return;
    }
    int id = validar_numero_entero_positivo("Id de la venta: ");
    int indice = buscar_venta_por_id(id);
    if(indice == -1)
    {
        cout << "No existe una venta con ese id" << "\n";
        return;
    }
    cout << "Venta #" << lista_de_ventas[indice].id_venta << " | "
         << (lista_de_ventas[indice].activa ? "Activa" : "Anulada") << "\n";
    imprimir_lineas(lista_de_ventas[indice].lineas);
    cout << "Total: " << calcular_total_venta(indice) << "\n";
}

void anular_venta(void)
{
    if(lista_de_ventas.empty())
    {
        cout << "No hay ventas registradas" << "\n";
        return;
    }
    // FASE 1: validar todo antes de tocar nada
    int id = validar_numero_entero_positivo("Id de la venta a anular: ");
    int indice = buscar_venta_por_id(id);
    if(indice == -1)
    {
        cout << "No existe una venta con ese id" << "\n";
        return;
    }
    if(!lista_de_ventas[indice].activa)
    {
        cout << "Esa venta ya esta anulada" << "\n";
        return;
    }
    // Para devolver el stock, cada producto tiene q seguir activo (si se elimino despues de la venta, no se puede anular)
    for(size_t i = 0; i < lista_de_ventas[indice].lineas.size(); i++)
    {
        if(buscar_producto_por_id(lista_de_ventas[indice].lineas[i].id_producto) == -1)
        {
            cout << "No se puede anular: un producto de esta venta fue eliminado" << "\n";
            return;
        }
    }
    // El dinero de la venta tiene q salir de la caja: si ya se gasto, la caja quedaria en negativo (RF-36)
    double total = calcular_total_venta(indice);
    if(!caja_alcanza(total))
    {
        cout << "No se puede anular: la caja no alcanza para devolver " << total << ". Disponible: " << calcular_caja() << "\n";
        return;
    }
    mostrar_detalle_venta_por_indice_placeholder:
    imprimir_lineas(lista_de_ventas[indice].lineas);
    cout << "Total: " << total << "\n";
    if(!confirmacion("Seguro q quieres anular esta venta?"))
    {
        cout << "Operacion cancelada" << "\n";
        return;
    }

    // FASE 2: ya esta todo validado, ahora si se modifica
    lista_de_ventas[indice].activa = false;
    string motivo = "Anulacion de la venta #" + to_string(id);
    for(size_t i = 0; i < lista_de_ventas[indice].lineas.size(); i++)
    {
        registrar_entrada(lista_de_ventas[indice].lineas[i].id_producto, lista_de_ventas[indice].lineas[i].cantidad, motivo);
    }
    anular_transacciones_de_operacion(ORIGEN_VENTA, id);
    cout << "Venta anulada correctamente" << "\n";
}