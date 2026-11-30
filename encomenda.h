/*
 * encomenda.h
 */

#ifndef ENCOMENDA_H_INCLUDED
#define ENCOMENDA_H_INCLUDED

#include "coordenadas.h"

typedef struct _encomenda *encomenda;

/***********************************************
criaEncomenda - Criacao da instancia da estrutura associada a encomenda.
Parametros:
	peso - peso da encomenda
    latitude - latitude do destino
    longitude - longitude do destino
    tempoCriacao - momento de criação da encomenda
Retorno: 
Precondicoes: 
***********************************************/
encomenda criaEncomenda(int peso, int latitude, int longitude, int tempoCriacao);

/***********************************************
destroiEncomenda - liberta a memoria ocupada pela estrutura associada a encomenda.
Parametros:
	e - encomenda
Retorno: 
Precondicoes: e != NULL
***********************************************/
void destroiEncomenda(encomenda e);

/***********************************************
associaIdEncomenda - associa um id a uma encoemenda.
Parametros:
	e - encomenda
    g - numero auxiliar, utilizada para associar os ids
Retorno: 
Precondicoes: e != NULL
***********************************************/
void associaIdEncomenda(encomenda e, int g);

/***********************************************
idEncomenda - retorna o id da encomenda.
Parametros:
	e - encomenda
Retorno: id da encomenda
Precondicoes: e != NULL
***********************************************/
int idEncomenda(encomenda e);

/***********************************************
latitudeEncomenda - retorna a latitude da encomenda.
Parametros:
	e - encomenda
Retorno: latitude 
Precondicoes: e != NULL
***********************************************/
int latitudeEncomenda(encomenda e);

/***********************************************
longitudeEncomenda - retorna a longitude da encomenda.
Parametros:
	e - encomenda
Retorno: longitude
Precondicoes: e != NULL
***********************************************/
int longitudeEncomenda(encomenda e);

/***********************************************
destinoEncomenda - retorna as coordenadas da encomenda.
Parametros:
	e - encomenda
Retorno: longitude
Precondicoes: e != NULL
***********************************************/
coordenadas destinoEncomenda(encomenda e);

/***********************************************
pesoEncomenda - retorna o peso da encomenda.
Parametros:
	e - encomenda
Retorno: peso
Precondicoes: e != NULL
***********************************************/
int pesoEncomenda(encomenda e);

/***********************************************
feitaEncomenda - retorna momento em que a encomenda foi feita.
Parametros:
	e - encomenda
Retorno: momento que a encomenda foi feita
Precondicoes: e != NULL
***********************************************/
int feitaEncomenda(encomenda e);

/***********************************************
saiuEncomenda - retorna momento em que a encomenda saiu.
Parametros:
	e - encomenda
Retorno: momento que a encomenda foi saiu
Precondicoes: e != NULL
***********************************************/
int saiuEncomenda(encomenda e);

/***********************************************
chegouEncomenda - retorna momento em que a encomenda chegou.
Parametros:
	e - encomenda
Retorno: momento que a encomenda foi chegou
Precondicoes: e != NULL
***********************************************/
int chegouEncomenda(encomenda e);

void atualizaTempoSaiuEncomenda(encomenda e, int novoTempo);

void atualizaHorasEntregaEncomenda(encomenda e, int tempo);

#endif