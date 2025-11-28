#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "../captura/captura.h"
#include "../Estructuras/pila/pila.h"
#include "../Estructuras/cola/cola.h"
#include "../Estructuras/arbol/arbol.h"

typedef struct
{
    char caracter;
    float *valor;
} Dato;

void** infixAPostfix(Pila *pila);
void postfixCola(void** datos, Cola* cola);
void postfixArbol(Cola* cola, Arbol* arbol, Pila *pila);
int esOperador(char caracter);
void imprimirDatoArbol(void *dato);
void liberarDato(void *dato); 
void capturarValores(NodoA* raiz, char letras[], float valores[], int *n);
float evaluarArbol(NodoA* raiz);
float realizarCalculo(float a, float b, char op);
Dato* crearDato(char caracter);

int main(void){

    Pila pila;
    inicializarPila(&pila); 
    Cola cola = inicializarCola();
    Arbol arbol;

    arbol.raiz = NULL;
    arbol.cantidad = 0;
    arbol.imprimir = imprimirDatoArbol; 
    arbol.comparar = NULL; 
    arbol.liberar = liberarDato; 

    int opc = 0;
    do {
        printf("\n\n---MENU---\n\n");
        printf("\n[1] Capturar expresion");
        printf("\n[2] Imprimir arbol de expresion");
        printf("\n[3] Evaluar expresion");
        printf("\n[4] Terminar programa");
        printf("\nSelecciona una opcion: ");
        scanf("%d", &opc);
        while(getchar() != '\n');

        switch(opc){
            case 1:
            {
				
                eliminarPila(&pila);
                inicializarPila(&pila);
                eliminarCola(&cola);
                cola = inicializarCola();
                liberarArbol(&arbol);

                arbol.raiz = NULL;
                arbol.cantidad = 0;
                arbol.imprimir = imprimirDatoArbol;
                arbol.comparar = NULL;
                arbol.liberar = liberarDato; 
				

                void **postfix = infixAPostfix(&pila);
                
                if (postfix != NULL) {
                    printf("\nPostfix: ");
                    for(int i=0; postfix[i] != NULL; i++) {
                        printf("%c ", ((Dato*)postfix[i])->caracter);
                    }
                    printf("\n");

                    postfixCola(postfix, &cola);
                    postfixArbol(&cola, &arbol, &pila);
                    
                    
                    free(postfix);
                }
                break;
            }
            case 2:
                imprimirArbol(arbol);
    
                break;
            case 3:
            {
                char letras[50];
                float valores[50];
                int n = 0;
				

                capturarValores(arbol.raiz, letras, valores, &n);

                printf("\nValores capturados correctamente");
                    float resultado = evaluarArbol(arbol.raiz);
                printf("\nEl resultado de la expresion es: %.2f", resultado);
            }
                break;
            case 4:
                printf("\nAdios");
                break;
            default:
                printf("\nOpcion fuera de rango");
                break;
        }
    } while(opc != 4);

    eliminarPila(&pila);
    eliminarCola(&cola);
    liberarArbol(&arbol);
    
    return 0;
}


Dato* crearDato(char caracter){
    Dato *nuevo = (Dato*)calloc(1, sizeof(Dato));
    if (nuevo) {
        nuevo->caracter = caracter;
        nuevo->valor = NULL;
    }
    return nuevo;
}


void imprimirDatoArbol(void *dato) {
    Dato *info = (Dato*)dato;
    if (info) {
        printf("%c", info->caracter);
    }
}

void liberarDato(void *dato) {
    if (dato) {
        Dato *info = (Dato*)dato;
        if (info->valor) {
            free(info->valor);
        }
        free(info); 
    }
}

void** infixAPostfix(Pila *pila){
    void** salida = calloc(50, sizeof(void*)); 
    char mensaje[50];
    
    inputCadena("Ingresa una ecuacion quieres ingresar: ", mensaje, 50);

    int i = 0;
    int pos = 0;
    while(mensaje[i] != '\0'){
        char a = mensaje[i];

        if((a >= 'A' && a<= 'Z') || (a >= 'a' && a<= 'z')){
            salida[pos++] = crearDato(a);
        } else if(a == '('){
            Dato* dato_parentesis = crearDato(a);
            Nodo *nuevo = crearNodo(dato_parentesis); 
            push_nodo(pila, nuevo);
        } else if(esOperador(a)){
            while(!vacia(*pila) && ((Dato*)peek_nodo(*pila))->caracter != '(' &&
                  prioridad(((Dato*)peek_nodo(*pila))->caracter) >= prioridad(a)){
                Nodo *sacado = pop_nodo(pila);
                salida[pos++] = (Dato*)sacado->dato;
                free(sacado);
            }
            Dato* dato_operador = crearDato(a);
            Nodo *nuevo = crearNodo(dato_operador); 
            push_nodo(pila, nuevo); 
        } else if(a == ')'){
            while(!vacia(*pila) && ((Dato*)peek_nodo(*pila))->caracter != '('){
                Nodo *sacado = pop_nodo(pila); 
                salida[pos++] = (Dato*)sacado->dato; 
                free(sacado); 
            }
            if(vacia(*pila)){
                printf("Expresion invalida, parentesis invalidos\n");
                for(int j = 0; j < pos; j++) liberarDato(salida[j]); 
                free(salida); 
                eliminarPila(pila);
                return NULL;
            }
            
            Nodo *sacado = pop_nodo(pila); 
            liberarDato(sacado->dato); 
            free(sacado);
        }
        i++;
    }

    while (!vacia(*pila)) {
        if (((Dato*)peek_nodo(*pila))->caracter == '('){
            printf("Expresion invalida parentesis desbalanceados\n");
            for (int j = 0; j < pos; j++) liberarDato(salida[j]);
            free(salida); 
            eliminarPila(pila);
            return NULL; 
        }
        Nodo *extraido = pop_nodo(pila); 
        salida[pos++] = extraido->dato;
        free(extraido);
    }
    return salida;
}

