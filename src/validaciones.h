#ifndef VALIDACIONES_H
#define VALIDACIONES_H

#include <string>
using namespace std;

// pide un entero positivo hasta q cumpla las condiciones y lo retorna
int validar_numero_entero_positivo(string mensaje);         
// pide un entero positivo hasta q este en el rango dado y lo retorna
int validar_numero_en_rango(string mensaje, int minimo, int maximo);
// pide un decimal positivo hasta q cumpla las condiciones y lo retorna
double validar_decimal_positivo(string mensaje);
// pide un texto no vacio hasta q cumpla las condiciones y lo retorna
string validar_texto_no_vacio(string mensaje);

//aceptar solo respuestas validas(si y no con sus case), devuelve true para si y false para no (respuestas validas:  no, n, si, y o yes)
bool confirmacion(string mensaje);

#endif