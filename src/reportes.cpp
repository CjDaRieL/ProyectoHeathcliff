#include "reportes.h"
#include "finanzas.h"
#include <iostream>

// ---------- Auxiliares (static: solo se usan dentro de este archivo) ----------

// Devuelve la posicion del producto en lista_de_productos, este activo o eliminado.
// Se necesita porq un producto eliminado sigue en el vector y puede aparecer en ventas viejas.
// Devuelve -1 si no existe
static int indice_producto_con_eliminados(int id_producto)
{
    for(size_t i = 0; i < lista_de_productos.size(); i++)
    {
        if(lista_de_productos[i].id == id_producto)
        {
            return i;
        }
    }
    return -1;
}

// Nombre del producto en esa posicion, avisando si fue eliminado
static string nombre_con_estado(int indice)
{
    if(lista_de_productos[indice].activo)
    {
        return lista_de_productos[indice].nombre_del_producto;
    }
    return lista_de_productos[indice].nombre_del_producto + " (eliminado)";
}

// Suma cantidad * precio_unitario de unas lineas
static double total_de_lineas(vector<Linea> lineas)
{
    double total = 0;
    for(size_t i = 0; i < lineas.size(); i++)
    {
        total += lineas[i].cantidad * lineas[i].precio_unitario;
    }
    return total;
}

static int contar_ventas_activas(void)
{
    int cantidad = 0;
    for(size_t i = 0; i < lista_de_ventas.size(); i++)
    {
        if(lista_de_ventas[i].activa)
        {
            cantidad++;
        }
    }
    return cantidad;
}

// Recorre las ventas ACTIVAS (las anuladas no cuentan) y acumula, por cada producto
// (misma posicion q en lista_de_productos): unidades vendidas, importe generado y costo de lo vendido.
// Los vectores se pasan por referencia (&): la funcion los llena y el q la llama ve los cambios
static void acumular_ventas(vector<int>& unidades, vector<double>& importes, vector<double>& costos)
{
    unidades.assign(lista_de_productos.size(), 0);
    importes.assign(lista_de_productos.size(), 0.0);
    costos.assign(lista_de_productos.size(), 0.0);

    for(size_t v = 0; v < lista_de_ventas.size(); v++)
    {
        if(lista_de_ventas[v].activa)
        {
            for(size_t l = 0; l < lista_de_ventas[v].lineas.size(); l++)
            {
                Linea linea = lista_de_ventas[v].lineas[l];
                int indice = indice_producto_con_eliminados(linea.id_producto);
                if(indice != -1)
                {
                    unidades[indice] += linea.cantidad;
                    importes[indice] += linea.cantidad * linea.precio_unitario;
                    costos[indice] += linea.cantidad * linea.costo_unitario;
                }
            }
        }
    }
}

// ---------- Reportes (RF-37 a RF-44) ----------

void mostrar_resumen_general(void)
{
    int productos = 0;
    int unidades = 0;
    for(size_t i = 0; i < lista_de_productos.size(); i++)
    {
        if(lista_de_productos[i].activo)
        {
            productos++;
            unidades += lista_de_productos[i].cantidad_disponible_actual;
        }
    }
    int compras = 0;
    for(size_t i = 0; i < lista_de_compras.size(); i++)
    {
        if(lista_de_compras[i].activa)
        {
            compras++;
        }
    }
    int ventas = contar_ventas_activas();
    int ventas_anuladas = lista_de_ventas.size() - ventas;
    double ingresos = calcular_total_ingresos();
    double gastos = calcular_total_gastos();

    cout << "--- RESUMEN GENERAL ---" << "\n";
    cout << "Productos registrados: " << productos << "\n";
    cout << "Unidades en inventario: " << unidades << "\n";
    cout << "Ventas realizadas: " << ventas << " (anuladas: " << ventas_anuladas << ")" << "\n";
    cout << "Compras realizadas: " << compras << "\n";
    cout << "Ingresos: " << ingresos << "\n";
    cout << "Gastos: " << gastos << "\n";
    cout << "Balance: " << ingresos - gastos << "\n";
}

void mostrar_promedio_precios(void)
{
    double suma = 0;
    int cantidad = 0;
    for(size_t i = 0; i < lista_de_productos.size(); i++)
    {
        if(lista_de_productos[i].activo)
        {
            suma += lista_de_productos[i].precio_de_venta;
            cantidad++;
        }
    }
    if(cantidad == 0)
    {
        cout << "No hay productos registrados para calcular el promedio" << "\n";
        return;
    }
    cout << "Precio de venta promedio (" << cantidad << " productos): " << suma / cantidad << "\n";
}

void mostrar_promedio_ventas(void)
{
    double suma = 0;
    int cantidad = 0;
    for(size_t i = 0; i < lista_de_ventas.size(); i++)
    {
        if(lista_de_ventas[i].activa)
        {
            suma += total_de_lineas(lista_de_ventas[i].lineas);
            cantidad++;
        }
    }
    if(cantidad == 0)
    {
        cout << "No hay ventas realizadas, no existen datos para calcular el promedio" << "\n";
        return;
    }
    cout << "Importe promedio de las ventas (" << cantidad << " ventas): " << suma / cantidad << "\n";
}

