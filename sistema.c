#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "TADs/iterador/iterador.h"

#include "encomenda.h"
#include "drone.h"
#include "coordenadas.h"
#include "base.h"
#include "sistema.h"

// MUDAR NOMES PARA TER SISTEMA NO FINAL

#define TEMPO_ORIGEM	0
#define MAX_IDS 6

struct _sistema{
	base base;
	int tempoCorrente;
};

sistema criaSistema(){
	sistema s = malloc(sizeof(struct _sistema));
	if (s == NULL) return NULL;
   
	s->base = criaBase("FCT", criaCoordenadas(0,0));
	if (s->base == NULL) { free(s); return NULL;}
	
	s->tempoCorrente = TEMPO_ORIGEM;
	return s;
}

void destroiSistema(sistema s){
	destroiBase(s->base);
	free(s);
}

char *nomeBaseSistema(sistema s){
	return nomeBase(s->base);
}

int tempoNoMomentoSistema(sistema s){
	return s->tempoCorrente;
}

int tempoAvancaSistema(sistema s, int n){ 
	for (int i = 0; i < n; i++){ 
		avancaUmaHoraBase(s->base, ++s->tempoCorrente); 
	}
	return s->tempoCorrente;
}

drone criaDB(sistema s, int cap, int alcance){
	
	return criaDroneB(s->base, cap, alcance);
}

drone criaDC(sistema s, int IDs[], int numDronesC){

	return criaDroneC(s->base, IDs, numDronesC);
}

encomenda criaE(sistema s, int peso, int latitude, int longitude, int tempoCriacao){

	return criaEncom(s->base, peso, latitude, longitude, tempoCriacao);
}

//recebe da base para passar a main
iterador listarDrones(sistema s){

	return listarDronesBase(s->base);
}

iterador listarEncomendas(sistema s){
	
	return listarEncomendasBase(s->base);
}

int existeDrone(sistema s, int id){

	return existeDroneBase(s->base, id);
}

int removeDroneSistema(sistema s, int id){

	return removeDroneSeqBase(s->base, id);
}

int despachaEncomendaSistema(sistema s, int id_encomenda, int id_drone){

    return despachaEncomendaBase(s->base, id_encomenda, id_drone, s->tempoCorrente);
}