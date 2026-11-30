#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "TADs/iterador/iterador.h"
#include "TADs/sequencia/sequencia.h"


#include "coordenadas.h"
#include "drone.h"
#include "encomenda.h"
#include "base.h"

#define CAP	100
#define MAX_IDS 6
#define VELOCIDADE_DRONE 10

struct _base{
	char *nome;
	coordenadas localizacao;
	sequencia drones;
	int totalDrones;
	sequencia encomendas;
	int totalEncomendas;
};

base criaBase(char *nome, coordenadas localizacao){
	base b = malloc(sizeof(struct _base));
	if(b == NULL) 
		return NULL;
	b->nome = strcpy(malloc(sizeof(nome)+1), nome);
	b->localizacao = localizacao;
	b->drones = criaSequencia(CAP, (destroiFun) destroiDrone);
	if(b->drones == NULL){
		free(b);
		return NULL;
	}
	b->totalDrones = 0;
	b->encomendas = criaSequencia(CAP, (destroiFun) destroiEncomenda);
	if(b->encomendas == NULL){
		destroiSequencia(b->drones);
		free(b);
	}

	return b;
}

void destroiBase(base b){
	
	destroiSeqEElems(b->encomendas);
	destroiSeqEElems(b->drones);
	destroiCoordenadas(b->localizacao);
	free(b->nome);
	free(b);
}

char *nomeBase(base b){
	return b->nome;
}

coordenadas localizacaoBase(base b){
	return b->localizacao;
}

int daNDrones(base b){

	return tamanhoSequencia(b->drones);
}

int daNEncomendas(base b){

	return tamanhoSequencia(b->encomendas);
}


drone criaDroneB(base b, int cap, int alcance){

	drone d = criaDroneBasico(cap, alcance);
	adicionaPosSequencia(b->drones, d, tamanhoSequencia(b->drones));
	b->totalDrones++;

	associaIdDrone(d, b->totalDrones); 
	
	return d;
}

drone criaDroneC(base b, int IDs[], int nelems){

    drone aux = NULL;
    int somacap = 0, menoralcance = 1000000000, encontrou = 0;//MAIOR ALCANCE POSSIVEL;
    //id 1 id 2,buscar à sequencia atraves de um for os drones, sequencia buscar o id 1 2 somar a cap, alcance para ver o menor
    for(int i=0; i < tamanhoSequencia(b->drones) ; i++){
        for(int j = 0; j < tamanhoSequencia(b->drones) ; j++){

			if(idDrone(elementoPosSequencia(b->drones, i)) == IDs[j]){ 
				aux = elementoPosSequencia(b->drones, i);
				somacap =+ somacap + capacidadeCargaDrone(aux);

				if(alcanceDrone(aux) < menoralcance){
					menoralcance = alcanceDrone(aux);
					encontrou = 1;
				}
			mudaPertenceDrone(aux); //pertence = 1
			
			}
		}
	}
	if(!encontrou){
		menoralcance = 0;
	}
    drone d = criaDroneCol(somacap , menoralcance);
    adicionaPosSequencia(b->drones, d, tamanhoSequencia(b->drones));
    b->totalDrones++;
    associaIdDrone(d, b->totalDrones);
    associaIdsDroneCol(d, IDs, nelems);
	
	return d;
}

int removeDroneSeqBase(base b, int id){

	drone d = NULL;
	drone aux = NULL;

	int ids[MAX_IDS];
	
	for(int i = 0; i < tamanhoSequencia(b->drones); i++){
		d = elementoPosSequencia(b->drones, i);
		if(idDrone(d) == id){
			
			//se for drone basico
			if(basicoDrone(d) == 1){

				//condicoes
				if(pertenceDrone(d) == 0 && restoVooDrone(d) == 0 && restoManutencaoDrone(d) == 0){ 
					d = removePosSequencia(b->drones, i);
					destroiDrone(d);
					return 1; //correu tudo bem
				}
			}

			//se for drone coletivo
			else{
				
				//condicoes
				if(restoVooDrone(d) == 0){
					
					d = removePosSequencia(b->drones, i);
					idsNoColetivoDrone(d, ids); 

					for(int j = 0; j < tamanhoSequencia(b->drones); j++){
						for(int k = 0; k < numNoColetivoDrone(d); k++){

							if(idDrone(elementoPosSequencia(b->drones, j)) == ids[k]){
								aux = elementoPosSequencia(b->drones, j);

								mudaPertenceDrone(aux); //deixa de pertencer a um coletivo
								vaiParaManutencaoDrone(aux);

							}
						}
					}
					return 1;
				}
	
			}
			
		}
	}
	return 0;
}

