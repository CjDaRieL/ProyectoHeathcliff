#include "menu.h"
#include "datos_prueba.h"
#include "validaciones.h"
#include <iostream>
#include <iomanip>
using namespace std;

int main()
{
    // Los importes se muestran siempre con 2 decimales (se fija una sola vez, vale para todo el programa)
    cout << fixed << setprecision(2);

    // Se pregunta para poder probar tambien los casos sin datos (catalogo vacio, sin ventas...)
    if(confirmacion("Cargar datos de prueba?"))
    {
        cargar_datos_de_prueba();
    }
    menu_principal();
    return 0;
}