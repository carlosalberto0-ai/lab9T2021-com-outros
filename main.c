#define E 3

#if E == 3
#include "stdio.h"
#include "stdlib.h"

#define TAM 7
typedef struct nohash {
	int chave;
	double valor;
	struct nohash *prox;
} nohash;

typedef struct {
	nohash* baldes[TAM];
	int quantidade;
}tabelahash;

void inicializarhash(tabelahash* t);
int hash(int chave);
nohash* buscar(tabelahash* t, int chave, int* inspecoes);
int inserir(tabelahash* t, int chave, double valor);
int remover(tabelahash* t, int chave);
void destruir(tabelahash* t);

int main() {
	tabelahash minhatabelahash;
	inicializarhash(&minhatabelahash);
	int insp;
	buscar(&minhatabelahash, 17, &insp);

	inserir(&minhatabelahash, 10, 3.0);
	inserir(&minhatabelahash, 17, 2.7);
	inserir(&minhatabelahash, 24, 3.2);

	buscar(&minhatabelahash, 10, &insp);
	remover(&minhatabelahash,10);

	destruir(&minhatabelahash); 

	 
	return 0;
}

void inicializarhash(tabelahash* t) {
	for (int i = t->quantidade = 0; i < TAM - 1; t->baldes[i++] = NULL);
}

int hash(int chave) {
	return chave % TAM;
}

nohash* buscar(tabelahash* t, int chave, int* inspecoes) {
	if (t == NULL || chave < 0) return NULL;

	*inspecoes = 0;
	int i = hash(chave);
	nohash* p = t->baldes[i];
	while (p != NULL) {
		(*inspecoes)++;
		if (p->chave == chave) return p;
		p = p->prox;
	}
	return NULL;
}

int inserir(tabelahash* t, int chave, double valor) {
	if (t == NULL || chave < 0 ) return 0;
	int insp;
	//verifica se existe

	nohash* p = buscar(t, chave, &insp);

	if (p != NULL) {
		p->valor = valor;
		return 1;
	}

	// criar nó 
	nohash* novo = malloc(sizeof * novo);
	if (novo == NULL) return 0;

	novo->chave = chave;
	novo->valor = valor;
	novo->prox = NULL;

	int i = hash(chave);
	novo->prox = t->baldes[i];
	t->baldes[i] = novo;
	t->quantidade++;
	return 1;
}

int remover(tabelahash* t, int chave) {
	if (t == NULL || chave < 0) return 0;

	int i = hash(chave);
	nohash* ant = NULL;
	nohash* p = t->baldes[i];

	while (p != NULL) {
		if (p->chave == chave) {
			break;
		}
		ant = p;
		p = p->prox;
	}
	// p é nulo
	if (p == NULL) return 0;
	// p contem o endereço
	if (ant == NULL) { // p aponta para o first of the list}
		t->baldes[i] = p->prox;
	}
	else {
		ant->prox = p->prox;
	}
	free(p);
	t->quantidade--;
	return 1;
}

void destruir(tabelahash* t) {
	if (t == NULL) return;

	for (int i = 0; i < TAM - 1; i++) {
		nohash* p = t->baldes[i];
		while (p != NULL) {
			//destroi a lista
			nohash* morto = p;
			p = p->prox;
			free(morto);
		}
		t->baldes[i] = NULL;
	}
	t->quantidade = 0;
}

#endif

#if E == 7
#include "stdio.h"
#include "stdlib.h"


int main() {

	return 0;
}

#endif