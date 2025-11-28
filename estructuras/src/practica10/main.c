#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "../Estructuras/hash/hashtable.h"
#include "../Estructuras/arbol/arbol.h"
#include "Libro.h"
#include "../Estructuras/cola/cola.h" 

HashTable ht_isbn, ht_titulo, ht_autor, ht_anio, ht_ini_tit, ht_ini_aut;

void limpiarBuffer();

void funcionQueEliminaRealNoFake(void *dato);

void imprimirLibroConSalto(void *dato);

Libro* crearLibro();

int comparar_para_arbol(void *a, void *b);

int folding_isbn(void *dato);
int compararIsbn(void *a, void *b);

int folding_titulo(void *dato);
int compararTitulo(void *a, void *b);

int folding_autor(void *dato);
int compararAutor(void *a, void *b);

int folding_anio(void *dato);
int compararAnio(void *a, void *b);

int folding_inicial_titulo(void *dato);
int compararIniTit(void *a, void *b);

int folding_inicial_autor(void *dato);
int compararIniAut(void *a, void *b);

void inicializar_sistema();
void agregar_libro_a_tablas(Libro *l);
void eliminar_libro_de_tablas(Libro *l);
void mostrar_resultados(Cola *c, int indice);



int main(void)
{
    inicializar_sistema();

    Libro *libros = obtener_libros();
    for(int i = 0; i < CANT_LIBROS; i++) {
        agregar_libro_a_tablas(&libros[i]);
    }

    int opc, subopc;
    Libro libroAuxiliar; 
    Cola resultados;

    do {
        printf("\n\n---MENU---\n\n");
        printf("\n1. Buscar por ISBN");
        printf("\n2. Buscar por TITULO");
        printf("\n3. Buscar por AUTOR");
        printf("\n4. Buscar por FECHA");
        printf("\n5. ELIMINAR Libro");
        printf("\n6. Agregar Libro");
        printf("\n7. Salir");
        printf("\nSelecciona: ");
        scanf("%d", &opc); limpiarBuffer();

        switch(opc) {
            case 1:
                printf("Ingrese ISBN a buscar: ");
                fgets(libroAuxiliar.isbn, MAX_ISBN, stdin);
                libroAuxiliar.isbn[strcspn(libroAuxiliar.isbn, "\n")] = 0; 
                
                resultados = buscarClave(&ht_isbn, &libroAuxiliar);
                mostrar_resultados(&resultados, 1);
                break;

            case 2: 
                printf("\n1. Titulo Exacto\n2. Rango de Iniciales\nSelecciona: ");
                scanf("%d", &subopc); limpiarBuffer();
                if(subopc == 1) {
                    printf("Ingrese Titulo: ");
                    fgets(libroAuxiliar.titulo, MAX_TITULO, stdin);
                    libroAuxiliar.titulo[strcspn(libroAuxiliar.titulo, "\n")] = 0;
                    
                    resultados = buscarClave(&ht_titulo, &libroAuxiliar);
                    mostrar_resultados(&resultados, 2);
                } else {
                    char ini, fin;
                    printf("Inicial Inicio (A-Z): "); scanf("%c", &ini); limpiarBuffer();
                    printf("Inicial Fin (A-Z): "); scanf("%c", &fin); limpiarBuffer();
                    
                    Cola acumulada = inicializarCola();
                    for(char c = toupper(ini); c <= toupper(fin); c++) {
                        libroAuxiliar.titulo[0] = c; libroAuxiliar.titulo[1] = '\0';
                        Cola parcial = buscarClave(&ht_ini_tit, &libroAuxiliar);
                        
                        while(!vaciaC(parcial)) {
                             enqueue(&acumulada, dequeue(&parcial));
                        }
                    }
                    mostrar_resultados(&acumulada, 2);
                }
                break;

            case 3: 
                printf("\n1. Nombre Exacto\n2. Rango de Iniciales\nSeleccionar: ");
                scanf("%d", &subopc); limpiarBuffer();
                if(subopc == 1) {
                    printf("Ingrese Autor: ");
                    fgets(libroAuxiliar.autor, MAX_AUTOR, stdin);
                    libroAuxiliar.autor[strcspn(libroAuxiliar.autor, "\n")] = 0;
                    
                    resultados = buscarClave(&ht_autor, &libroAuxiliar);
                    mostrar_resultados(&resultados, 3);
                } else {
                    char ini, fin;
                    printf("Inicial Inicio (A-Z): "); scanf("%c", &ini); limpiarBuffer();
                    printf("Inicial Fin (A-Z): "); scanf("%c", &fin); limpiarBuffer();
                    
                    Cola acumulada = inicializarCola();
                    for(char c = toupper(ini); c <= toupper(fin); c++) {
                        libroAuxiliar.autor[0] = c; libroAuxiliar.autor[1] = '\0';
                        Cola parcial = buscarClave(&ht_ini_aut, &libroAuxiliar);
                        
                        while(!vaciaC(parcial)) {
                            enqueue(&acumulada, dequeue(&parcial));
                        }
                    }
                    mostrar_resultados(&acumulada, 3);
                }
                break;

            case 4: 
                printf("\n1. Anio Exacto\n2. Rango de Anios\nSeleccionar: ");
                scanf("%d", &subopc); limpiarBuffer();
                if(subopc == 1) {
                    printf("Ingrese Anioo: ");
                    scanf("%d", &libroAuxiliar.fecha); limpiarBuffer();
                    
                    resultados = buscarClave(&ht_anio, &libroAuxiliar);
                    mostrar_resultados(&resultados, 4);
                } else {
                    int ini, fin;
                    printf("Anio Inicio: "); scanf("%d", &ini);
                    printf("Anio Fin: "); scanf("%d", &fin); limpiarBuffer();
                    
                    Cola acumulada = inicializarCola();
                    for(int y = ini; y <= fin; y++) {
                        libroAuxiliar.fecha = y;
                        Cola parcial = buscarClave(&ht_anio, &libroAuxiliar);
                        
                        while(!vaciaC(parcial)) {
                            enqueue(&acumulada, dequeue(&parcial));
                        }
                    }
                    mostrar_resultados(&acumulada, 4);
                }
                break;
            
            case 5: 
                printf("Ingrese ISBN del libro a eliminar: ");
                fgets(libroAuxiliar.isbn, MAX_ISBN, stdin);
                libroAuxiliar.isbn[strcspn(libroAuxiliar.isbn, "\n")] = 0;

                resultados = buscarClave(&ht_isbn, &libroAuxiliar);
                
                if(vaciaC(resultados)) {
                    printf("Error: Libro no encontrado.\n");
                } else {
                    Libro *libroReal = (Libro*)dequeue(&resultados);
                    eliminar_libro_de_tablas(libroReal);
                    printf("Libro '%s' eliminado de todas las tablas exitosamente.\n", libroReal->titulo);
                }
                break;
            case 6:
            {
                Libro *nuevo = crearLibro();
                if(nuevo != NULL) {
                    agregar_libro_a_tablas(nuevo);
                    printf("Libro agregado exitosamente.\n");
                }
            }
            break;
        }

    } while(opc != 7);
    return 0;
}


void limpiarBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void funcionQueEliminaRealNoFake(void *dato) {
}

void imprimirLibroConSalto(void *dato) {
    printf("\n"); 
    imprimirLibro(dato);
}

int comparar_para_arbol(void *a, void *b) {
    Libro *l1 = (Libro*)a;
    Libro *l2 = (Libro*)b;
    return strcmp(l1->titulo, l2->titulo); 
}

Libro* crearLibro() {
    Libro *nuevo = (Libro*)malloc(sizeof(Libro));
    if(!nuevo) {
        printf("Error al asignar memoria para el nuevo libro.\n");
        return NULL;
    }

    printf("Ingrese ISBN: ");
    fgets(nuevo->isbn, MAX_ISBN, stdin);
    nuevo->isbn[strcspn(nuevo->isbn, "\n")] = 0;

    printf("Ingrese Titulo: ");
    fgets(nuevo->titulo, MAX_TITULO, stdin);
    nuevo->titulo[strcspn(nuevo->titulo, "\n")] = 0;

    printf("Ingrese Autor: ");
    fgets(nuevo->autor, MAX_AUTOR, stdin);
    nuevo->autor[strcspn(nuevo->autor, "\n")] = 0;

    printf("Ingrese anio: ");
    if(scanf("%d", &nuevo->fecha) != 1) {
        printf("[ERROR] Anio invalido.\n");
        limpiarBuffer();
        free(nuevo);
        return NULL;
    }
    limpiarBuffer();

    nuevo->disponible = 1;
    return nuevo;
}


int folding_isbn(void *dato) {
    Libro *l = (Libro*)dato;
    int suma = 0;
    char *str = l->isbn;
    while(*str) {
        if(isdigit(*str)) suma += (*str - '0'); 
        str++;
    }
    return suma;
}

int compararIsbn(void *a, void *b) {
    Libro *l1 = (Libro*)a;
    Libro *l2 = (Libro*)b;
    return strcmp(l1->isbn, l2->isbn);
}

