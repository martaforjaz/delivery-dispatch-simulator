#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "TADs/iterador/iterador.h"
#include "TADs/sequencia/sequencia.h"

#include "base.h"
#include "drone.h"

#define VELOCIDADE_DRONE 10

struct _drone{
    int id_drone;
    int cap_carga;
    int alcance_inicial;
    int alcance_disponivel;
    int horasdevoo; //0 se não estiver a voar, numero diferente de 0 corresponde as horas de voo que restam
    int manutencao; //0 não esta em manutenção, numero diferente de 0 corresponde as horas que faltam para acabar a manutenção
    int categoria; //1 se basico, 0 se coletivo
    int pertence; // 1-se pertence a um coletivo 0- não pertence
    //-----------------------------------------
    int idsNoColetivo[6]; 
    int numDronesNoColetivo;
};

drone criaDroneBasico(int cap, int alcance){
    
    drone d = malloc(sizeof(struct _drone));
	if (d == NULL) 
        return NULL;
    d->id_drone = 0;
    d->cap_carga = cap;
    d->alcance_inicial = alcance;
    d->alcance_disponivel = alcance;
    d->horasdevoo = 0;
    d->manutencao = 0;
    d->categoria = 1;
    d->numDronesNoColetivo = 0;
    d->pertence = 0;

    return d;
}

drone criaDroneCol(int cap, int alcance){
    
    drone d = malloc(sizeof(struct _drone));
	if (d == NULL) 
        return NULL;
    d->id_drone = 0;
    d->cap_carga = cap;
    d->alcance_inicial = alcance;
    d->alcance_disponivel = alcance;
    d->horasdevoo = 0;
    d->manutencao = 0;
    d->categoria = 0;
    //d->numDronesNoColetivo = 0;
    d->pertence = 0;

    return d;
}
void associaIdDrone(drone d, int m){

    d->id_drone = m;
}

int idDrone(drone d){

    return d->id_drone;
}

void associaIdsDroneCol(drone d, int IDs[], int numero){

    for(int i = 0; i < numero; i++){
        d->idsNoColetivo[i] = IDs[i];
    }

    d->numDronesNoColetivo = numero;
}

void destroiDrone(drone d){

    free(d);
}

int capacidadeCargaDrone(drone d){

    return d->cap_carga;
}

int alcanceDrone(drone d){

    return d->alcance_inicial;
}

int alcanceDisponivelDrone(drone d){

    return d->alcance_disponivel;
}

int restoVooDrone(drone d){

    return d->horasdevoo;
}

void atualizaHorasVooDrone(drone d, int distancia){
   
    d->horasdevoo = distancia / VELOCIDADE_DRONE; //10km -- 1h , distancia -- x
}

int restoManutencaoDrone(drone d){

    return d->manutencao;
}

void vaiParaManutencaoDrone(drone d){
    d->manutencao = 3;
}

int basicoDrone(drone d){

    return d->categoria;
}

int pertenceDrone(drone d){
    return d->pertence; 
}

void mudaPertenceDrone(drone d){
    if(d->pertence)
        d->pertence=0;
    else
        d->pertence=1;
}

void idsNoColetivoDrone(drone d, int ids[]){

    for(int i = 0; i < d->numDronesNoColetivo; i++){
        ids[i] = d->idsNoColetivo[i];
    }
}

int numNoColetivoDrone(drone d){

    return d->numDronesNoColetivo;
}

void avancaUmaHoraDrone(drone d){

    //passa uma hora se tiver a voar
    if(d->horasdevoo != 0){
        d->horasdevoo = d->horasdevoo - 1;
        d->alcance_disponivel = d->alcance_disponivel - 10;

        //para n ter alcance negativo
        if(d->alcance_disponivel < 0){
            d->alcance_disponivel = 0;
        }
    }
    
    //passa uma hora se tiver na manutencao
    if(d->manutencao != 0){
        d->manutencao = d->manutencao - 1;

        if(d->manutencao == 0)
        d->alcance_disponivel = d->alcance_inicial;
    }   
    
    //para um drone que ja despachou uma encomenda
    //se ja nao tiver a voar e nao tiver na manutencao já
    if(d->categoria == 1 && d->pertence == 0 ){
        
        if(d->horasdevoo == 0 && d->manutencao == 0 && (d->alcance_disponivel != d->alcance_inicial))
            d->manutencao = 3;
    }
    
}
