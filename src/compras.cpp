#include "compras.h"
#include "productos.h"
#include "inventario.h"
#include "finanzas.h"
#include "validaciones.h"
#include <iostream>
#include <cctype>

// Pasa un texto a minusculas (para comparar nombres sin importar mayusculas)
static string a_minusculas(string texto)
{
    for(size_t i = 0; i < texto.size(); i++)
    {
        texto[i] = tolower((unsigned char)texto[i]);
    }
    return texto;
}

// Devuelve el nombre de un producto por id, incluso si esta eliminado (las compras viejas tienen q poder mostrarlo)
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

// Verifica si ya existe un proveedor con ese id (cuenta activos Y eliminados, igual q con los productos)
static bool verificar_id_proveedor(int id_proveedor)
{
    for(size_t i = 0; i < lista_de_proveedores.size(); i++)
    {
        if(lista_de_proveedores[i].id == id_proveedor)
        {
            return true;
        }
    }
    return false;
}

// Devuelve el indice de una compra por su id, o -1 si no existe
static int buscar_compra_por_id(int id_compra)
{
    for(size_t i = 0; i < lista_de_compras.size(); i++)
    {
        if(lista_de_compras[i].id_compra == id_compra)
        {
            return i;
        }
    }
    return -1;
}

// Suma cantidad * precio_unitario de un grupo de lineas (sirve para una compra ya guardada o para una q todavia se esta armando)
static double total_de_lineas(vector<Linea> lineas)
{
    double total = 0;
    for(size_t i = 0; i < lineas.size(); i++)
    {
        total += lineas[i].cantidad * lineas[i].precio_unitario;
    }
    return total;
}

// Imprime un proveedor dado su indice en "lista_de_proveedores"
static void imprimir_proveedor(int indice)
{
    cout << lista_de_proveedores[indice].id << " | "
         << lista_de_proveedores[indice].nombre << " | "
         << lista_de_proveedores[indice].datos_de_contacto << "\n";
}

int buscar_proveedor_por_id(int id_proveedor)
{
    for(size_t i = 0; i < lista_de_proveedores.size(); i++)
    {
        if(lista_de_proveedores[i].id == id_proveedor && lista_de_proveedores[i].activo)
        {
            return i;
        }
    }
    return -1;
}

void registrar_proveedor(void)
{
    int id = validar_numero_entero_positivo("Id del proveedor: ");
    if(verificar_id_proveedor(id))
    {
        cout << "Ya existe un proveedor con ese id (activo o eliminado)" << "\n";
        return;
    }
    Proveedor nuevo;
    nuevo.id = id;
    nuevo.nombre = validar_texto_no_vacio("Nombre del proveedor: ");
    nuevo.datos_de_contacto = validar_texto_no_vacio("Datos de contacto: ");
    lista_de_proveedores.push_back(nuevo);
    cout << "Proveedor registrado correctamente" << "\n";
}

void listar_proveedores(void)
{
    int mostrados = 0;
    for(size_t i = 0; i < lista_de_proveedores.size(); i++)
    {
        if(lista_de_proveedores[i].activo)
        {
            imprimir_proveedor(i);
            mostrados++;
        }
    }
    if(mostrados == 0)
    {
        cout << "No hay proveedores registrados" << "\n";
    }
}

void buscar_proveedor_por_nombre(string nombre_del_proveedor)
{
    int encontrados = 0;
    string buscado = a_minusculas(nombre_del_proveedor);
    for(size_t i = 0; i < lista_de_proveedores.size(); i++)
    {
        if(lista_de_proveedores[i].activo && a_minusculas(lista_de_proveedores[i].nombre) == buscado)
        {
            imprimir_proveedor(i);
            encontrados++;
        }
    }
    if(encontrados == 0)
    {
        cout << "No se encontro ningun proveedor con ese nombre" << "\n";
    }
}

double calcular_total_compra(int indice_compra)
{
    return total_de_lineas(lista_de_compras[indice_compra].lineas);
}

