#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "coordenadas.h"
#include "sistema.h"
#include "base.h"
#include "encomenda.h"


struct _encomenda{
    int id_encomenda;
    int peso;
    coordenadas destino;//int latitude int longitude
    int momentoEncomendaFeita; //cria
    int momentoEncomendaSaiu; //saida
    int momentoEncomendaChegou; //entrega
};

encomenda criaEncomenda(int peso, int latitude, int longitude, int tempoCriacao){
    
    encomenda e = malloc(sizeof(struct _encomenda));
	if (e == NULL) 
        return NULL;
    e->id_encomenda = 0;
    e->peso = peso;
    e->destino = criaCoordenadas(latitude, longitude);
    e->momentoEncomendaFeita = tempoCriacao;
    e->momentoEncomendaSaiu = 0;
    e->momentoEncomendaChegou = 0;

    return e;
}

void destroiEncomenda(encomenda e){

    free(e);
}

void associaIdEncomenda(encomenda e, int g){
    e->id_encomenda = g + 1000; //1001,1002,1003
}

int idEncomenda(encomenda e){ 

    return e->id_encomenda;
}

int latitudeEncomenda(encomenda e){

    return latCoordenadas(e->destino);
}

int longitudeEncomenda(encomenda e){
    
    return lonCoordenadas(e->destino);
}

coordenadas destinoEncomenda(encomenda e){
	return e->destino;
}

int pesoEncomenda(encomenda e){

    return e->peso;
}

int feitaEncomenda(encomenda e){

    return e->momentoEncomendaFeita;
}

int saiuEncomenda(encomenda e){

    return e->momentoEncomendaSaiu;
}

int chegouEncomenda(encomenda e){

    return e->momentoEncomendaChegou;
}

void atualizaTempoSaiuEncomenda(encomenda e, int novoTempo){

    e->momentoEncomendaSaiu = novoTempo;
}

void atualizaHorasEntregaEncomenda(encomenda e, int tempo){
    e->momentoEncomendaChegou = tempo;
}