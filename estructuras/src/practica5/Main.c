#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "../captura/captura.h"
#include "../Estructuras/cola/cola.h"

#define NUMERO_CAJAS 5
#define HABILITADA 1
#define DESHABILITADA 0
#define MIN_ARTICULOS 1
#define MAX_ARTICULOS 50
#define CLIENTES_MAX 20

typedef struct
{
	Cola cola;
	int estado;
}Caja;


int* generar_articulos(void);
void imprimirEntero(void*);

int main(void)
{


	Caja cajas[NUMERO_CAJAS];
	
	for(int i=0; i<NUMERO_CAJAS ; i++)
	{
		cajas[i].cola = inicializarCola();
		cajas[i].cola.imprimir = &imprimirEntero;
		cajas[i].estado = HABILITADA;
		cajas[i].cola.capacidad = CLIENTES_MAX;
	}
	int opc;	
	do
	{
		for(int i=0; i<NUMERO_CAJAS ; i++)
		{
			printf("\n Caja[%d]: ",i+1);
			imprimirCola(cajas[i].cola);
		}

		opc = 0;
		//DESPLEGAR LAS CAJAS
		printf("\n\n---MENU---\n\n");
		printf("\n [1] Generar clientes");
		printf("\n [2] Escanear articulos");
		printf("\n [3] Habilitar caja");
		printf("\n [4] Desahabilitar caja");
		printf("\n [5] Salir");
		inputEntero("\n Selecciona una opcion: ",&opc);
		switch(opc)
		{
			case 1:
			for(int i=0; i<NUMERO_CAJAS ; i++)
			{
				//SI ESTA HABILITADA Y SI NO ESTA LLENA
				//GENERAR Y FORMAR CLIENTE
				if(cajas[i].estado && !llenaC(cajas[i].cola))
				{
					enqueue( &cajas[i].cola , generar_articulos() );
				}
			}
			break;

        	case 2:
            for(int i = 0; i < NUMERO_CAJAS; i++) {
     
                if (!vaciaC(cajas[i].cola))
                {
                    escanear(&cajas[i].cola);
                }

            }
            break;
			break;
			case 3:
			{
					int caja;
					do{
						printf("Que caja quieres habilitar? (1-5):");
						inputEntero("\n Selecciona opcion: ",&caja);

						if(caja > 5 || caja < 1 )
							printf("Caja invalida, por favor seleccione del 1-5");

					}while((caja > 5 || caja < 1 ));
					
					cajas[caja-1].estado = HABILITADA;
			}
			break;
			case 4:
			{
					int caja;
					do{
						printf("Que caja quieres habilitar? (1-5):");
						inputEntero("\n Selecciona opcion: ",&caja);

						if(caja > 5 || caja < 1 )
							printf("Caja invalida, por favor seleccione del 1-5");

					}while((caja > 5 || caja < 1 ));
					
					cajas[caja-1].estado = DESHABILITADA;
			}
			break;
			case 5:
					printf("\nAdios");
			break;
			default:
			printf("\n--- OPCION INCORRECTA---");
				
		}	
	}while(opc!=5);
	
	printf("\n\n FIN DE PROGRAMA");

    for (int i = 0; i < NUMERO_CAJAS; i++)
    {
       
        eliminarCola(&cajas[i].cola);
    }
    
	return 0;
}


int* generar_articulos(void)
{		
	int *articulos = malloc(sizeof(int));
	*articulos = rand() % (MAX_ARTICULOS - MIN_ARTICULOS + 1) + MIN_ARTICULOS;
	return articulos;
	
}


void imprimirEntero(void *a)
{
	int *aa=a;
	printf("%d",*aa);
}