#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
#include <ctime>
#include "functions.h"
using namespace std;

int main() {
    ofstream archivo1; //archivo para generar los productos en el stock y el informe
    ofstream archivo2; //archivo para generar los productos en la tienda
    archivo1.open("Stock.txt");
    archivo1 << setw(10) << "BASE DE DATOS (Stock)\n"
            << setw(10) << "Producto"
            << setw(10) << "Precio"
            << setw(10) << "Ventas"
            << setw(10) << "Ganancia"
            << setw(10) << "Stock\n";
    archivo2.open("Tienda.txt");
    archivo2 << setw(10) << " TIENDA\n"
            << setw(10) << "Producto"
            << setw(10) << "Precio"
            << setw(10) << "Articulos"
            << setw(16) << "GananciaEsperada\n";
    //Inicializacion de la semilla
    srand(time(NULL));
    //Ya que trabajamos con punteros y sabemos el tam, es mas optimo utilizar matrices dinamicas crudas
    constexpr size_t FILAS = 50000, COLUMNAS = 4;
    int **pBDD = new int*[FILAS];
    LlenarMatriz(pBDD, FILAS, COLUMNAS, archivo1, archivo2);
    archivo2.close();
    archivo1.close();
    archivo1.clear();

    archivo1.open("Informe.txt");
    CrearInforme(archivo1);
    archivo1 << "Ganancias Esperadas:" << SumaGananciasEsperadas << " soles\n";
    archivo1.close();

    BorrarMatriz(pBDD, FILAS);
    return 0;
}