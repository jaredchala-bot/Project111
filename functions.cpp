#include <iostream>
#include <iomanip>
#include "functions.h"
using namespace std;

//variables globales
pair<int,int> ProdVentaMenor = {0,101}, ProdVentaMayor = {0,0}, ProdGananciaMayor = {0,0};
int ProdPrecios40a60=0, StockOriginal=140;
long long SumaProdVentasMas60=0, SumaGananciasEsperadas=0;

void LlenarBaseDeDatos(int *pFil, ofstream &archivo, int num) {
    archivo << setw(10) << num+1
            << setw(10) << pFil[0] //precio
            << setw(10) << pFil[1] //ventas
            << setw(10) << pFil[2] //ganancia
            << setw(10) << pFil[3] //stock
            << '\n';
}

void LlenarTienda(int *pFil, ofstream &archivo, int num) {
    int NuevoPrecioAux = static_cast<int>(pFil[0]*0.9);
    int GananciaAux= NuevoPrecioAux*pFil[3];
    archivo << setw(10) << num+1 
            << setw(10) << NuevoPrecioAux
            << setw(10) << pFil[3] //articulos
            << setw(16) << GananciaAux
            << '\n';
    SumaGananciasEsperadas+=GananciaAux;
}

void LlenarVariablesGlobales(int *pFil, int num) {
        if (pFil[1]<ProdVentaMenor.second) { 
            ProdVentaMenor.first = num;
            ProdVentaMenor.second = pFil[1];
        }
        if (pFil[1]>ProdVentaMayor.second) { 
            ProdVentaMayor.first = num;
            ProdVentaMayor.second = pFil[1];
        }
        if (pFil[1]>60) SumaProdVentasMas60 += pFil[2];
        if (pFil[0]>=40 && pFil[0]<=60) ProdPrecios40a60++;
        if (pFil[2]>ProdGananciaMayor.second) { 
            ProdGananciaMayor.first = num;
            ProdGananciaMayor.second = pFil[2];
        }
}
void LlenarMatriz(int **pMatriz, size_t filas, size_t columnas, ofstream &archivo1, ofstream &archivo2) {
    for (size_t i=0;i<filas;++i) {
        pMatriz[i] = new int[columnas];

        pMatriz[i][0] = (rand()%7 + 2)*10; //precio
        pMatriz[i][1] = rand()%51 + 50; //ventas
        pMatriz[i][2] = pMatriz[i][0]*pMatriz[i][1]; //ganancias (esto es necesario para calcular ProdGananciaMayor)
        pMatriz[i][3] = StockOriginal - pMatriz[i][1];
        LlenarVariablesGlobales(pMatriz[i], i);
        LlenarBaseDeDatos(pMatriz[i], archivo1, i);
        if (pMatriz[i][3]>70) LlenarTienda(pMatriz[i], archivo2, i);
    }
}

void BorrarMatriz(int **pMatriz, size_t filas) {
    for (size_t i=0;i<filas;++i) delete [] pMatriz[i];
    delete [] pMatriz;
}

void CrearInforme(ofstream &archivo) {
    archivo << setw(10) << "INFORME\n"
            << "Producto con mayor venta:\n"
            << "Nº " << ProdVentaMayor.first + 1 << ": " << ProdVentaMayor.second << " ventas\n\n"
            << "Producto con menor venta:\n"
            << "Nº " << ProdVentaMenor.first + 1 << ": " << ProdVentaMenor.second << " ventas\n\n"
            << "Cantidad de productos vendidos cuyos precios esten entre 40 y 60 Soles:\n" 
            << ProdPrecios40a60 << " productos\n\n"
            << "Ganancia total de productos cuyas venta es mayor que 60 unidades:\n"
            << SumaProdVentasMas60 << " soles\n\n"
            << "Producto que genero la mayor ganancia: "
            << "Nº " << ProdGananciaMayor.first + 1<< ": " << ProdGananciaMayor.second << " soles\n\n";
}