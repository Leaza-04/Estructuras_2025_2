#include <stdio.h>
#include "../Estructuras/listadoble/listadoble.h"
#include "../captura/captura.h"
#include "alumnos.h"




#define LONGITUD 50

int main(void)
{
    ListaD lista;
	lista = inicializarListaD();
	lista.imprimir = &imprimirAlumno;
	lista.comparar = &compararAlumnosA;
	int opc;

    do {
        printf("\n--- MENU ---");
        printf("\n[1] Registrar Alumno");
        printf("\n[2] Desplegar Alumnos");
        printf("\n[3] Reordenar");
        printf("\n[4] Buscar Alumno");
        printf("\n[5] Borrar Alumno");
        printf("\n[6] Salir");
        printf("\nElige una opcion: ");
        scanf("%d", &opc);
        if (opc < 1 || opc >6){ 
		opc = -1;
		}
		while (getchar() != '\n'); 


        switch (opc) 
		{
            case 1: 
			{
					lista.comparar = &compararAlumnosA;
                Alumno *nuevo = registrarAlumno(&lista);
                insertarOrdenado(&lista, nuevo); 
            }
            break;

            case 2:
			{
			int opc5;
			printf("\n[1] Ascendente");
			printf("\n[2] Descendente");
			printf("\nElige una opcion: ");
			scanf("%d", &opc5);
               
			 switch(opc5)
			 {
				 case 1:
						mostrarListaA(lista);
				 break;
				 case 2:
						mostrarListaD(lista);
				 break;
			 }
               
			}
			break;
            case 3:
			{
                int opc1 = 0;
               
                    printf("\n--- Reordenar ---");
                    printf("\n[1] Nombre");
                    printf("\n[2] Matricula");
                    printf("\n[3] Promedio");
                    printf("\n[4] Semestre");
                    printf("\n[5] Salir");
                    printf("\nElige la opcion: ");
                    scanf("%d", &opc1);
                    if (opc1 < 1 || opc1 > 5){
					opc1 = -1;
					}
					while (getchar() != '\n'); 


                    switch (opc1)
					{
                        case 1:
						{ //por nombre
                            int orden;
                            printf("\n[1] Ascendente");
                            printf("\n[2] Descendente");
                            printf("\nElige el orden: ");
                            scanf("%d", &orden);
                            if (orden < 1 || orden > 2){
							orden = -1;
							}
							while (getchar() != '\n'); 


                            switch (orden) 
							{
                                case 1:
									reordenar(&lista, &compararAlumnosA);
								break;
                                case 2:
                                   reordenar(&lista, &compararAlumnosD);
                                break;
                                default:
                                    printf("\nOpción inválida.");
                                break;
                            }
                        }
                        break;

                        case 2: 
						{ //ordenar por matricula
                            int orden;
                            printf("\n[1] Ascendente");
                            printf("\n[2] Descendente");
                            printf("\nElige el orden: ");
                            scanf("%d", &orden);
                            if (orden < 1 || orden > 2){ // validas después
							orden = -1;
							}
							while (getchar() != '\n'); // limpia lo que sobra en el buffer


                            switch (orden)
							{
                                case 1:
									reordenar(&lista, &compararMatriculaA);
                                break;
                                case 2:
									reordenar(&lista, &compararMatriculaD);
                                break;
                                default:
                                    printf("\nOpción inválida.");
                                break;
                            }
                        }
                        break;

                        case 3: 
						{ //ordenar por promedio
                            int orden;
                            printf("\n[1] Ascendente");
                            printf("\n[2] Descendente");
                            printf("\nElige el orden: ");
                            scanf("%d", &orden);
                            if (orden < 1 || orden > 2){ 
							orden = -1;
							}
							while (getchar() != '\n'); 


                            switch (orden)
							{
                                case 1:
										reordenar(&lista, &compararPromedioA);
                                break;
                                case 2:
                                   reordenar(&lista, &compararPromedioD);
                                break;
                                default:
                                    printf("\nOpcion incorrecta");
                                break;
                            }
                        }
                        break;

                        case 4:
						{ //por semestre
                            int orden;
                            printf("\n[1] Ascendente");
                            printf("\n[2] Descendente");
                            printf("\nElige el orden: ");
                            scanf("%d", &orden);
                            if (orden < 1 || orden > 6){ 
							orden = -1;
							}
							while (getchar() != '\n'); 


                            switch (orden) 
							{
                                case 1:
                                    reordenar(&lista, &compararSemestresA);
                                break;
                                case 2:
									reordenar(&lista, &compararSemestresD);
                                break;
                                default:
                            
                                break;
                            }
                        }
                        break;

                        case 5:
                            printf("\nAdios");
                            break;

                        default:
                            printf("\nOpcion incorrecta");
                            break;
                    }

                
            }
            break;

            case 4: 
			{	
				int opc2=0;
				void *buscado=NULL;
				
				printf("\n[1] Nombre");
				printf("\n[2] Matricula");
				printf("\n[3] Promedio");
				printf("\n[4] Semestre");
				printf("\n[5] Salir");
				printf("\nElige una opcion: ");
				scanf("%d", &opc2);
				if (opc2 < 1 || opc2 > 5){ //validar opcion
				opc2 = -1;
				}
				while (getchar() != '\n'); //limpiar mas completo no como getchar solo

				
				switch(opc2)
				{
					case 1:
					{
							lista.comparar = compararAlumnosA;
						//Creamos un alumno temporal para buscarlo
						Alumno aux;
						printf("\n Que alumno quieres buscar: ");
						fgets(aux.nombre, 64, stdin);
						int i=0;
						while(aux.nombre[i]!= '\0')
						{
							if (aux.nombre[i]== '\n') 
							{
								aux.nombre[i]='\0';
								break;
							}
							i++;
						}
								buscado = crearAlumno(aux);

					}	
						break;
						case 2:
						{
							lista.comparar = compararMatriculaA;
								Alumno aux;
								printf("\nMatricula del alumno a buscar: ");
								scanf("%u", &aux.matricula);
								getchar();
								buscado = crearAlumno(aux);

						}
						break;
						case 3:
						{
								lista.comparar = compararPromedioA;
								Alumno aux;
								printf("\nPromedio del alumno a buscar: ");
								scanf("%f", &aux.promedio);
								getchar();
								buscado = crearAlumno(aux);

						}
						break;
						case 4:
						{
							lista.comparar = compararSemestresA;
								Alumno aux;
								printf("\nSemestre del alumno a buscar: ");
								scanf("%d", &aux.semestres);
								getchar();
								buscado = crearAlumno(aux);
		
						}
						break;
						default:
								printf("\n Opcion invalida");
						break;
				}
								void *encontrado=buscarDato(lista, buscado);
								if(encontrado!=NULL)
								{
									imprimirAlumno(encontrado);
								}
								else{
									printf("\nAlumno no encontrado");
								}
								
			
			

        
            break;
			}

            case 5: 
			{
										
				Alumno aux;
				printf("\nMatricula del alumno a buscar: ");
				scanf("%u", &aux.matricula);
				 getchar();
				void* buscado = crearAlumno(aux);
				
				lista.comparar = compararMatriculaA; //asigno esta funcion al puntero
				//porque borrar dato usa comprar
				borrarDato(&lista, buscado);
				free(buscado);
					
						
            }
            break;

            case 6:
                printf("\nAdios");
                break;

            default:
                printf("\nOpcion invalida");
                break;
        }

    } while (opc != 6);

    return 0;
}