int esOperador(char caracter){
    char *operadores = "+-*/^";
    for(int i=0; operadores[i]!='\0'; i++){
        if(caracter == operadores[i])
            return 1;
    }
    return 0;
}

void postfixCola(void** datos, Cola* cola){
    for(int i = 0; i < 50; i++){
        if(datos[i] == NULL) break; 
        NodoA *nuevo = crearNodoA(datos[i]); 
        enqueue(cola, nuevo); 
    }
}


void postfixArbol(Cola* cola, Arbol* arbol, Pila *pila){

    
    while(!vaciaC(*cola)){
        NodoA* nodo  = (NodoA*)peekC(*cola);
        Dato* dato_info = (Dato*)nodo->dato;
        char a = dato_info->caracter;

        if((a >= 'a' && a <='z') || (a >= 'A' && a <='Z')){
            NodoA* nodo_operando = (NodoA*)dequeue(cola);
            push_nodo(pila, crearNodo(nodo_operando)); 
			} else if(esOperador(a)){
            NodoA *raiz = (NodoA*)dequeue(cola);
            Nodo* nodo_dch = pop_nodo(pila);
            NodoA* hijo_derecho = (NodoA*)(nodo_dch->dato); 
            free(nodo_dch); 

            
            Nodo* nodo_izq = pop_nodo(pila);
            NodoA* hijo_izquierdo = (NodoA*)(nodo_izq->dato); 
            free(nodo_izq);

            raiz->dch = hijo_derecho;
            raiz->izq = hijo_izquierdo;
            push_nodo(pila, crearNodo(raiz));
        }
    }
    
    Nodo* nodo = pop_nodo(pila);
    arbol->raiz = (NodoA*)(nodo->dato);
    free(nodo);
}

float realizarCalculo(float a, float b, char op) {
    float resultado;

    switch(op) {
        case '+':
            resultado = a + b;
            break;
        case '-':
            resultado = a - b;
            break;
        case '*':
            resultado = a * b;
            break;
        case '/': 
            if (b == 0) {
                resultado = 0; 
            } else {
                resultado = a / b;
            }
            break;
        case '^':
            resultado = pow(a, b);
            break;
        default:
            resultado = 0;
            break;
    }

    return resultado;
}


float evaluarArbol(NodoA* raiz) {
    if (raiz == NULL)
        return 0;
    Dato* info = (Dato*)raiz->dato; 

    if (!esOperador(info->caracter)) { 
        if (info->valor != NULL) {
            return *(info->valor); 
        } else {
            return 0;
        }
    }

    float val_izq = evaluarArbol(raiz->izq);
    float val_dch = evaluarArbol(raiz->dch);

    return realizarCalculo(val_izq, val_dch, info->caracter);
}


void capturarValores(NodoA* raiz, char letras[], float valores[], int *n) {
    if (raiz == NULL)
        return;

    capturarValores(raiz->izq, letras, valores, n);

    Dato* info = (Dato*)raiz->dato;
    if (!esOperador(info->caracter)) {
		
		if (info->valor != NULL) {
            free(info->valor);
            info->valor = NULL;
        }
		
        int i;
        int existe = 0;

        for (i = 0; i < *n; i++) {
            if (letras[i] == info->caracter) {
                existe = 1;
                break;
            }
        }
		
		info->valor = (float*)malloc(sizeof(float));
        if (info->valor == NULL) {
             printf("\nError, No se pudo asignar memoria");
             return;
        }

        if (!existe) {
            letras[*n] = info->caracter;
            printf("Ingresa el valor para %c: ", info->caracter);
            inputFloat("", &valores[*n]);
            *(info->valor) = valores[*n];
            (*n)++;
        }else{
			*(info->valor) = valores[i];
		}
    }

    capturarValores(raiz->dch, letras, valores, n);
}

