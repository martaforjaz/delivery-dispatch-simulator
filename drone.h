/*
 * drone.h
 */

#ifndef DRONE_H_INCLUDED
#define DRONE_H_INCLUDED

typedef struct _drone *drone;

/***********************************************
criaDroneBasico - Criacao da instancia da estrutura associada ao drone basico.
Parametros:
	cap - capacidade do drone
    alcance - alcance do drone
Retorno: drone basico
Precondicoes:
***********************************************/
drone criaDroneBasico(int cap, int alcance);

/***********************************************
criaDroneCol - Criacao da instancia da estrutura associada ao drone coletivo.
Parametros:
	cap - capacidade do drone
    alcance - alcance do drone
Retorno: drone coletivo
Precondicoes:
***********************************************/
drone criaDroneCol(int cap, int alcance);

/***********************************************
associaIdDrone - associa o id ao drone correspondente.
Parametros:
	d - drone
    m - numero do id
Retorno: 
Precondicoes: d =! NULL
***********************************************/
void associaIdDrone(drone d, int m);

/***********************************************
idDrone - retorna o numero do id do drone.
Parametros:
	d - drone
Retorno: o id do drone
Precondicoes: d =! NULL
***********************************************/
int idDrone(drone d);

/***********************************************
associaIdsDroneCol - associa os ids de drones basicos num vetor, correspondente a um drone coletivo.
Parametros:
	d - drone
    IDs[] - vetor dos vários ids no drone coletivo
    numero - numero de drones 
Retorno: 
Precondicoes: d =! NULL
***********************************************/
void associaIdsDroneCol(drone d, int IDs[], int numero);

/***********************************************
destroiDrone - liberta a memoria ocupada pela estrutura associada ao drone.
Parametros:
	d - drone
Retorno: 
Precondicoes: d =! NULL
***********************************************/
void destroiDrone(drone d);

/***********************************************
capacidadeCargaDrone - retorna a capacidade de carga do drone.
Parametros:
	d - drone
Retorno: capacidade do drone
Precondicoes: d =! NULL
***********************************************/
int capacidadeCargaDrone(drone d);

/***********************************************
alcanceDrone - retorna o alcance inicial do drone.
Parametros:
	d - drone
Retorno: alcance inicial do drone
Precondicoes: d =! NULL
***********************************************/
int alcanceDrone(drone d);

/***********************************************
alcanceDisponivelDrone - retorna o alcance disponivel do drone.
Parametros:
	d - drone
Retorno: alcance disponivel do drone
Precondicoes: d =! NULL
***********************************************/
int alcanceDisponivelDrone(drone d);

/***********************************************
restoVooDrone - retorna um valor positivo N significa que o drone está em voo e que restam N horas de viagem.
Parametros:
	d - drone
Retorno: horas que restam de viagem
Precondicoes: d =! NULL
***********************************************/
int restoVooDrone(drone d);

/***********************************************
restoManutencaoDrone - retorna um valor positivo N significa que o drone esta em manutenção e que restam N horas de manutenção.
Parametros:
	d - drone
Retorno: horas que restam de manutencao
Precondicoes: d =! NULL
***********************************************/
int restoManutencaoDrone(drone d);

void vaiParaManutencaoDrone(drone d);

/***********************************************
basicoDrone - retorna a categoria (basico ou coletivo) do drone.
Parametros:
	d - drone
Retorno: categoria do drone
            1 - drone basico
            0 - drone coletivo
Precondicoes: d =! NULL
***********************************************/
int basicoDrone(drone d);

/***********************************************
pertenceDrone - retorna se o drone pertence ou nao a um coletivo.
Parametros:
	d - drone
Retorno: 
            1 - pertence
            0 - não pertence 
Precondicoes: d =! NULL
***********************************************/
int pertenceDrone(drone d);

/***********************************************
mudaPertenceDrone - altera o estado da variavel pertence do drone.
Parametros:
	d - drone
Retorno: 
Precondicoes: d =! NULL
***********************************************/
void mudaPertenceDrone(drone d);

/***********************************************
idsNoColetivoDrone - coloca os ids (dos drones basicos) associados a um drone coletivo num vetor temporario.
Parametros:
	d - drone
    ids[] - vetor de ids (dos drones basicos) do drone coletivo
Retorno: 
Precondicoes: d =! NULL
***********************************************/
void idsNoColetivoDrone(drone d, int ids[]);

/***********************************************
numNoColetivoDrone - retorna o numero de drones no drone coletivo.
Parametros:
	d - drone
Retorno: numero de drones num drone coletivo
Precondicoes: d =! NULL
***********************************************/
int numNoColetivoDrone(drone d);

void avancaUmaHoraDrone(drone d);

void atualizaHorasVooDrone(drone d, int distancia);

#endif