void registrar_compra(void)
{
    // FASE 1: pedir y validar todo. Hasta q se confirma, no se modifica nada
    int id_proveedor = validar_numero_entero_positivo("Id del proveedor: ");
    if(buscar_proveedor_por_id(id_proveedor) == -1)
    {
        cout << "No existe un proveedor activo con ese id" << "\n";
        return;
    }
    Compra nueva;
    nueva.id_compra = siguienteIdCompra;
    nueva.id_proveedor = id_proveedor;

    bool seguir = true;
    while(seguir)
    {
        int id_producto = validar_numero_entero_positivo("Id del producto a comprar: ");
        int indice_producto = buscar_producto_por_id(id_producto);
        if(indice_producto == -1)
        {
            cout << "No existe un producto activo con ese id" << "\n";
        }
        else
        {
            Linea linea;
            linea.id_producto = id_producto;
            linea.cantidad = validar_numero_entero_positivo("Cantidad: ");
            linea.precio_unitario = lista_de_productos[indice_producto].precio_de_compra;
            linea.costo_unitario = linea.precio_unitario;
            nueva.lineas.push_back(linea);
        }
        if(nueva.lineas.empty())
        {
            seguir = confirmacion("La compra todavia no tiene productos. Intentar con otro?");
            if(!seguir)
            {
                cout << "Compra cancelada" << "\n";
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
    cout << "--- Resumen de la compra ---" << "\n";
    for(size_t i = 0; i < nueva.lineas.size(); i++)
    {
        cout << buscar_nombre_producto(nueva.lineas[i].id_producto) << " | "
             << nueva.lineas[i].cantidad << " x " << nueva.lineas[i].precio_unitario << " = "
             << nueva.lineas[i].cantidad * nueva.lineas[i].precio_unitario << "\n";
    }
    cout << "Total: " << total << "\n";

    if(!caja_alcanza(total))
    {
        cout << "La caja no alcanza para esta compra. Disponible: " << calcular_caja() << "\n";
        return;
    }
    if(!confirmacion("Confirmar la compra?"))
    {
        cout << "Compra cancelada" << "\n";
        return;
    }

    // FASE 2: ya esta todo validado, ahora si se modifica
    // Estas llamadas no pueden fallar: el producto, la cantidad y la caja se comprobaron arriba
    siguienteIdCompra++;
    lista_de_compras.push_back(nueva);
    string motivo = "Compra #" + to_string(nueva.id_compra);
    for(size_t i = 0; i < nueva.lineas.size(); i++)
    {
        registrar_entrada(nueva.lineas[i].id_producto, nueva.lineas[i].cantidad, motivo);
    }
    registrar_gasto(motivo, "Compras", total, ORIGEN_COMPRA, nueva.id_compra);
    cout << "Compra registrada correctamente" << "\n";
}

void listar_compras(void)
{
    if(lista_de_compras.empty())
    {
        cout << "No hay compras registradas" << "\n";
        return;
    }
    for(size_t i = 0; i < lista_de_compras.size(); i++)
    {
        int indice_proveedor = buscar_proveedor_por_id(lista_de_compras[i].id_proveedor);
        cout << lista_de_compras[i].id_compra << " | Proveedor: " << lista_de_compras[i].id_proveedor
             << " | Total: " << calcular_total_compra(i) << " | "
             << (lista_de_compras[i].activa ? "Activa" : "Anulada") << "\n";
    }
}

void mostrar_detalle_compra(void)
{
    if(lista_de_compras.empty())
    {
        cout << "No hay compras registradas" << "\n";
        return;
    }
    int id = validar_numero_entero_positivo("Id de la compra: ");
    int indice = buscar_compra_por_id(id);
    if(indice == -1)
    {
        cout << "No existe una compra con ese id" << "\n";
        return;
    }
    cout << "Compra #" << lista_de_compras[indice].id_compra << " | Proveedor: " << lista_de_compras[indice].id_proveedor
         << " | " << (lista_de_compras[indice].activa ? "Activa" : "Anulada") << "\n";
    for(size_t i = 0; i < lista_de_compras[indice].lineas.size(); i++)
    {
        cout << buscar_nombre_producto(lista_de_compras[indice].lineas[i].id_producto) << " | "
             << lista_de_compras[indice].lineas[i].cantidad << " x " << lista_de_compras[indice].lineas[i].precio_unitario << " = "
             << lista_de_compras[indice].lineas[i].cantidad * lista_de_compras[indice].lineas[i].precio_unitario << "\n";
    }
    cout << "Total: " << calcular_total_compra(indice) << "\n";
}