int folding_titulo(void *dato) {
    Libro *l = (Libro*)dato;
    int suma = 0;
    char *str = l->titulo;
    for(int i=0; str[i]; i++) suma += (int)str[i];
    return suma;
}

int compararTitulo(void *a, void *b) {
    Libro *l1 = (Libro*)a;
    Libro *l2 = (Libro*)b;
    return strcmp(l1->titulo, l2->titulo);
}

int folding_autor(void *dato) {
    Libro *l = (Libro*)dato;
    int suma = 0;
    char *str = l->autor;
    for(int i=0; str[i]; i++) suma += (int)str[i];
    return suma;
}

int compararAutor(void *a, void *b) {
    Libro *l1 = (Libro*)a;
    Libro *l2 = (Libro*)b;
    return strcmp(l1->autor, l2->autor);
}

int folding_anio(void *dato) {
    Libro *l = (Libro*)dato;
    return l->fecha;
}

int compararAnio(void *a, void *b) {
    Libro *l1 = (Libro*)a;
    Libro *l2 = (Libro*)b;
    return l1->fecha - l2->fecha;
}

int folding_inicial_titulo(void *dato) {
    Libro *l = (Libro*)dato;
    return (int)toupper(l->titulo[0]);
}

int compararIniTit(void *a, void *b) {
    Libro *l1 = (Libro*)a;
    Libro *l2 = (Libro*)b;
    return toupper(l1->titulo[0]) - toupper(l2->titulo[0]);
}

int folding_inicial_autor(void *dato) {
    Libro *l = (Libro*)dato;
    return (int)toupper(l->autor[0]);
}

int compararIniAut(void *a, void *b) {
    Libro *l1 = (Libro*)a;
    Libro *l2 = (Libro*)b;
    return toupper(l1->autor[0]) - toupper(l2->autor[0]);
}

void inicializar_sistema() {
    int tam = 13; 
    ht_isbn = inicializarHashTable(tam, folding_isbn, imprimirLibro, compararIsbn);
    ht_titulo = inicializarHashTable(tam, folding_titulo, imprimirLibro, compararTitulo);
    ht_autor = inicializarHashTable(tam, folding_autor, imprimirLibro, compararAutor);
    ht_anio = inicializarHashTable(tam, folding_anio, imprimirLibro, compararAnio);
    ht_ini_tit = inicializarHashTable(tam, folding_inicial_titulo, imprimirLibro, compararIniTit);
    ht_ini_aut = inicializarHashTable(tam, folding_inicial_autor, imprimirLibro, compararIniAut);
}

void agregar_libro_a_tablas(Libro *l) {
    insertarClave(&ht_isbn, l);
    insertarClave(&ht_titulo, l);
    insertarClave(&ht_autor, l);
    insertarClave(&ht_anio, l);
    insertarClave(&ht_ini_tit, l);
    insertarClave(&ht_ini_aut, l);
}

void eliminar_libro_de_tablas(Libro *l) {
    eliminarClave(&ht_isbn, l);
    eliminarClave(&ht_titulo, l);
    eliminarClave(&ht_autor, l);
    eliminarClave(&ht_anio, l);
    eliminarClave(&ht_ini_tit, l);
    eliminarClave(&ht_ini_aut, l);
}


void mostrar_resultados(Cola *c, int indice) {
    if(vaciaC(*c)) { 
        printf(" No se encontraron resultados.\n");
        return;
    }

    Arbol arbolOrdenador;
    arbolOrdenador.raiz = NULL;
    arbolOrdenador.cantidad = 0;
    arbolOrdenador.liberar = funcionQueEliminaRealNoFake; 
    arbolOrdenador.imprimir = imprimirLibroConSalto; 
    switch(indice) {
        case 1:
            arbolOrdenador.comparar = compararIsbn;
            break;
        case 2: 
            arbolOrdenador.comparar = compararTitulo;
            break;
        case 3:
            arbolOrdenador.comparar = compararAutor;
            break;
        case 4:
            arbolOrdenador.comparar = compararAnio;
            break;
        default:
            arbolOrdenador.comparar = compararTitulo;
            break;
    }

    while(!vaciaC(*c)) {
        insertarArbol(&arbolOrdenador, dequeue(c));
    }

    printf("\n--- RESULTADOS ORDENADOS ---\n");
    printf("%-18s  %-41s  %-25s  %s  %s\n", "ISBN", "TITULO", "AUTOR", "ANIO", "ESTADO");
    imprimirOrden(arbolOrdenador, ORDEN); 
    
    liberarArbol(&arbolOrdenador);
}