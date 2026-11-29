#include "finanzas.h"
#include "validaciones.h"
#include <iostream>

// Guarda una transaccion en la caja (se reutiliza en ingresos y gastos)
static void guardar_transaccion(bool es_ingreso, int origen, int id_operacion, string concepto, string categoria, double importe)
{
    Transaccion nueva;
    nueva.id_transaccion = siguienteIdTransaccion;
    siguienteIdTransaccion++;
    nueva.es_ingreso = es_ingreso;
    nueva.origen = origen;
    nueva.id_operacion = id_operacion;
    nueva.concepto = concepto;
    nueva.categoria = categoria;
    nueva.importe = importe;
    lista_de_transacciones.push_back(nueva);
}

// Pide un importe hasta q sea mayor q 0 (validar_decimal_positivo acepta el 0 y un importe de 0 no tiene sentido)
static double pedir_importe(string mensaje)
{
    while(true)
    {
        double importe = validar_decimal_positivo(mensaje);
        if(importe > 0)
        {
            return importe;
        }
        cout << "El importe tiene q ser mayor q 0" << "\n";
    }
}

double calcular_total_ingresos(void)
{
    double total = 0;
    for(size_t i = 0; i < lista_de_transacciones.size(); i++)
    {
        if(lista_de_transacciones[i].activa && lista_de_transacciones[i].es_ingreso)
        {
            total += lista_de_transacciones[i].importe;
        }
    }
    return total;
}

double calcular_total_gastos(void)
{
    double total = 0;
    for(size_t i = 0; i < lista_de_transacciones.size(); i++)
    {
        if(lista_de_transacciones[i].activa && !lista_de_transacciones[i].es_ingreso)
        {
            total += lista_de_transacciones[i].importe;
        }
    }
    return total;
}

double calcular_caja(void)
{
    return calcular_total_ingresos() - calcular_total_gastos();
}

bool caja_alcanza(double importe)
{
    return calcular_caja() >= importe;
}

bool registrar_ingreso(string concepto, double importe, int origen, int id_operacion)
{
    if(importe <= 0)
    {
        return false;
    }
    guardar_transaccion(true, origen, id_operacion, concepto, "", importe);
    return true;
}

bool registrar_gasto(string concepto, string categoria, double importe, int origen, int id_operacion)
{
    if(importe <= 0 || !caja_alcanza(importe))
    {
        return false;
    }
    guardar_transaccion(false, origen, id_operacion, concepto, categoria, importe);
    return true;
}

void anular_transacciones_de_operacion(int origen, int id_operacion)
{
    for(size_t i = 0; i < lista_de_transacciones.size(); i++)
    {
        if(lista_de_transacciones[i].activa && lista_de_transacciones[i].origen == origen && lista_de_transacciones[i].id_operacion == id_operacion)
        {
            lista_de_transacciones[i].activa = false;
        }
    }
}

void registrar_ingreso_manual(void)
{
    string concepto = validar_texto_no_vacio("Concepto del ingreso: ");
    double importe = pedir_importe("Importe: ");
    if(registrar_ingreso(concepto, importe, ORIGEN_MANUAL, 0))
    {
        cout << "Ingreso registrado correctamente" << "\n";
    }
    else
    {
        cout << "No se pudo registrar el ingreso" << "\n";
    }
}

void registrar_gasto_manual(void)
{
    string concepto = validar_texto_no_vacio("Concepto del gasto: ");
    string categoria = validar_texto_no_vacio("Categoria del gasto: ");
    double importe = pedir_importe("Importe: ");
    if(!caja_alcanza(importe))
    {
        cout << "La caja no alcanza. Disponible: " << calcular_caja() << "\n";
        return;
    }
    if(registrar_gasto(concepto, categoria, importe, ORIGEN_MANUAL, 0))
    {
        cout << "Gasto registrado correctamente" << "\n";
    }
    else
    {
        cout << "No se pudo registrar el gasto" << "\n";
    }
}

void mostrar_balance(void)
{
    double ingresos = calcular_total_ingresos();
    double gastos = calcular_total_gastos();
    cout << "Total de ingresos: " << ingresos << "\n";
    cout << "Total de gastos: " << gastos << "\n";
    cout << "Balance: " << ingresos - gastos << "\n";
}

void mostrar_caja(void)
{
    cout << "Dinero disponible en caja: " << calcular_caja() << "\n";
}
