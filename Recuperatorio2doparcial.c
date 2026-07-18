/* La Empresa Corrientes Transportadora S.A.se dedica a la prestación de servicios dc mensajería y paquetería. Desea controlar los viajes realizados por sus 25 vehículos,
 para lo cual se ingresan los datos de dichos vehículos:
•	Código de vehículo (entero, entre 1001y 1025).
•	Capacidad máxima en kilos a transportar (real, entre 100 y 10000)
En un segundo lote de datos se ingresan por cada viaje realizado en el mes, el siguiente detalle:
•	Código de vehículo.
•	Peso total de la mercadería transportada (real, mayor a0).
Se debe rechazar el viaje cuando se supere cl máximo de cada vehículo. Dentro del mes un vehículo puede hacer varios viajes, uno o ninguno. La finalización de la carga es código de vehículo igual a cero.
Se pide:
a.	Informar la cantidad de viajes rechazados por cada uno de los vehículos (Función
b.	Informar los kilos transportado por cada vehículo con el siguiente diseño (Función)

CÓDIGO DE VEHÍCULO                                                    KILOS TRANSPORTADOS

c.	Informar el código de vehículo que ha realizado la menor cantidad de viajes, dentro de los vehículos que han realizado viajes. Si hay más de uno, informarlos a todos (función).
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#define TAM 25

int busqueda(int[], int, int);
int EstaDentroDelRangoint(int, int);
float EstaDentroDelRangofloat(int, int);
int leeryvalidar(int, int, int);
float ingrMayorAfloat(int);
void MostrarPuntoA(int[], int[], int);
void MostrarPuntoB(int[], float[], int);
void MostrarPuntoC(int[], int[], int, int);

int main(){
    int vcodvehiculo[TAM={0}, vRealizados[TAM]={0}, vRechazados[TAM]={0};
    float vCapacidadMax[TAM], vKilosTransportados[TAM]={0};
/*==============================Variables Auxiliares=======================================*/
    int i, codigovehiculo, pos, menorcantidad;
    float capacidad, kilos;
    bool band=true;

    //PRIMERA CARGA
    i=0;
    while(i<TAM){
        printf("Ingrese el codigo del vehiculo (1001 - 1025)\n");
        codigovehiculo=EstaDentroDelRangoint(1001, 1025);
        pos=busqueda(vcodvehiculo, TAM, codigovehiculo);
        if(pos!=-1){
            printf("\n codigo ya repetido, intente con otro (1001 - 1025)");
        }
        else{
            printf("\nIngrese la capacidad maxima de kilos a transportar");
            capacidad=EstaDentroDelRangofloat(100, 10000);
            vcodvehiculo[codigovehiculo-1001]=codigovehiculo;
            vCapacidadMax[codigovehiculo-1001]=capacidad;
            i++;
        }
    }

    //SEGUNDA CARGA

    printf("\nIngrese el codigo de vehiculo (1001 - 1025)");
    codigovehiculo=leeryvalidar(1001, 1025, 0);
    while(codigovehiculo!=0){
        printf("\nIngrese la cantidad de kilos a transportar");
        kilos=ingrMayorAfloat(0);
        if(vCapacidadMax[codigovehiculo-1001]<kilos){
            printf("\nViaje rechazado, el vehiculo no posee capacidad para ese peso");
            vRechazados[codigovehiculo-1001]++;
        }
        else{
            printf("\nviaje aceptado");
            vRealizados[codigovehiculo-1001]++;
            vKilosTransportados[codigovehiculo-1001]+=kilos;
        }
        //Volvemos a pedir los datos
        printf("\nIngrese el codigo de vehiculo (1001 - 1025)");
        codigovehiculo=leeryvalidar(1001, 1025, 0);
    }
    system("cls");

    //RESULTADOS
    //PUNTO A
    printf("\nCantidad de viajes rechazados por vehiculo:");
    printf("\n Codigo de vehiculo \t Viajes Rechazados");
    MostrarPuntoA(vcodvehiculo, vRechazados, TAM);

    //PUNTO B
    printf("\nCODIGO DE VEHICULO \t KILOS TRANSPORTADOS");
    MostrarPuntoB(vcodvehiculo, vKilosTransportados, TAM);

    //PUNTO C
    // buscamos el que menos viaje hizo dentro de los que si hicieron:
    for(i=0;i<TAM;i++){
        if(vRealizados[i]>0)
            if(band==true || vRealizados[i]<menorcantidad){
                menorcantidad=vRealizados[i];
                band=false;
            }
    }
    if(band){
        printf("\nNo se registraron viajes realizados");
    }
    else{
        printf("\ncodigos de vehiculos que menos han hechos viajes\n");
        MostrarPuntoC(vcodvehiculo, vRealizados, menorcantidad, TAM);
    }
return 0;
}

/*  ==================================================================================================================== */

int busqueda(int v[], int ce, int dato){
    int i, pos=-1;
    for(i=0;i<ce;i++)
        if(v[i]==dato){
            pos=i;
            i=ce;
        }
return pos;
}


int EstaDentroDelRangoint(int li, int ls){
    int dato;
    do{
        scanf("%d", &dato);
        if(dato<li || dato>ls)
            printf("Dato invalido, Ingrese dentro del rango (%d - %d)\n", li, ls);
    }while(dato<li || dato>ls);
return dato;
}

float EstaDentroDelRangofloat(int li, int ls){
    float dato;
    do{
        scanf("%f", &dato);
        if(dato<li || dato>ls)
            printf("Dato invalido, Ingrese dentro del rango (%d - %d)\n", li, ls);
    }while(dato<li || dato>ls);
return dato;
}

int leeryvalidar(int li, int ls, int cf){
    int dato;
    do{
        scanf("%d", &dato);
        if(dato!=cf && (dato<li || dato>ls))
            printf("Dato invalido, Ingrese dentro del rango (%d - %d)(%d - SALIR)\n", li, ls, cf);
    }while(dato!=cf && (dato<li || dato>ls));
return dato;
}

float ingrMayorAfloat(int li){
    float dato;
    do{
        scanf("%f", &dato);
        if(dato<li)
            printf("Dato invalido, debe de ser > %d", li);
    }while(dato<li);
return dato;
}

void MostrarPuntoA(int vcodvehiculo[], int vRechazados[], int ce){
    int i;
    for(i=0;i<ce;i++)
        printf("\n%d \t %d", vcodvehiculo[i], vRechazados[i]);
}

void MostrarPuntoB(int vcodvehiculo[], float vkilos[], int ce){
    int i;
    for(i=0;i<ce;i++)
        printf("\n%d \t %.2f", vcodvehiculo[i], vkilos[i]);
}

void MostrarPuntoC(int vcodvehiculo[], int vRealizados[], int menorbuscado, int ce){
    int i;
    for(i=0;i<ce;i++){
        if(vRealizados[i] == menorbuscado)
            printf("\n%d", vcodvehiculo[i]);
    }
}
