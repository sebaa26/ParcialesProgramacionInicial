/* Una cadena de 10 tiendas de electrónica necesita un sistema para gestionar su inventario de celulares y registrar sus ventas diarias. Al inicio del programa, se carga la siguiente información para cada una de las 10 tiendas:

ID de Tienda (entero no correlativo, mayor a cero).

Capacidad Máxima de Almacenamiento (entero, mayor a cero).

Stock Inicial de celulares: (entero, mayor o igual a cero).

Durante el día, se registran las transacciones de ventas. Por cada venta realizada, se ingresa el siguiente detalle:

ID de Tienda

Categoría del Producto Vendido (entero, entre 1 y 9)

Cantidad de Unidades Vendidas (entero, mayor a cero)

La carga de ventas finaliza cuando se ingresa un ID de tienda igual a cero.

Se requiere que el programa realice lo siguiente:
a) Mostrar la cantidad total de unidades vendidas para cada una de las 9 categorías de celulares a nivel de toda la cadena. FUNCIÓN
b) Mostrar el ID de la Tienda y el stock actualizado de celulares de cada tienda. FUNCIÓN
c) Identificar y listar los IDs de las tiendas que hayan vendido la menor cantidad total de celulares (puede haber más de una con la misma cantidad mínima). FUNCIÓN
d) Calcular y mostrar el promedio de unidades vendidas por tienda en toda la cadena. */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

int ingrmayorA(int);
int IngrMayorigualA(int);
int busqueda(int[], int, int);
int EstaDentroDelRango(int, int);
int BuscarMenor(int[], int);
void MostrarPuntoA(int[], int);
void MostrarPuntoB(int[], int[], int);
void MostrarPuntoC(int[], int[], int, int);

int main(){
    //vectores
    int vIDtienda[10]={0}, vStock[10], vcantCategoria[9]={0}, vcanttienda[10]={0};
    //variables aux
    int i, pos, ID, stock, capacidad, categoria, cantidad, menorcant, sumacant=0;
    float prom;

    //PRIMERA CARGA
    i=0;
    while(i<10){
        printf("Ingrese el ID de la tienda\n");
        ID=ingrmayorA(0);
        pos=busqueda(vIDtienda, i, ID);
        if(pos!=-1){
            printf("ID repetido, intente con otro\n");
        }
        else{
            printf("Ingrese la capacidad maxima del almacenamiento\n");
            capacidad=IngrMayorigualA(0);
            printf("Ingrese el stock inicial de celulares\n");
            stock=IngrMayorigualA(0);
            if(stock>capacidad){
                printf("El almacenamiento no tiene capacidad para ese stock\n");
            }
            else{
                vIDtienda[i]=ID;
                vStock[i]=stock;
                i++;
            }
        }
    }

    //SEGUNDA CARGA
    printf("Transacciones del dia\n");
    printf("Ingrese el ID de la tienda (0-SALIR)\n");
    ID=IngrMayorigualA(0);
    while(ID!=0){
        pos=busqueda(vIDtienda, 10, ID);
        if(pos==-1){
            printf("ID de tienda no encontrada, intente con un ID existente\n");
        }
        else{
            printf("Ingrese la categoria del producto (1 - 9)\n");
            categoria=EstaDentroDelRango(1, 9);
            printf("Ingrese la cantidad de unidades vendidas\n");
            cantidad=ingrmayorA(0);

            if(cantidad <= vStock[pos]){
                vcantCategoria[categoria-1]+=cantidad;
                vcanttienda[pos]+=cantidad;
                vStock[pos]-=cantidad;
            } else {
                printf("Error: Stock insuficiente. El stock actual es de %d unidades.\n", vStock[pos]);
            }
        }
        printf("Ingrese el ID de la tienda (0-SALIR)\n");
        ID=IngrMayorigualA(0);
    }

    //PUNTO A
    MostrarPuntoA(vcantCategoria, 9);
    //PUNTO B
    MostrarPuntoB(vIDtienda, vStock, 10);
    //PUNTO C
    menorcant=BuscarMenor(vcanttienda, 10);
    if(menorcant==0){
        printf("No se registraron ventas\n");
    }
    else{
        MostrarPuntoC(vcanttienda, vIDtienda, menorcant, 10);
    }

    //PUNTO D
    for(i=0; i<10; i++)
        sumacant+=vcanttienda[i];
    prom=sumacant/(float)10;
    printf("El promedio de unidades vendidas por tienda es de %.2f\n", prom);

    return 0;
}

int ingrmayorA(int lim){
    int dato;
    do{
        scanf("%d", &dato);
        if(dato<=lim)
            printf("dato invalido debe ser mayor a %d\n", lim);
    }while(dato<=lim);
    return dato;
}

int IngrMayorigualA(int lim){
    int dato;
    do{
        scanf("%d", &dato);
        if(dato<lim)
            printf("dato invalido, debe ser mayor o igual a %d\n", lim);
    }while(dato<lim);
    return dato;
}

int busqueda(int v[], int ce, int dato){
    int i=0, pos=-1;
    while(pos==-1 && i<ce){
        if(v[i]==dato){
            pos=i;
        } else {
            i++;
        }
    }
    return pos;
}

int EstaDentroDelRango(int li, int ls){
    int dato;
    do{
        scanf("%d", &dato);
        if(dato<li || dato>ls)
            printf("dato invalido (%d - %d)\n", li, ls);
    }while(dato<li || dato>ls);
    return dato;
}

int BuscarMenor(int v[], int ce){
    int menor = 0, i;
    bool band=true;
    for(i=0;i<ce;i++){
        if(v[i]>0){
            if(band==true || v[i]<menor){
                menor=v[i];
                band=false;
            }
        }
    }
    return menor;
}

void MostrarPuntoA(int vcantCategoria[], int ce){
    int i;
    printf("Cantidad total de unidades vendidas por categoria:\n");
    printf("CATEGORIA \t CANTIDAD\n");
    for(i=0;i<ce;i++)
        printf("%d \t %d\n", i+1, vcantCategoria[i]);
}

void MostrarPuntoB(int vtienda[], int vStock[], int ce){
    int i;
    printf("ID TIENDA \t STOCK\n");
    for(i=0;i<ce;i++)
        printf("%d \t %d\n", vtienda[i], vStock[i]);
}

void MostrarPuntoC(int vcantidad[], int vID[], int menorbuscado, int ce){
    int i;
    printf("Los ID de tiendas que menos vendieron: \n");
    for(i=0; i<ce; i++){
        if(vcantidad[i]==menorbuscado)
            printf("ID %d\n", vID[i]);
    }
}
