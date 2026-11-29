#include <limits>
#include <bits/stdc++.h>
#include <climits>
#include <cctype>

#include "validaciones.h"

// leer linea y retornarla
static string leer_linea(string mensaje)
{
    cout << mensaje;
    string linea_pedida;
    getline(cin, linea_pedida);
    return linea_pedida;
}

int validar_numero_en_rango(string mensaje, int minimo, int maximo)
{
    int n;
    while (true)
    {
        string numero = leer_linea(mensaje);
        try
        {
            size_t pos;
            n = stoi(numero, &pos);
            if(n <= maximo && n >= minimo && pos == numero.size())
            {
                return n;
            }
        }
        catch(...)
        {
            cout << "Numero Invalido!!" << "\n";
            continue;
        }
        cout << "Numero Invalido!! " << "Introduce un numero entre " << minimo << " y " << maximo << "\n";
    } 
}

int validar_numero_entero_positivo(string mensaje)
{
    int entero = validar_numero_en_rango(mensaje, 1, INT_MAX);
    return entero;
}

double validar_decimal_positivo(string mensaje)
{
    double n;
    while (true)
    {
        string numero = leer_linea(mensaje);
        try
        {
            size_t pos;
            n = stod(numero, &pos);
            if(n >= 0 && pos == numero.size())
            {
                return n;
            }
        }
        catch(...)
        {
            cout << "Numero Invalido!! Ejemplo de numero valido(12.5)" << "\n";
            continue;
        }
        cout << "Numero Invalido!! " << "Introduce un numero mayor o igual que 0. Ejemplo de numero valido(12.5) " << "\n";
    } 
}

string validar_texto_no_vacio(string mensaje)
{
    while (true)
    {
        string texto = leer_linea(mensaje);
        if(!texto.empty())
        {
            for(size_t i = 0; i < texto.size(); i++)
            {
                if(!isspace((unsigned char)texto[i]))     //unsigned char para q admita tildes 
                {
                    return texto;
                }
            } 
        }
        cout << "(Texto vacio)" << "\n";
    }
}

bool confirmacion(string mensaje)
{
    while(true)
    {
        string respuesta = leer_linea(mensaje  + " (si/no): ");
        for(size_t i = 0; i < respuesta.size(); i++)
        {
            respuesta[i] = tolower((unsigned char)respuesta[i]);
        }
        if(respuesta == "si" || respuesta == "yes" || respuesta == "y" || respuesta == "s")
        {
            return true;
        }
        else if(respuesta == "no" || respuesta == "n")
        {
            return false;
        }
        cout << "Respuesta invalida. Por favor, Afirme con: si, y o yes, Niegue con: no, n" << "\n";
    }
}