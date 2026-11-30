#include "menu.h"
#include "productos.h"
#include "inventario.h"
#include "compras.h"
#include "ventas.h"
#include "finanzas.h"
#include "reportes.h"
#include "validaciones.h"
#include <iostream>

// Los submenus son static: solo menu_principal necesita verlos desde afuera

static void menu_productos(void)
{
    int opcion = -1;
    while(opcion != 0)
    {
        cout << "\n--- PRODUCTOS ---" << "\n";
        cout << "1. Registrar producto" << "\n";
        cout << "2. Listar productos" << "\n";
        cout << "3. Buscar por id" << "\n";
        cout << "4. Buscar por nombre" << "\n";
        cout << "5. Modificar producto" << "\n";
        cout << "6. Eliminar producto" << "\n";
        cout << "7. Filtrar por categoria" << "\n";
        cout << "8. Filtrar por precio" << "\n";
        cout << "0. Volver" << "\n";
        opcion = validar_numero_en_rango("Opcion: ", 0, 8);
        switch(opcion)
        {
            case 1:
                registrar_producto();
                break;
            case 2:
                listar_todos_los_productos();
                break;
            case 3:
            {
                int id = validar_numero_entero_positivo("Id del producto: ");
                int indice = buscar_producto_por_id(id);
                if(indice == -1)
                {
                    cout << "No existe un producto activo con ese id" << "\n";
                }
                else
                {
                    imprimir_producto(indice);
                }
                break;
            }
            case 4:
                buscar_producto_por_nombre(validar_texto_no_vacio("Nombre del producto: "));
                break;
            case 5:
                modificar_producto();
                break;
            case 6:
                eliminar_producto();
                break;
            case 7:
                filtrar_producto_por_categoria(validar_texto_no_vacio("Categoria: "));
                break;
            case 8:
            {
                double minimo = validar_decimal_positivo("Precio minimo: ");
                double maximo = validar_decimal_positivo("Precio maximo: ");
                filtrar_producto_por_precio(minimo, maximo);
                break;
            }
        }
    }
}

static void menu_inventario(void)
{
    int opcion = -1;
    while(opcion != 0)
    {
        cout << "\n--- INVENTARIO ---" << "\n";
        cout << "1. Consultar existencias" << "\n";
        cout << "2. Registrar entrada de mercancia" << "\n";
        cout << "3. Registrar salida de mercancia" << "\n";
        cout << "4. Alerta de bajo inventario" << "\n";
        cout << "5. Producto mas y menos abundante" << "\n";
        cout << "6. Valor del inventario" << "\n";
        cout << "7. Historial de movimientos" << "\n";
        cout << "0. Volver" << "\n";
        opcion = validar_numero_en_rango("Opcion: ", 0, 7);
        switch(opcion)
        {
            case 1:
                consultar_existencias();
                break;
            case 2:
                registrar_entrada_mercancia();
                break;
            case 3:
                registrar_salida_mercancia();
                break;
            case 4:
                mostrar_bajo_stock();
                break;
            case 5:
                mostrar_mas_y_menos_abundante();
                break;
            case 6:
                cout << "Valor total del inventario: " << calcular_valor_inventario() << "\n";
                break;
            case 7:
                mostrar_historial_movimientos();
                break;
        }
    }
}

static void menu_compras(void)
{
    int opcion = -1;
    while(opcion != 0)
    {
        cout << "\n--- COMPRAS ---" << "\n";
        cout << "1. Registrar compra" << "\n";
        cout << "2. Listar compras" << "\n";
        cout << "3. Detalle de una compra" << "\n";
        cout << "0. Volver" << "\n";
        opcion = validar_numero_en_rango("Opcion: ", 0, 3);
        switch(opcion)
        {
            case 1:
                registrar_compra();
                break;
            case 2:
                listar_compras();
                break;
            case 3:
                mostrar_detalle_compra();
                break;
        }
    }
}

static void menu_ventas(void)
{
    int opcion = -1;
    while(opcion != 0)
    {
        cout << "\n--- VENTAS ---" << "\n";
        cout << "1. Registrar venta" << "\n";
        cout << "2. Listar ventas" << "\n";
        cout << "3. Detalle de una venta" << "\n";
        cout << "4. Anular venta" << "\n";
        cout << "0. Volver" << "\n";
        opcion = validar_numero_en_rango("Opcion: ", 0, 4);
        switch(opcion)
        {
            case 1:
                registrar_venta();
                break;
            case 2:
                listar_ventas();
                break;
            case 3:
                mostrar_detalle_venta();
                break;
            case 4:
                anular_venta();
                break;
        }
    }
}

