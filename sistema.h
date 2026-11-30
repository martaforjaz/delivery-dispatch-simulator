#ifndef SISTEMA_H_INCLUDED
#define SISTEMA_H_INCLUDED

#include "TADs/iterador/iterador.h"

#include "drone.h"
#include "encomenda.h"

typedef struct _sistema *sistema;

/* Prototipos das funcoes associadas ao drone*/

/******************************************
criaSistema - Criacao da instancia da estrutura associada ao sistema.
Parametros:
Retorno: o sistema
Precondicoes:
********************************************/
sistema criaSistema(void);

/******************************************
destroiSistema - liberta a memoria ocupada pela estrutura associada ao sistema.
Parametros:
    s - sistema a destruir
Retorno:
Precondicoes:
    s != NULL
********************************************/
void destroiSistema(sistema s);

/******************************************
nomeBaseSistema - retorna o nome da base do sistema.
Parametros:
    s - sistema
Retorno: nome da base
Precondicoes: s != NULL
********************************************/
char *nomeBaseSistema(sistema s);

/******************************************
tempoNoMomentoSistema - retorna o tempo no momento do sistema.
Parametros:
    s - sistema
Retorno: tempo no momento
Precondicoes: s != NULL
********************************************/
int tempoNoMomentoSistema(sistema s);

/******************************************
tempoAvancaSistema - função que avanca o tempo, consoante o numero de horas dado.
Parametros:
    s - sistema
    n - numero de horas que o sistema deve avancar
Retorno: tempo atualizado
Precondicoes: s != NULL
********************************************/
int tempoAvancaSistema(sistema s, int n);

/******************************************
criaDB - cria um drone basico.
Parametros:
    s - sistema
    cap - capacidade
    alcance - alcance
Retorno: drone basico
Precondicoes: s != NULL
********************************************/
drone criaDB(sistema s, int cap, int alcance);

/******************************************
criaDC - cria um drone coletivo.
Parametros:
    s - sistema
    IDs[] - ids dos drones basicos num coletivo
    numDronesC - numero de drones basicos no coletivo
Retorno: drone coletivo
Precondicoes: s != NULL
********************************************/
drone criaDC(sistema s, int IDs[], int numDronesC);

/******************************************
criaE - cria uma encomenda.
Parametros:
    s - sistema
    peso - peso da encomenda
    latitude - latitute (coordenada) do destino da encomenda
    longitude - longitude (coordenada) do destino da encomenda
    tempoCriacao - momento em que a encomenda foi criada
Retorno: encomenda
Precondicoes: s != NULL
********************************************/
encomenda criaE(sistema s, int peso, int latitude, int longitude, int tempoCriacao);

/******************************************
listarDrones - cria e desolve um iterador para os drones.
Parametros:
    s - sistema
Retorno: iterador para os drones
Precondicoes: s != NULL
********************************************/
iterador listarDrones(sistema s);

/******************************************
listarEncomendas - cria e desolve um iterador para as encomendas.
Parametros:
    s - sistema
Retorno: iterador para as encomendas
Precondicoes: s != NULL
********************************************/
iterador listarEncomendas(sistema s);

/******************************************
existeDrone - verifica, dado um id, se um drone existe.
Parametros:
    s - sistema
    id - id a verificar
Retorno:
        1 - drone existe    
        0 - drone não existe
Precondicoes: s != NULL
********************************************/
int existeDrone(sistema s, int id);

int removeDroneSistema(sistema s, int id);

int despachaEncomendaSistema(sistema s, int id_encomenda, int id_drone);
#endif