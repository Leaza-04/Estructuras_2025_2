//INCLUDES
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "../Estructuras/lista/lista.h"
//FUNCION MAIN

typedef struct
{
	unsigned int matricula;
	char nombre[64];
	int semestres;
	float promedio;
}Alumno;


void* crearEntero(int dato);
int compararEnteros(void *a, void *b);
void imprimirEntero(void *a);
void* crearFlotante(float dato);
int compararFlotante(void *a, void *b);
void imprimirFlotante(void *a);

void* crearAlumno( Alumno a);
int compararAlumnos(void *a,void *b);
void imprimirAlumno(void *a);
Alumno capturarAlumno(Lista *lista);
int compararMatricula(void *a, void *b);
int compararSemestre(void *a, void *b);
int compararPromedio(void *a, void *b);

int main(void)
{
	Lista lista;
	lista.inicio = NULL;
	lista.cant = 0;
	lista.comparar = &compararAlumnos;
	lista.imprimir = &imprimirAlumno;
	int opc;
	
	int (*comparacionOriginal)(void*, void*);
	
	do{
		
		printf("\n---MENU---\n");
		printf("\n[1] Registrar alumno");
		printf("\n[2] Desplegar alumno");
		printf("\n[3] Reordenar");
		printf("\n[4] Buscar alumno");
		printf("\n[5] Borrar alumno");
		printf("\n[6] Salir");
		printf("\nSelecciona una opcion: ");
		scanf("%d", &opc);
		while(getchar() != '\n');
		
		switch(opc)
		{
		
			case 1:
			{
				Alumno nuevo = capturarAlumno(&lista);
				insertarOrdenado(&lista, crearAlumno(nuevo));
				printf("\nAlumno ingresado correctamente");
			
			break;
			}
			case 2:
			
				mostrarLista(lista);
				break;
			
			break;
			case 3:
			{
				int opcReordenar;
				printf("\n---Reordenar---\n");
				printf("\n[1] Matricula");
				printf("\n[2] Nombre");
				printf("\n[3] Semestres");
				printf("\n[4] Promedio");
				printf("\nSelecciona una opcion: ");
				scanf("%d", &opcReordenar);
				while(getchar() != '\n');
				
				switch(opcReordenar)
				{
					case 1:
						
						reordenar(&lista, &compararMatricula);
						
					break;
					case 2:
					
						reordenar(&lista, &compararAlumnos);
					
					break;
					case 3:
					
						reordenar(&lista, &compararSemestre);
					
					break;
					case 4:
					
						reordenar(&lista, &compararPromedio);
					
					break;
					default:
						
						printf("\nOpcion invalida");
						return 1;
						
					break;
				}
				printf("\nLista reordenada");
			
			break;
			}
			case 4:
			{
				int opcBuscar;
				Alumno alumnoBuscar = {0};
				void *resultadoBusqueda = NULL;
    
				comparacionOriginal = lista.comparar;
    
				printf("\n---Buscar---\n");
				printf("\n[1] Matricula");
				printf("\n[2] Nombre");
				printf("\n[3] Semestres");
				printf("\n[4] Promedio");
				printf("\nSelecciona una opcion: ");
				scanf("%d", &opcBuscar);
				while (getchar() != '\n');
    
				switch (opcBuscar)
				{
				case 1:
				
					printf("\nIngresa la matricula a buscar: ");
					scanf("%u", &alumnoBuscar.matricula);
					while (getchar() != '\n');
					lista.comparar = &compararMatricula;
				
				break;
				case 2:
					printf("\nIngresa el nombre a buscar: ");
					fgets(alumnoBuscar.nombre, 64, stdin);
					alumnoBuscar.nombre[strcspn(alumnoBuscar.nombre, "\n")] = 0;
					lista.comparar = &compararAlumnos;
				break;
				case 3:
				printf("\nIngresa el numero de semestres a buscar: ");
				scanf("%d", &alumnoBuscar.semestres);
				while (getchar() != '\n');
					lista.comparar = &compararSemestre;
				break;
				case 4:
				printf("\nIngresa el promedio a buscar: ");
				scanf("%f", &alumnoBuscar.promedio);
				while (getchar() != '\n');
				lista.comparar = &compararPromedio;
				break;
				default:
				printf("\nOpcion invalida.");
				return 1;
				}
    
				if (opcBuscar >= 1 && opcBuscar <= 4)
				{
					resultadoBusqueda = buscarDato(lista, &alumnoBuscar);
					if (resultadoBusqueda != NULL)
					{
						printf("\n--- Alumno encontrado ---\n");
						lista.imprimir(resultadoBusqueda);
					}
					else 
					{
						printf("\nAlumno no encontrado\n");
					}
				}
    
				lista.comparar = comparacionOriginal;
			
			break;
			}
			case 5:
			{
				
				int matricula;
				printf("\nIngresa la matricula del alumno que se borrara: ");
				scanf("%d", &matricula);
				while(getchar() != '\n');
				
				Alumno aux;
				aux.matricula = matricula;
				comparacionOriginal = lista.comparar;
				lista.comparar = compararMatricula;
				borrarDato(&lista, &aux);
				lista.comparar = comparacionOriginal;
				
			break;
			}
			case 6:
			printf("\nADIOS");
			break;
			default:
			printf("\nOpcion invalida");
			break;
		
		}
		
	}while(opc != 6);
	
	/*lista.imprimir = &imprimirAlumno;
	lista.comparar = &compararAlumnos;
	
	insertarEnPosicion(&lista,  crearAlumno( (Alumno){"David",123  } ) , 0   );
	insertarEnPosicion(&lista,  crearAlumno( (Alumno){"Miguel",312 } ) , 0  );
	
	insertarEnPosicion(&lista,  crearAlumno( (Alumno){"Daniel",321  }) , 0  );	
	mostrarLista(lista);   
	
	insertarEnPosicion(&lista,   crearAlumno( (Alumno){"Nicol",1  } )  , 0  ); //<-----	
	mostrarLista(lista);       
	
	insertarEnPosicion(&lista,   crearAlumno( (Alumno){"Abraham",22 } ),  2 ); //<-----
	mostrarLista(lista);	                                               

	insertarEnPosicion(&lista,   crearAlumno( (Alumno){ "Luis",7 } )   ,  5 ); //<-----	
	mostrarLista(lista);
	eliminarEnPosicion(&lista,2);
	
	mostrarLista(lista);
	eliminarEnPosicion(&lista,0);
	
	mostrarLista(lista);
	borrarLista(&lista);*/
	
	
	return 0;
}


