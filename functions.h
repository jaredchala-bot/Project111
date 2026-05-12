#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

//variables globales
extern pair<int,int> ProdVentaMenor, ProdVentaMayor, ProdGananciaMayor;
extern int ProdPrecios40a60, StockOriginal;
extern long long SumaProdVentasMas60, SumaGananciasEsperadas;

//funciones principales
void LlenarBaseDeDatos(int *pFil, ofstream &archivo, int num);
void LlenarTienda(int *pFil, ofstream &archivo, int num);
void LlenarVariablesGlobales(int *pFil, int num);
void LlenarMatriz(int **pMatriz, size_t filas, size_t columnas, ofstream &archivo1, ofstream &archivo2);
void BorrarMatriz(int **pMatriz, size_t filas);
void CrearInforme(ofstream &archivo);

#endif