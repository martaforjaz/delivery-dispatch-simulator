/*
 * base.h
 */

#ifndef BASE_H_INCLUDED
#define BASE_H_INCLUDED

#include "coordenadas.h"
#include "drone.h"
#include "encomenda.h"

typedef struct _base *base;

/* Prototipos das funcoes associadas à base */

/***********************************************
criaBase - Criacao da instancia da estrutura associada a base.
Parametros:
	nome - nome da base
	localização - localizacao da base
Retorno: a base
Precondicoes: 
***********************************************/
base criaBase(char *nome, coordenadas localizacao);

/***********************************************
destroiBase - liberta a memoria ocupada pela estrutura associada a base.
Parametros:
	b - base a destruir  (void)
Retorno: 
Precondicoes: b =! NULL
***********************************************/
void destroiBase(base b);

/***********************************************
nomeBase - devolve o nome da base.
Parametros:
	b - base
Retorno: nome da base
Precondicoes: b =! NULL
***********************************************/
char *nomeBase(base b);

/***********************************************
avancaUmaHoraBase - 
Parametros:
	b - base
    tempo - 
Retorno:
Precondicoes: b =! NULL
***********************************************/
void avancaUmaHoraBase(base b, int tempo);

/***********************************************
daNDrones - da numero de drones.
Parametros:
	b - base 
Retorno: numero de drones
Precondicoes: b =! NULL
***********************************************/
int daNDrones(base b);

/***********************************************
daNEncomendas - da numero de encomendas.
Parametros:
	b - base
Retorno: numero de encomendas
Precondicoes: b =! NULL
***********************************************/
int daNEncomendas(base b);

/***********************************************
criaDroneB - cria um drone basico.
Parametros:
	b - base
    cap - capacidade do drone 
    alcance - alcance do drone
Retorno: drone basico
Precondicoes: b =! NULL
***********************************************/
drone criaDroneB(base b, int cap, int alcance);

/***********************************************
criaDroneC - cria um drone coletivo.
Parametros:
	b - base
    IDs[] - ids dos drones basicos num drone coletivo
    nelems - numero de drones basicos no coletivo
Retorno: drone coletivo
Precondicoes: b =! NULL
***********************************************/
drone criaDroneC(base b, int IDs[], int nelems);

/***********************************************
removeDroneSeqBase - remove um drone da sequencia na base e destroi o drone.
Parametros:
	b - base
    id - id do drone a ser destruido
    nelems - numero de drones basicos no coletivo
Retorno: 
    1 - correu bem
    0 - correu mal
Precondicoes: b =! NULL
***********************************************/
int removeDroneSeqBase(base b, int id);

/***********************************************
criaEncom - cria uma encomenda.
Parametros:
	b - base
    peso - peso da encomenda
    latitude - latitude (coordenadas) do destino da encomenda
    longitude - longitude (coordenadas) do destino da encomenda
    tempoCriacao - momento em que a encomenda foi criada
Retorno:
Precondicoes: b =! NULL
***********************************************/
encomenda criaEncom(base b, int peso, int latitute, int longitude, int tempoCriacao);

/***********************************************
listarDronesBase - cria e devolve um iterador para os drones.
Parametros:
	b - base
Retorno: iterador
Precondicoes: b =! NULL
***********************************************/
iterador listarDronesBase(base b);

/***********************************************
listarEncomendasBase - cria e devolve um iterador para as encomendas.
Parametros:
	b - base
    Retorno: iterador
Precondicoes: b =! NULL
***********************************************/
iterador listarEncomendasBase(base b);

/***********************************************
existeDroneBase - verifica, dado um id, se um drone existe.
Parametros:
	b - base
    id - id do drone
    Retorno: 
        1 - drone existe    
        0 - drone não existe
Precondicoes: b =! NULL
***********************************************/
int existeDroneBase(base b, int id);

int despachaEncomendaBase(base b, int id_encomenda, int id_drone, int tempo);

int calculoTempoEntregaBase(base b, encomenda e);

#endif