void* crearEntero(int dato)
{
	int *nuevo = malloc(sizeof(int));
	*nuevo = dato;
	return nuevo;
}

int compararEnteros(void *a, void *b)
{
	int *aa, *ab;
	aa = a;
	ab = b;
	if( *aa < *ab )
		return -1;
	else if ( *aa > *ab)
		return 1;
	else
		return 0;	
}

void imprimirEntero(void *a)
{
	int *ea;
	ea = a;
	printf("%d",*ea);
}

void* crearFlotante(float dato)
{
	float *nuevo = malloc(sizeof(float));
	*nuevo = dato;
	return nuevo;
}



int compararFlotante(void *a, void *b)
{
	float *ea,*eb;
	ea = a;
	eb = b;
	if( *ea < *eb )
		return -1;
	else if ( *ea > *eb)
		return 1;
	else
		return 0;	
}


void imprimirFlotante(void *a)
{
	float *ea;
	ea = a;
	printf("%.2f",*ea);
}




void* crearAlumno( Alumno a)
{
	Alumno *nuevo = malloc(sizeof(Alumno));
	*nuevo = a;
	return nuevo;	
}

int compararAlumnos(void *a,void *b)
{
	Alumno *aa,*ab;
	aa = a;
	ab = b;
	return strcmp( aa->nombre,ab->nombre);
}
void imprimirAlumno(void *a)
{
	Alumno *aa;
	aa = a;
	printf("\n %s _ %d _ %d _ %.2f ",aa->nombre,aa->matricula,aa->semestres,aa->promedio);
	
}

Alumno capturarAlumno(Lista *lista)
{
	Alumno alumno;
	int matricula;
	
	printf("\nIngresa el nombre del alumno: ");
	fgets(alumno.nombre, sizeof(alumno.nombre), stdin);
	while(getchar() != '\n');
	alumno.nombre[strcspn(alumno.nombre, "\n")] = 0;
	
	printf("\nIngresa el semestre: ");
	scanf("%d", &alumno.semestres);
	while(getchar() != '\n');
	
	printf("\nIngresa el promedio: ");
	scanf("%f", &alumno.promedio);
	while(getchar() != '\n');
	
	do{
		matricula = 0;
		printf("\nIngresa la matricula: ");
		scanf("%d", &alumno.matricula);
		while(getchar() != '\n');
		
		Nodo *actual;
		for(actual = lista->inicio; actual != NULL; actual = actual->sig)
		{
			Alumno *a = (Alumno*)actual->dato;
			if(a->matricula == alumno.matricula)
			{
				printf("La matricula ya existe, ingresa otra");
				matricula = 1;
				break;
			}
		}
	}while(matricula);
	
	return alumno;
}

int compararMatricula(void *a, void *b)
{
	Alumno *aa = (Alumno *)a;
	Alumno *ab = (Alumno *)b;
	
	if(aa->matricula < ab->matricula)
		return -1;
	else if(aa ->matricula > ab->matricula)
		return 1;
	else
		return 0;
}

int compararSemestre(void *a, void *b)
{
	Alumno *aa = (Alumno *)a;
	Alumno *ab = (Alumno *)b;
	
	if(aa->semestres < ab->semestres)
		return -1;
	else if(aa ->semestres > ab->semestres)
		return 1;
	else
		return 0;
}

int compararPromedio(void *a, void *b)
{
	Alumno *aa = (Alumno *)a;
	Alumno *ab = (Alumno *)b;
	
	if(aa->promedio < ab->promedio)
		return -1;
	else if(aa ->promedio > ab->promedio)
		return 1;
	else
		return 0;
}