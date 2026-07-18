/* Una empresa de taxis necesita gestionar el historial de servicios mecánicos de cada auto de su flota de 50 vehículos durante un mes. La empresa también registra a los mecánicos que trabajan en el mantenimiento de la flota. Al inicio del programa, se deben cargar los datos de los casi 100 mecánicos disponibles. Por cada mecánico, se ingresa la siguiente información:

ID de Mecánico (entero, mayor a cero)

Especialidad (Caracter, 'E' para Electricidad, 'M' para Mecánica General, 'C' para Chapa y Pintura)

La carga de mecánicos finaliza cuando se ingresa un ID de Mecánico igual a cero.
Posteriormente, se procesan los servicios mecánicos realizados por cada taxi durante el mes. Por cada servicio se registra:

Número de Taxi (entero, de 1 a 50)

Tipo de Servicio (caracter, 'E', 'M' o 'C')

ID de Mecánico Asignado

Horas Invertidas (entero, entre 1 y 168)

La carga de servicios finaliza cuando se ingresa un Número de Taxi igual a cero. Si el ID de Mecánico Asignado no existe en el lote inicial de mecánicos, se debe informar la situación; el servicio de mantenimiento para ese taxi será rechazado.

Se pide:

a. Porcentaje de cada especialidad requerida respecto del total.

b. Mostrar el ID de Mecánico que fue asignado a la mayor cantidad de servicios de mecánica (sin contar los servicios rechazados). Puede haber más de uno. FUNCIÓN

c. Mostrar, para cada taxi, el Número de Taxi y la cantidad total de horas de mantenimiento (en cualquier especialidad) que se le invirtieron durante el mes. FUNCIÓN */

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
//Primera Carga
int IngrMayorIgualA(int); //ID mecanico
char IngrCharValido(char, char, char); //Especialidad
int Busqueda(int[], int, int); //Carga sin duplicados & Busqueda
//Segunda Carga
int EstaDentroDelRango(int, int); //Horas Invertidas
int LeeryValidarCF(int, int, int); //Numero de Taxi
//Puntos del Ejercicio
void MostrarPuntoA(int, int, int, int); //Punto A
int BuscarMayor(int[], int); //Punto B
void MostrarPuntoB(int[], int[], int);
void MostrarPuntoC(int[], int);

int main(){
    //Vectores
    int vIDmecanico[100], vHorasInvertidas[50]={0}, vCantidadServicios[100]={0}, pos;
    char vEspecialidad[100];
    //Auxiliares
    int IDmec, horasinvertidas, ce=0, taxi, cantE=0, cantM=0, cantC=0;
    char especialidad; //Se puede usar un vector de 3 posiciones tambien

    //Primera Carga

    printf("Ingrese el codigo de mecanico (Mayor que cero) (0 - SALIR)\n");
    IDmec=IngrMayorIgualA(0);
    while(IDmec != 0 && ce<100){
        pos=Busqueda(vIDmecanico, ce, IDmec);
        if(pos!=-1){ //Si encontro
            printf("ID ya ingresado, intente nuevamente\n");
        }
        else{ //Si no lo encontro
            printf("Ingrese el tipo de especialidad\n");
            especialidad=IngrCharValido('E', 'M', 'C');
            //Cargamos los datos
            vIDmecanico[ce]=IDmec;
            vEspecialidad[ce]=especialidad;
            ce++;
        }
        printf("Ingrese el codigo de mecanico (Mayor que cero) (0 - SALIR)\n");
        IDmec=IngrMayorIgualA(0);
    }
    //Segunda Carga

    printf("Ingrese el numero de taxi (1-50)(0 - SALIR)");
    taxi=LeeryValidarCF(1, 50, 0);
    while(taxi!=0){
        printf("Ingrese el tipo de servicio realizado\n");
        especialidad=IngrCharValido('E', 'M', 'C');
        printf("Ingrese el ID de mecanico asignado\n");
        IDmec=IngrMayorIgualA(0);
        pos=Busqueda(vIDmecanico, ce, IDmec);
        if(pos==-1){ //Si no lo encontro
            printf("ID de mecanico no encontrado, intente nuevamente\n");
        }
        else{
            if(vEspecialidad[pos]==especialidad){
                printf("Ingrese las horas invertidas (1-168)\n");
                horasinvertidas=EstaDentroDelRango(1, 168);
                //Cargamos los datos
                vHorasInvertidas[taxi-1]+=horasinvertidas;
                vCantidadServicios[pos]++;
                if(especialidad=='E'){
                    cantE++;
                }
                if(especialidad=='M'){
                    cantM++;
                }
                if(especialidad=='C'){
                    cantC++;
                }
            }
            else{
                printf("La especialidad seleccionada no corresponde al mecanico %d\n", IDmec);
            }
        }
        printf("Ingrese el numero de taxi (1-50)(0 - SALIR)\n");
        taxi=LeeryValidarCF(1, 50, 0);
    }
    if(ce>0){
        MostrarPuntoA(cantE, cantM, cantC, ce);

        MostrarPuntoB(vIDmecanico, vCantidadServicios, ce);

        MostrarPuntoC(vHorasInvertidas, 50);
    }
    else{
        printf("No se registro la carga de mecanicos\n");
    }
    return 0;
}

