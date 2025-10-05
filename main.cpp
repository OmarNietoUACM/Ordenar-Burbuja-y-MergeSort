#include <iostream>
#include <cstdlib>
#include <assert.h>
#include <ctime>

#define M 10000000

using namespace std;


void LlenarArreglo(int *datos, int N);
void ImprimirArreglo(int *datos, int N);
void OrdenarArreglo(int *datos, int N);
void OrdenarMergeSort(int *datos, int N);
void Merge(int *datosL, int NL, int *datosR, int NR, int *datos);



int main()
{
     int *datos;
     clock_t tiempoIni, tiempoFin;

    //Inicializar los numeros pseudo aleatorio
    srand(time(NULL));

    datos = new int[M];
    assert(datos != NULL);

    cout << "Llenando datos..." <<endl;
    LlenarArreglo(datos, M);

    cout << "Los datos son: " <<endl;
    ImprimirArreglo(datos, M);

    cout << "Ordenando los datos ... " <<endl;


    tiempoIni = clock();
    OrdenarArreglo(datos, M);
    tiempoFin = clock();

    double duracion = ((double)(tiempoFin - tiempoIni))/CLOCKS_PER_SEC; //CLK_TCK

    cout << "Tiempo que tarda el algoritmo de la burbuja: " << duracion <<endl;
    cout << "CLOCKS_PER_SEC: " << CLOCKS_PER_SEC <<endl;
    cout << "CLK_TCK: " << CLK_TCK <<endl;




    tiempoIni = clock();
    OrdenarMergeSort(datos, M);
    tiempoFin = clock();

    cout << "Los datos ordenados son: " <<endl;
    ImprimirArreglo(datos, M);

    duracion = ((double)(tiempoFin - tiempoIni))/CLOCKS_PER_SEC; //CLK_TCK

    cout << "Tiempo que tarda el algoritmo mergesort: " << duracion <<endl;
    cout << "CLOCKS_PER_SEC: " << CLOCKS_PER_SEC <<endl;
    cout << "CLK_TCK: " << CLK_TCK <<endl;


    delete[] datos;

    cin.get();

    return 0;
}



void OrdenarMergeSort(int *datos, int N)
{
    int *datosL = NULL;
    int *datosR = NULL;
    int NL = N/2;
    int NR = N - N/2;
    //caso base
    if (N == 1 ) return;

    datosL = new int[NL];
    assert(datosL!= NULL);
    //Copiar a datos1 <-- datos[ini: mitad]
    //copiarDatos(datos, N, datosL, 0, N/2);
    memcpy(datosL, datos, NL*sizeof(int));


    datosR = new int[NR];
    assert(datosR!= NULL);
    //Copiar a datos2 <-- datos[mitad+1: fin]
    //copiarDatos(datos, N, datosR, N/2 +1, N-N/2);
    //memcpy((datosR + NL), datos, NR); // <--- ERROR
    memcpy(datosR, (datos+NL), NR*sizeof(int)); // <--- CORRECCIÖN

    //
    OrdenarMergeSort(datosL, NL);

    //
    OrdenarMergeSort(datosR, NR);

    Merge(datosL, NL, datosR, NR, datos);

    delete[] datosL;
    delete[] datosR;
}


void copiarDatos(int *datos, int N, int *datosDst, int ini, int numElem)
{
    for(int i = ini; i<=numElem; i++)
    {
        datosDst[i - ini] = datos[i];
    }
}

void Merge(int *datosL, int NL, int *datosR, int NR, int *datos)
{
    int i = 0, j = 0, k = 0;

    while ((i<NL) && (j<NR))
    {
        if (datosL[i] < datosR[j])
            datos[k++] = datosL[i++];
        else
            datos[k++] = datosR[j++];
    }

    while (i<NL)
        datos[k++] = datosL[i++];
    while (j<NR)
        datos[k++] = datosR[j++];
}

//Ordenamiento de la Burbuja
void OrdenarArreglo(int *datos, int N)
{
    int tmp;
    for (int j=0; j<N; j++)
    {
        for (int i=0; i<N-1-j; i++)
        {
            if (datos[i] < datos[i+1])
            {
                tmp = datos[i];
                datos[i] = datos[i+1];
                datos[i+1] = tmp;
            }
        }
    }
}


void LlenarArreglo(int *datos, int N)
{
    for (int i=0; i<N; i++)
    {
        datos[i] = rand();
    }
}

void ImprimirArreglo(int *datos, int N)
{
    int N2 = min(N, 1000);
     for (int i=0; i<N2; i++)
    {
        cout << datos[i] << endl;;
    }
}
