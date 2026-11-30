/*
 * dicionarioVetor.c
*/

#include <stdbool.h>
#include <limits.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "../iterador/iterador.h"
#include "../iterador/iteradorOrdenado.h"
#include "../dicionario/dicionario.h"

/* Estrutura de dados do tipo de dados: dicionario ---> as chaves nao podem ser repetidas */
struct _dicionario{
	void ** chaves;	/* vetor das chaves */
	void ** elems;	/* vetor dos elementos */
	int numElems;
	int capacidade;
	comparaFun comparaChaves;
	destroiFun destroiChave, destroiElem;
};

dicionario criaDicionario(int cap, comparaFun comparaChaves, destroiFun destroiChave, destroiFun destroiElem) {
	if (cap < 1) cap = 1;
	dicionario d = malloc(sizeof(struct _dicionario));
	if (d == NULL) return NULL;
	d->chaves = malloc(sizeof(void *) * cap);
	if (d->chaves == NULL) { free(d); return NULL; }	
	d->elems = malloc(sizeof(void *) * cap);
	if (d->elems == NULL) { free(d->chaves); free(d); return NULL; }
	d->numElems = 0;
	d->capacidade = cap;
	d->comparaChaves = comparaChaves;
	d->destroiChave = destroiChave;
	d->destroiElem = destroiElem;
	return d;
}

void destroiDicionario (dicionario d){
	for (int i = 0; i < d->numElems; i++)
		d->destroiChave(d->chaves[i]);
	free(d->chaves);
	free(d->elems);
	free(d);
}

void destroiDicEElems(dicionario d){
	for (int i = 0; i < d->numElems; i++){
		d->destroiChave(d->chaves[i]);
		d->destroiElem(d->elems[i]);
	}
	free(d->chaves);
	free(d->elems);
	free(d);
}

bool vazioDicionario(dicionario d){
	return d->numElems == 0;
}

int tamanhoDicionario(dicionario d){
	return d->numElems;
}

int posElemDicionario(dicionario d, void * ch){
	for (int i = 0; i < d->numElems; i++)
		if (d->comparaChaves(ch, d->chaves[i]) == 0)
			return i;
	return -1;
}

bool existeElemDicionario(dicionario d, void * ch){
	return posElemDicionario(d, ch) != -1;
}

void * elementoDicionario(dicionario d, void * ch){
	int pos = posElemDicionario(d, ch);
	if (pos != -1)
		return d->elems[pos];
	return NULL;
}

static bool incDicionario(dicionario d){
	if (d->capacidade > INT_MAX / 2 ||
	    (size_t)d->capacidade > SIZE_MAX / (2 * sizeof(void *)))
		return false;
	int novaCapacidade = d->capacidade * 2;
	void **chaves2 = malloc(sizeof(void *) * novaCapacidade);
	void **elems2 = malloc(sizeof(void *) * novaCapacidade);
	if (!chaves2 || !elems2) {
		free(chaves2);
		free(elems2);
		return false;
	}
	size_t bytes = sizeof(void *) * d->numElems;
	memcpy(chaves2, d->chaves, bytes);
	memcpy(elems2, d->elems, bytes);
	free(d->chaves);
	free(d->elems);
	d->chaves = chaves2;
	d->elems = elems2;
	d->capacidade = novaCapacidade;
	return true;
}

bool adicionaElemDicionario(dicionario d, void * ch, void * elem){
	int pos = posElemDicionario(d,ch);
	if (pos != -1)
		return false;
	if (d->numElems == d->capacidade && !incDicionario(d))
		return false;
	d->chaves[d->numElems] = ch;
	d->elems[d->numElems++] = elem;
	return true;
}

void * removeElemDicionario(dicionario d, void * ch){
	void * elem;
	int pos = posElemDicionario(d,ch);
	if (pos == -1)
		return NULL;
	elem = d->elems[pos];
	d->destroiChave(d->chaves[pos]);
	d->numElems--;
	d->chaves[pos] = d->chaves[d->numElems];
	d->elems[pos] = d->elems[d->numElems];
	return elem;
}

iterador iteradorDicionario(dicionario d){
	void **v = copiaVetor(d->elems, d->numElems);
	return criaIterador(v, d->numElems);
}

iterador iteradorChavesDicionario(dicionario d){
	void **v = copiaVetor(d->chaves, d->numElems);
	return criaIterador(v, d->numElems);
}

iterador iteradorOrdenadoChavesDicionario(dicionario d){
	void **v = copiaVetor(d->chaves, d->numElems);
	return criaIteradorOrdenado(v, d->numElems, d->comparaChaves);
}
