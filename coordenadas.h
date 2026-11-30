/*
 * coordenadas.h
 */

#ifndef COORDENADAS_H_INCLUDED
#define COORDENADAS_H_INCLUDED

typedef struct _coordenadas *coordenadas;

/***********************************************
criaCoordenadas - Criacao da instancia da estrutura associada as coordenadas.
Parametros:
	lat - latitude
	lon - longitude
Retorno: as coordenadas
Precondicoes: 
***********************************************/
coordenadas criaCoordenadas(int lat, int lon);

/***********************************************
destroiCoordenadas - liberta a memoria ocupada pela estrutura associada as coordenadas.
Parametros:
	c - coordenadas 
Retorno: 
Precondicoes: c != NULL
***********************************************/
void destroiCoordenadas(coordenadas c);

/***********************************************
latCoordenadas - retorna a latitude de umas coordenadas.
Parametros:
	c - coordenadas 
Retorno: latitude
Precondicoes: c != NULL
***********************************************/
int latCoordenadas(coordenadas c);

/***********************************************
lonCoordenadas - retorna a longitude de umas coordenadas.
Parametros:
	c - coordenadas 
Retorno: longitude
Precondicoes: c != NULL
***********************************************/
int lonCoordenadas(coordenadas c);

/***********************************************
distanciaCoordenadas - calcula a distancia entre duas coordenadas.
Parametros:
	c1 - primeira coordenada
    c2 - segunda coordenada
    velocidade - velocidade do drone
Retorno: distância
Precondicoes: c1 != NULL, c2 != NULL
***********************************************/
int distanciaCoordenadas(coordenadas c1, coordenadas c2, int velocidade);

#endif