encomenda criaEncom(base b, int peso, int latitude, int longitude, int tempoCriacao){

	encomenda e = criaEncomenda(peso, latitude, longitude, tempoCriacao);

	adicionaPosSequencia(b->encomendas, e, tamanhoSequencia(b->encomendas));
	b->totalEncomendas++;

	associaIdEncomenda(e, b->totalEncomendas); 
	
	return e;
}

//passar para o sistema
iterador listarDronesBase(base b){
	iterador itD = iteradorSequencia(b->drones);

	return itD;
}

iterador listarEncomendasBase(base b){
	iterador itE = iteradorSequencia(b->encomendas);

	return itE;
}
	
int existeDroneBase(base b, int id){
	int tam = tamanhoSequencia(b->drones);
	for (int m = 0 ; m < tam ; m++) {
		drone d = elementoPosSequencia(b->drones, m);
			if(idDrone(d) == id)
			return 1; //existe
	}
	return 0;
}

int despachaEncomendaBase(base b, int id_encomenda, int id_drone, int tempo){

    encomenda e = NULL;
    drone d = NULL;
    int distanciaTotal;
	int ids[MAX_IDS], counter = 0;

    //procurar drone 
    for(int m = 0; m < tamanhoSequencia(b->drones); m++){ 

        if(idDrone(elementoPosSequencia(b->drones, m)) == id_drone)
            d = elementoPosSequencia(b->drones, m);
    }

    //procurar encomenda
    for(int g = 0; g < tamanhoSequencia(b->encomendas); g++){ 

        if(idEncomenda(elementoPosSequencia(b->encomendas, g)) == id_encomenda)
            e = elementoPosSequencia(b->encomendas, g);
    }

	distanciaTotal = distanciaCoordenadas(b->localizacao, destinoEncomenda(e), VELOCIDADE_DRONE) * 2;

    if(basicoDrone(d)){ 
        if(pertenceDrone(d))
			counter = 0; //basico que pertence a um coletivo
	}

    if(restoVooDrone(d) == 0 && restoManutencaoDrone(d) == 0 
		&& capacidadeCargaDrone(d) >= pesoEncomenda(e) && alcanceDisponivelDrone(d) >= distanciaTotal){
        
		if(saiuEncomenda(e) == 0){//a encomenda 
            atualizaTempoSaiuEncomenda(e, tempo);
			atualizaHorasVooDrone(d, distanciaTotal);
			counter = 1;
        }
    }
	else
		return 0;

	drone aux = NULL;

	//caso seja coletivo - alterar nos basicos
	if(basicoDrone(d)==0){
		
		idsNoColetivoDrone(d, ids);
			for(int j = 0; j < tamanhoSequencia(b->drones); j++){
				for(int k = 0; k < numNoColetivoDrone(d); k++){

					if(idDrone(elementoPosSequencia(b->drones, j)) == ids[k]){
						aux = elementoPosSequencia(b->drones, j);
						
						atualizaHorasVooDrone(aux, distanciaTotal);
						counter = 1;
					}
				}
			}
	}

	// quando coordenadas (0,0)
	if(calculoTempoEntregaBase(b, e) == tempo){
		atualizaHorasEntregaEncomenda(e, calculoTempoEntregaBase(b, e));	
		vaiParaManutencaoDrone(d);
	}

	return counter;
}

void avancaUmaHoraBase(base b, int tempo){
	drone auxD = NULL;
	encomenda auxE = NULL;

	for(int i = 0; i < tamanhoSequencia(b->drones); i++){
		auxD = elementoPosSequencia(b->drones, i);
		avancaUmaHoraDrone(auxD);
	}

	for(int k = 0; k < tamanhoSequencia(b->encomendas); k++){
		auxE = elementoPosSequencia(b->encomendas, k);
		
		if(calculoTempoEntregaBase(b, auxE) == tempo){
			atualizaHorasEntregaEncomenda(auxE, calculoTempoEntregaBase(b, auxE));	
		}
	}
}

int calculoTempoEntregaBase(base b, encomenda e){
	int distanciaDestino = distanciaCoordenadas(b->localizacao, destinoEncomenda(e), VELOCIDADE_DRONE);
	int duracaoViagem = distanciaDestino / 10; //tempo q demora a entregar encomenda
	int tempoEntrega = duracaoViagem + saiuEncomenda(e); // tempo atual + duracao viagem

	return tempoEntrega;
}