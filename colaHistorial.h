#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
	int movimiento; //1-extraccion, 2-transferencia, 3-deposito
	float monto;
}tDatosHistorial;

typedef struct nodo {
	tDatosHistorial datosHistorial;
	struct nodo * siguiente;
}tNodo;

typedef struct {
	tNodo * principio;
	tNodo * final;
}tColaHistorial;

void inicializarCola(tColaHistorial *);
bool colaVacia(tColaHistorial *);
void push(tDatosHistorial, tColaHistorial *);
void eliminarNodo(tColaHistorial *);
void visualizarElementos(tColaHistorial *);


void inicializarCola(tColaHistorial *pCola){
	pCola->principio = NULL;
	pCola->final = NULL;
}

bool colaVacia(tColaHistorial *pCola){
	return (pCola->principio == NULL && pCola->final == NULL);
}

void push(tDatosHistorial pDatos, tColaHistorial *pCola){
	tNodo * nuevoNodo;
	
	nuevoNodo = (tNodo *) malloc(sizeof(tNodo));
	
	nuevoNodo->datosHistorial = pDatos;
	nuevoNodo->siguiente = NULL;
			
	if(colaVacia(pCola)) {
		pCola->principio = nuevoNodo;
		pCola->final = nuevoNodo;
	}else {
		pCola->final->siguiente = nuevoNodo;
		pCola->final = nuevoNodo;
	}
}

void eliminarNodo(tColaHistorial *pCola){
	if(!colaVacia(pCola)){
		tNodo * nodoSuprimir = pCola->principio;
			
		if (pCola->principio == pCola->final){
			inicializarCola(pCola);
		}else {
			pCola->principio = nodoSuprimir->siguiente;			
		}
		
		free(nodoSuprimir);
		nodoSuprimir = NULL;
	}
}
	
void visualizarElementos(tColaHistorial *pCola){
	if(colaVacia(pCola)){
		printf("\n\nNo hay movimientos todavia!!\n");	
	}else {
		tNodo * aux = pCola->principio;
		printf("\n\n*** MOVIMIENTOS DE LA CUENTA ***\n");
		printf("MOVIMIENTO | MONTO\n");
		while(aux != NULL){
			switch(aux->datosHistorial.movimiento){
				case 1:
					printf("\nExtraccion |  -%.2f", aux->datosHistorial.monto);
					break;
				case 2:
					printf("\nTransferencia |  -%.2f", aux->datosHistorial.monto);
					break;
				case 3:
					printf("\nDeposito |  +%.2f", aux->datosHistorial.monto);
					break;
			}
			aux = aux->siguiente;
		}
	}
}