void mostrar_producto_mas_vendido(void)
{
    vector<int> unidades;
    vector<double> importes;
    vector<double> costos;
    acumular_ventas(unidades, importes, costos);

    int maximo = 0;
    for(size_t i = 0; i < unidades.size(); i++)
    {
        if(unidades[i] > maximo)
        {
            maximo = unidades[i];
        }
    }
    if(maximo == 0)
    {
        cout << "No hay ventas realizadas, no hay producto mas vendido" << "\n";
        return;
    }
    // Se muestran todos los q empaten en el maximo
    cout << "--- PRODUCTO MAS VENDIDO ---" << "\n";
    for(size_t i = 0; i < unidades.size(); i++)
    {
        if(unidades[i] == maximo)
        {
            cout << nombre_con_estado(i) << " | " << unidades[i] << " unidades | Importe: " << importes[i] << "\n";
        }
    }
}

void mostrar_ventas_por_producto(void)
{
    vector<int> unidades;
    vector<double> importes;
    vector<double> costos;
    acumular_ventas(unidades, importes, costos);

    int mostrados = 0;
    cout << "--- VENTAS POR PRODUCTO ---" << "\n";
    for(size_t i = 0; i < unidades.size(); i++)
    {
        if(unidades[i] > 0)
        {
            cout << nombre_con_estado(i) << " | " << unidades[i] << " unidades | Importe: " << importes[i] << "\n";
            mostrados++;
        }
    }
    if(mostrados == 0)
    {
        cout << "No hay ventas realizadas" << "\n";
    }
}

void mostrar_ranking(void)
{
    vector<int> unidades;
    vector<double> importes;
    vector<double> costos;
    acumular_ventas(unidades, importes, costos);

    // orden guarda las posiciones de los productos vendidos; luego se ordena (seleccion)
    vector<int> orden;
    for(size_t i = 0; i < unidades.size(); i++)
    {
        if(unidades[i] > 0)
        {
            orden.push_back(i);
        }
    }
    if(orden.empty())
    {
        cout << "No hay ventas realizadas, no hay ranking" << "\n";
        return;
    }
    // De mayor a menor por unidades; si empatan, gana el q genero mas importe
    for(size_t i = 0; i < orden.size(); i++)
    {
        size_t mejor = i;
        for(size_t j = i + 1; j < orden.size(); j++)
        {
            bool mas_unidades = unidades[orden[j]] > unidades[orden[mejor]];
            bool empate_con_mas_importe = unidades[orden[j]] == unidades[orden[mejor]] && importes[orden[j]] > importes[orden[mejor]];
            if(mas_unidades || empate_con_mas_importe)
            {
                mejor = j;
            }
        }
        int auxiliar = orden[i];
        orden[i] = orden[mejor];
        orden[mejor] = auxiliar;
    }

    cout << "--- RANKING DE PRODUCTOS (por unidades vendidas) ---" << "\n";
    for(size_t i = 0; i < orden.size(); i++)
    {
        int p = orden[i];
        cout << i + 1 << ". " << nombre_con_estado(p) << " | " << unidades[p] << " unidades | Importe: " << importes[p] << "\n";
    }
}

void mostrar_estadisticas_inventario(void)
{
    int agotados = 0;
    int bajos = 0;
    int disponibles = 0;
    for(size_t i = 0; i < lista_de_productos.size(); i++)
    {
        if(lista_de_productos[i].activo)
        {
            int cantidad = lista_de_productos[i].cantidad_disponible_actual;
            if(cantidad == 0)
            {
                agotados++;
            }
            else if(cantidad < UMBRAL_BAJO_STOCK)
            {
                bajos++;
            }
            else
            {
                disponibles++;
            }
        }
    }
    if(agotados + bajos + disponibles == 0)
    {
        cout << "No hay productos registrados" << "\n";
        return;
    }
    cout << "--- ESTADISTICAS DE INVENTARIO ---" << "\n";
    cout << "Agotados (0 unidades): " << agotados << "\n";
    cout << "Con existencias bajas (menos de " << UMBRAL_BAJO_STOCK << "): " << bajos << "\n";
    cout << "Disponibles: " << disponibles << "\n";
}

void mostrar_informe_rentabilidad(void)
{
    vector<int> unidades;
    vector<double> importes;
    vector<double> costos;
    acumular_ventas(unidades, importes, costos);

    double ingresos_por_ventas = 0;
    double costo_vendido = 0;
    for(size_t i = 0; i < importes.size(); i++)
    {
        ingresos_por_ventas += importes[i];
        costo_vendido += costos[i];
    }
    if(contar_ventas_activas() == 0)
    {
        cout << "No hay ventas realizadas, no se puede calcular la rentabilidad" << "\n";
        return;
    }
    double ganancia = ingresos_por_ventas - costo_vendido;

    cout << "--- INFORME DE RENTABILIDAD ---" << "\n";
    cout << "Ingresos por ventas: " << ingresos_por_ventas << "\n";
    cout << "Costo de lo vendido: " << costo_vendido << "\n";
    cout << "Ganancia estimada: " << ganancia << "\n";
    if(ingresos_por_ventas > 0)
    {
        cout << "Margen: " << ganancia / ingresos_por_ventas * 100 << "%" << "\n";
    }
    cout << "Criterio: ganancia = ingresos de las ventas activas - costo de compra de las unidades vendidas." << "\n";
    cout << "Se usa el precio y el costo q tenia cada producto en el momento de la venta." << "\n";
    cout << "Las ventas anuladas no cuentan y no se restan otros gastos (sueldos, compras de stock, etc.)." << "\n";
}