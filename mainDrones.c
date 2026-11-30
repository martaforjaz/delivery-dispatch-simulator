#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdio.h>

#include "TADs/iterador/iterador.h"

#include "encomenda.h"
#include "drone.h"
#include "sistema.h"
#include "base.h"

//MUDAR NOME DE COMANDOS
//NAO TER FUNCOES COM MAIS DE 1 FOR E METER ALGUMAS COISAS NO SISTEMA

#define MAX_LINHA	80
#define MAX_IDS 6
#define CAP 100

void invalido(void){
	printf("Dados invalidos\n");
}

void proibido(void){
	printf("Nao pode fazer isso\n");
}

/*void txtColetivo(drone d, char *txt){
	char aux[MAX_LINHA];							
	sprintf(txt, "%s", "");							
	if (basicoDrone(d))
		return;
	iterador it = iteradorColetivoDrone(d);
	sprintf(txt, ", elems=(");
	while (temSeguinteIterador(it)){
		drone d = seguinteIterador(it);		
		if (temSeguinteIterador(it))
			sprintf(aux, "%i ", idDrone(d));
		else
			sprintf(aux, "%i", idDrone(d));
		strcat(txt, aux);
	}
	strcat(txt, ")");
	destroiIterador(it);
}*/


void txtDrone(drone d, char *txt){
	char *cat = basicoDrone(d) ? "basico" : "coletivo";
	int id = idDrone(d);
	int cap = capacidadeCargaDrone(d);
	int alc = alcanceDrone(d);
	int alcD = alcanceDisponivelDrone(d);
	int voo = restoVooDrone(d);
	int man = restoManutencaoDrone(d);

	//char aux[MAX_LINHA];
	//txtColetivo(d, aux);
	sprintf(txt, "drone(cat=%s, id=%d, cap=%d, alc=%d/%d, voo=%d, manut=%d)",
		cat, id, cap, alcD, alc, voo, man);
}

void cmdB(sistema s, char *linha){
	char txt[200];
	char ignora;
	int capacidade = 0,alcance = 0;
	int auxiliar = 0;

	int n = sscanf(linha,"%c %d %d %d", &ignora, &capacidade, &alcance, &auxiliar); // >3 comando invalido

	if (n!=3 || capacidade<0 || alcance<0){ 
			invalido(); 
			return; 
	}
	drone d = criaDB(s, capacidade, alcance);
	txtDrone(d, txt);

	printf("Adicionado %s\n", txt);	
}

void cmdC(sistema s, char *linha){
	//char txt[200];
	char ignora;
	int n = 0, ids[MAX_IDS];
	int auxiliar = 0; //>8 comando invalido

	for(int i = 0; i < MAX_IDS; i++){
		ids[i] = 0;
	}

	n = sscanf(linha,"%c %d %d %d %d %d %d %d", &ignora, &ids[0], &ids[1], &ids[2], &ids[3], &ids[4], &ids[5], &auxiliar);
	//printf("%d", n);
	
	if(n > 7) { 
		invalido(); 
		return; 
	}

	for(int g = 0; g < (n-1); g++){
		if(ids[g] < 0){ //se for negtivo
			invalido();
			return;
		}
		if(existeDrone(s, ids[g]) == 0){ //se id nao existir
			proibido();
			return;		
		}
	}
	
	iterador itD = listarDrones(s);

	while(temSeguinteIterador(itD)){
		drone d = seguinteIterador(itD);
		for(int m = 0; m < MAX_IDS ; m++){
				if(idDrone(d) == ids[m]){
					if((basicoDrone(d) == 0) || pertenceDrone(d) == 1){
						proibido(); 
						return;
					}
				}
		}
	}
	destroiIterador(itD);


	n = n - 1;
	drone d = criaDC(s, ids, n);

	char *cat = basicoDrone(d) ? "basico" : "coletivo";
	int id = idDrone(d);
	int cap = capacidadeCargaDrone(d);
	int alc = alcanceDrone(d);
	int alcD = alcanceDisponivelDrone(d);
	int voo = restoVooDrone(d);
	int man = restoManutencaoDrone(d);

	printf("Adicionado drone(cat=%s, id=%d, cap=%d, alc=%d/%d, voo=%d, manut=%d, elems=(", cat, id, cap, alcD, alc, voo, man);	
	for(int i = 0; i < (n-1); i++ ){
		printf("%d ", ids[i]);		
	}
	if(n!=0)
		printf("%d))\n", ids[(n-1)]);
	else
		printf("))\n");
}

void cmdE(sistema s, char *linha){
    char ignora;
    int peso, latitude, longuitude;
	int tempoCriacao = tempoNoMomentoSistema(s);
	int tempoSaida, tempoEntregue;
	int auxiliar; //>5 comando invalido

    if (sscanf(linha,"%c %d %d %d %d", &ignora, &peso, &latitude, &longuitude, &auxiliar) != 4)
        { invalido(); return; }
	if(peso < 0)
		{ invalido(); return; }

    encomenda e = criaE(s, peso, latitude, longuitude, tempoCriacao);

    int idE = idEncomenda(e);
    peso = pesoEncomenda(e);
    latitude = latitudeEncomenda(e);
    longuitude = longitudeEncomenda(e);
	tempoSaida = saiuEncomenda(e);
	tempoEntregue = chegouEncomenda(e);

    printf("Adicionada encomenda(id=%d, peso=%d, coord=(%d,%d), cria=%d, saida=%d, entrega=%d)\n", 
		idE , peso, latitude, longuitude, tempoCriacao, tempoSaida, tempoEntregue);
}