static void menu_finanzas(void)
{
    int opcion = -1;
    while(opcion != 0)
    {
        cout << "\n--- FINANZAS ---" << "\n";
        cout << "1. Registrar ingreso" << "\n";
        cout << "2. Registrar gasto" << "\n";
        cout << "3. Consultar balance" << "\n";
        cout << "4. Consultar caja" << "\n";
        cout << "0. Volver" << "\n";
        opcion = validar_numero_en_rango("Opcion: ", 0, 4);
        switch(opcion)
        {
            case 1:
                registrar_ingreso_manual();
                break;
            case 2:
                registrar_gasto_manual();
                break;
            case 3:
                mostrar_balance();
                break;
            case 4:
                mostrar_caja();
                break;
        }
    }
}

static void menu_reportes(void)
{
    int opcion = -1;
    while(opcion != 0)
    {
        cout << "\n--- REPORTES ---" << "\n";
        cout << "1. Resumen general" << "\n";
        cout << "2. Promedio de precios" << "\n";
        cout << "3. Promedio de ventas" << "\n";
        cout << "4. Producto mas vendido" << "\n";
        cout << "5. Ventas por producto" << "\n";
        cout << "6. Ranking de productos" << "\n";
        cout << "7. Estadisticas de inventario" << "\n";
        cout << "8. Informe de rentabilidad" << "\n";
        cout << "0. Volver" << "\n";
        opcion = validar_numero_en_rango("Opcion: ", 0, 8);
        switch(opcion)
        {
            case 1:
                mostrar_resumen_general();
                break;
            case 2:
                mostrar_promedio_precios();
                break;
            case 3:
                mostrar_promedio_ventas();
                break;
            case 4:
                mostrar_producto_mas_vendido();
                break;
            case 5:
                mostrar_ventas_por_producto();
                break;
            case 6:
                mostrar_ranking();
                break;
            case 7:
                mostrar_estadisticas_inventario();
                break;
            case 8:
                mostrar_informe_rentabilidad();
                break;
        }
    }
}

// Administracion agrupa proveedores y clientes
static void menu_administracion(void)
{
    int opcion = -1;
    while(opcion != 0)
    {
        cout << "\n--- ADMINISTRACION ---" << "\n";
        cout << "1. Registrar proveedor" << "\n";
        cout << "2. Listar proveedores" << "\n";
        cout << "3. Buscar proveedor por nombre" << "\n";
        cout << "4. Registrar cliente" << "\n";
        cout << "5. Listar clientes" << "\n";
        cout << "0. Volver" << "\n";
        opcion = validar_numero_en_rango("Opcion: ", 0, 5);
        switch(opcion)
        {
            case 1:
                registrar_proveedor();
                break;
            case 2:
                listar_proveedores();
                break;
            case 3:
                buscar_proveedor_por_nombre(validar_texto_no_vacio("Nombre del proveedor: "));
                break;
            case 4:
                registrar_cliente();
                break;
            case 5:
                listar_clientes();
                break;
        }
    }
}

void menu_principal(void)
{
    int opcion = -1;
    while(opcion != 0)
    {
        cout << "\n===== EL GRAN ALMACEN DE CUMBRES BORRASCOSAS =====" << "\n";
        cout << "1. Productos" << "\n";
        cout << "2. Inventario" << "\n";
        cout << "3. Compras" << "\n";
        cout << "4. Ventas" << "\n";
        cout << "5. Finanzas" << "\n";
        cout << "6. Reportes" << "\n";
        cout << "7. Administracion" << "\n";
        cout << "0. Salir" << "\n";
        opcion = validar_numero_en_rango("Opcion: ", 0, 7);
        switch(opcion)
        {
            case 1:
                menu_productos();
                break;
            case 2:
                menu_inventario();
                break;
            case 3:
                menu_compras();
                break;
            case 4:
                menu_ventas();
                break;
            case 5:
                menu_finanzas();
                break;
            case 6:
                menu_reportes();
                break;
            case 7:
                menu_administracion();
                break;
        }
    }
    cout << "Hasta pronto. Recuerda q los datos se pierden al cerrar el programa" << "\n";
}