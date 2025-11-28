
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../Estructuras/pila/pila.h"
#include "../captura/captura.h"


int esOperador(char c);
int precedencia(char op);
int validarParentesis(char *expresion);
void infixAPostfix(char *infix, char *postfix);
void ejercicioInfixPostfix();
int Alfanumerico(char c);

int main() {
    int opc;
	
    char expresion[200];
	char postfix[400];
    
    do {
        printf("\n\n---Menu---\n");
        printf("\n1. Infix a Postfix");
        printf("\n2. Terminar el programa");
		printf("\n3. Selecciona una opcion: ");
		scanf("%d", &opc);
		getchar();
		
		
            switch(opc) {
                case 1:
    
					if(inputCadena("Ingrese la expresion infix: ", expresion, 200)) {
						if(!validarParentesis(expresion)) {
							printf("\n Los parentesis no estan ingresados correctamente.\n");
							break;
						}
						
					infixAPostfix(expresion, postfix);
					printf("\nExpresion Postfix: %s\n", postfix);
					}
                break;
                case 2:
                    printf("\nAdios\n");
                break;
                default:
                    printf("\nOpcion invalida\n");
				break;
            }
        
    } while(opc != 2);
    
    return 0;
}


int esOperador(char c) {
    return (c == '+' || c == '-' || c == '*' || c == '/' || c == '^');
}

int precedencia(char op) {
    switch(op) {
        case '+':
        case '-':
            return 1;
        case '*':
        case '/':
            return 2;
        case '^':
            return 3;
        default:
            return 0;
    }
}

int validarParentesis(char *expresion) {
    Pila pila;
    inicializarPila(&pila);
    int i = 0;
    int valido = 1;
    
    while(expresion[i] != '\0' && valido) {
        if(expresion[i] == '(' || expresion[i] == '{' || expresion[i] == '[') {
            char *caracter = malloc(sizeof(char));
            if(caracter) {
                *caracter = expresion[i];
                push_nodo(&pila, crearNodo(caracter));
            }
        }
        else if(expresion[i] == ')' || expresion[i] == '}' || expresion[i] == ']') {
            if(vacia(pila)) {
                valido = 0;
                break;
            }
            
            Nodo *nodo = pop_nodo(&pila);
            char apertura = *((char*)nodo->dato);
            
            int match = 0;
            switch(expresion[i]) {
                case ')': match = (apertura == '('); break;
                case '}': match = (apertura == '{'); break;
                case ']': match = (apertura == '['); break;
            }
            
            free(nodo->dato);
            free(nodo);
            
            if(!match) {
                valido = 0;
            }
        }
        i++;
    }
    
    if(!vacia(pila)) {
        valido = 0;
    }
    
    while(!vacia(pila)) {
        Nodo *nodo = pop_nodo(&pila);
        free(nodo->dato);
        free(nodo);
    }
    
    return valido;
}

int Alfanumerico(char c) {
    return (c >= 'a' && c <= 'z') ||
           (c >= 'A' && c <= 'Z') ||
           (c >= '0' && c <= '9');
}

void infixAPostfix(char *infix, char *postfix) {
    Pila pila;
    inicializarPila(&pila);
    int i = 0, j = 0;
    
    while(infix[i] != '\0') {
        char c = infix[i];
        
        if(c == ' ') {
            i++;
            continue;
        }
        
        if(Alfanumerico(c)) {
            postfix[j++] = c;
        }
        else if(c == '(') {
            char *caracter = malloc(sizeof(char));
            if(caracter) {
                *caracter = c;
                push_nodo(&pila, crearNodo(caracter));
            }
        }
        else if(c == ')') {
            while(!vacia(pila)) {
                Nodo *nodo = pop_nodo(&pila);
                char op = *((char*)nodo->dato);
                
                if(op == '(') {
                    free(nodo->dato);
                    free(nodo);
                    break;
                }
                
                postfix[j++] = op;
                free(nodo->dato);
                free(nodo);
            }
        }
        else if(esOperador(c)) {
            while(!vacia(pila)) {
                Nodo *nodo = pila.cima;
                char operadorCima = *((char*)nodo->dato);
                
                if(operadorCima == '(') {
                    break;
                }
                
                if(c == '^') {
                    if(precedencia(operadorCima) < precedencia(c)) {
                        break;
                    }
                } else {
                    if(precedencia(operadorCima) <= precedencia(c)) {
                        break;
                    }
                }
                
                nodo = pop_nodo(&pila);
                postfix[j++] = operadorCima;
                free(nodo->dato);
                free(nodo);
            }
            
            char *caracter = malloc(sizeof(char));
            if(caracter) {
                *caracter = c;
                push_nodo(&pila, crearNodo(caracter));
            }
        }
        
        i++;
    }
    
    while(!vacia(pila)) {
        Nodo *nodo = pop_nodo(&pila);
        char op = *((char*)nodo->dato);
        postfix[j++] = op;
        free(nodo->dato);
        free(nodo);
    }
    
    if(j > 0 && postfix[j-1] == ' ') {
        j--;
    }
    postfix[j] = '\0';
}

void ejercicioInfixPostfix() {
    
}