void cmdD(sistema s, char *linha){
    char ignora;
    int extra, id_encomenda, id_drone, n;

    n = sscanf(linha, "%c %d %d %d", &ignora, &id_encomenda, &id_drone, &extra);

    if(n!=3){ invalido(); return; }

    if(despachaEncomendaSistema(s, id_encomenda, id_drone))
        printf("Encomenda %d enviada pelo drone %d\n", id_encomenda, id_drone);
    else{
        proibido();
        return;
    }
}

void cmdL(sistema s, char *linha){
	char ignora;

	if (sscanf(linha,"%c", &ignora) != 1)
        { invalido(); return; }

	iterador itD = listarDrones(s);
	//listar drones
	while(temSeguinteIterador(itD)){
		drone d = seguinteIterador(itD);

		char *cat = basicoDrone(d) ? "basico" : "coletivo";
		int id = idDrone(d);
		int cap = capacidadeCargaDrone(d);
		int alc = alcanceDrone(d);
		int alcD = alcanceDisponivelDrone(d);
		int voo = restoVooDrone(d);
		int man = restoManutencaoDrone(d);
		int nCol = numNoColetivoDrone(d); //numero de drones no coletivo
		int ids[MAX_IDS];

		idsNoColetivoDrone(d, ids);

		//listas drones basicos
		if(basicoDrone(d))
			printf("drone(cat=%s, id=%d, cap=%d, alc=%d/%d, voo=%d, manut=%d)\n", cat, id, cap, alcD, alc, voo, man);
		else{
		//listar drones coletivos
			printf("drone(cat=%s, id=%d, cap=%d, alc=%d/%d, voo=%d, manut=%d, elems=(", cat, id, cap, alcD, alc, voo, man);	
			for(int i = 0; i < (nCol-1); i++ ){
				printf("%d ", ids[i]);		
			}
			if(nCol!=0)
			printf("%d))\n", ids[(nCol-1)]);
			else
			printf("))\n");
		}	
	}
	destroiIterador(itD);

	iterador itE = listarEncomendas(s);
	//listar encomendas
	while(temSeguinteIterador(itE)){
		encomenda e = seguinteIterador(itE);

		int idE = idEncomenda(e);
    	int peso = pesoEncomenda(e);
   		int latitude = latitudeEncomenda(e);
    	int longuitude = longitudeEncomenda(e);
		int tempoCriacao = feitaEncomenda(e);
		int tempoSaida = saiuEncomenda(e);
		int tempoEntregue = chegouEncomenda(e);

    	printf("encomenda(id=%d, peso=%d, coord=(%d,%d), cria=%d, saida=%d, entrega=%d)\n", idE , peso, latitude, longuitude, tempoCriacao, tempoSaida, tempoEntregue);
	}
	destroiIterador(itE);
}

void cmdR(sistema s, char *linha){
	char ignora;
	int extra, id, n;

	n = sscanf(linha, "%c %d %d", &ignora, &id, &extra);

	if(n!=2){ invalido(); return; }

	if (removeDroneSistema(s, id))
		printf("Removido o drone %d\n", id);
	else
		proibido();

}

void cmdT(sistema s, char *linha){
	char ignora;
	int horas, extra;
	if (sscanf(linha,"%c %d %d", &ignora, &horas, &extra) != 2)
		{ invalido(); return; }
	if(horas < 0)
		{ invalido(); return; }
	horas = tempoAvancaSistema(s, horas);
	printf("O novo tempo e' %d\n", horas);	
}

void cmdMenu(void){
	printf("Menu:\n");
	printf("  B - cria um novo drone Basico e regista-o na base\n");
	printf("  C - cria um novo drone Coletivo e regista-o na base\n");
	printf("  D - Despacha uma encomenda usando um drone\n");
	printf("  E - cria uma nova Encomenda\n");
	printf("  L - Lista drones e encomendas\n");
	printf("  R - Remove drone da base e destroi-o\n");
	printf("  T - avanca o Tempo um dado numero de horas\n");
	printf("  ? - mostra os comandos disponiveis\n");
	printf("  . - finaliza a execucao do programa\n");
}

void interpretador(sistema s){
	char linha[MAX_LINHA], cmd;
	do {
		printf("> ");
		if (fgets(linha, MAX_LINHA, stdin) == NULL){
			printf("\n");	// input terminou inopinadamente...
			break;
		}
		cmd = toupper((unsigned char)linha[0]);
		switch (cmd){
			case 'T': cmdT(s, linha); break;
			case '?': cmdMenu(); break;
			case 'B': cmdB(s, linha); break;
			case 'C': cmdC(s, linha); break;
			case 'E': cmdE(s, linha); break;
			case 'L': cmdL(s, linha); break;
			case 'R': cmdR(s, linha); break;
			case 'D': cmdD(s, linha); break;
			case '.': break;
			case '\n': break;
			default: printf("Comando invalido\n"); break;
		}
	} while (cmd != '.');
	printf ("Obrigado. Volte sempre!\n");
}

int main(void){
	sistema s = criaSistema();
	interpretador(s);
	destroiSistema(s);
	return 0;
}