/*=====================================================================================================================================================================================*/

int IngrMayorIgualA(int lim){
    int dato;
    scanf("%d", &dato);
    while(dato<lim){
        printf("dato invalido (Debe ser mayor o igual a %d)\n", lim);
        scanf("%d", &dato);
    }
    return dato;
}

char IngrCharValido(char L1, char L2, char L3){
    char letra;
    getchar();
    scanf("%c", &letra);
    letra=toupper(letra);
    while(letra!=L1 && letra!=L2 && letra!=L3){
        printf("Letra invalida (Ingrese dentro de las permitidas %c - %c - %c)\n", L1, L2, L3);
        getchar();
        scanf("%c", &letra);
    }
    return letra;
}

int Busqueda(int vec[], int ce, int dato){
    int pos=-1, i=0;
    while(pos==-1 && i<ce){
        if(vec[i]==dato){
            pos=i;
        }
        else{
            i++;
        }
    }
    return pos;
}

int EstaDentroDelRango(int li, int ls){
    int dato;
    scanf("%d", &dato);
    while(dato<li || dato>ls){
        printf("dato invalido (Ingrese dentro del rango %d - %d)\n", li, ls);
        scanf("%d", &dato);
    }
    return dato;
}

int LeeryValidarCF(int li, int ls, int cf){
    int dato;
    scanf("%d", &dato);
    while(dato!=cf && (dato<li || dato>ls)){
        printf("dato invalido (Ingrese dentro del rango %d - %d -- %d - SALIR)\n", li, ls, cf);
        scanf("%d", &dato);
    }
    return dato;
}

void MostrarPuntoA(int cantE, int cantM, int cantC, int ce){
    int totalServicios;
    totalServicios=cantE+cantM+cantC;
    printf("Porcentaje de cada especialidad requerida respecto al total\n");
    printf("Electricidad: %.2f\n", (float)cantE/totalServicios*100);
    printf("Mecanica General: %.2f\n", (float)cantM/totalServicios*100);
    printf("Chapa y Pintura: %.2f\n", (float)cantC/totalServicios*100);
}

int BuscarMayor(int vec[], int ce){
    int  mayor, i=0;
    while(i<ce){
        if(i==0 || vec[i]>mayor){
            mayor=vec[i];
        }
        i++;
    }
    return mayor;
}

void MostrarPuntoB(int vMecanico[], int vcantidad[], int ce){
    int mayor, i=0;
    mayor=BuscarMayor(vcantidad, ce);
    printf("Los ID de mecanico/s con mayor cantidad de servicios realizados: \n");
    for(i=0;i<ce;i++){
        if(vcantidad[i]==mayor)
            printf("ID %d servicios realizados %d\n", vMecanico[i], vcantidad[i]);
    }
}

void MostrarPuntoC(int Horas[], int ce){
    int i;
    printf("Numero de Taxi \t Horas Invertidas\n");
    for(i=0;i<ce;i++){
        printf("%5d \t %5d\n", i+1, Horas[i]);

    }
}
