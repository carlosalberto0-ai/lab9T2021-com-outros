#define E 5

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

#if E == 5 // ABB
#include "stdio.h"
#include "stdlib.h"

typedef struct arvore {
	int chave;
	struct noaravore* esq, * dir;
}noarvore;

noarvore* criarno(int chave);
int inserir(noarvore** a, int chave);
noarvore* buscar(noarvore* a, int chave, int *insp);
void emordem(noarvore* raiz);
void emordemrev(noarvore* raiz);
void liberar(noarvore* raiz);

int main() {
	noarvore* minhaarvore = NULL;
	inserir(&minhaarvore, 40);
	inserir(&minhaarvore, 20);
	inserir(&minhaarvore, 60);
	int insp; // insp é a quantidade de niveis 
	buscar(minhaarvore, 20, &insp);

	emordem(minhaarvore);
	printf("\n");
	 
	emordemrev(minhaarvore);
	printf("\n");

	liberar(minhaarvore);
	minhaarvore = NULL;

	return 0;
}

noarvore* criarno(int chave) {
	noarvore* novo = malloc(sizeof * novo);
	if (novo == NULL) return NULL;
	novo->chave = chave;
	novo->esq = novo->dir = NULL;
	return novo;
}
// insere um nó
// 1 -- ok, 0 -- chave repetida, -1 -- falha no malloc
int inserir(noarvore** a, int chave) {
	if (a == NULL || chave < 0) return -1;
	
	noarvore* pai = NULL;
	noarvore* atual = *a;
	
	while (atual != NULL) {
		pai = atual;
		if (chave == atual->chave) return 0;
		 else if (chave < atual->chave) atual = atual->esq;
		else atual = atual->dir;
	}
	
	noarvore* novo = criarno(chave);
	if (novo == NULL) return -1;

	
	if (pai == NULL) *a = novo; // primeiro nó
	else if (chave < pai->chave) pai->esq = novo;
	else pai->dir = novo;
	return 1;
}

noarvore* buscar(noarvore* a, int chave, int *insp) {
	if (a == NULL || insp == NULL) return NULL;
	*insp = 0;
	noarvore* atual = a;

	while (atual != NULL) {
		(*insp)++;
		if (chave == atual->chave) return atual;
		else if (chave < atual->chave) atual = atual->esq;
		else atual = atual->dir;
	}
	return NULL;
}

void emordem(noarvore* raiz) {
	if (raiz == NULL) return ;

	emordem(raiz->esq);
	printf("%d --\t", raiz->chave);
	emordem(raiz->dir);
}

void emordemrev(noarvore* raiz) {
	if (raiz == NULL) return;

	emordemrev(raiz->dir);
	printf("%d --\t", raiz->chave);
	emordemrev(raiz->esq);
}

void liberar(noarvore* raiz) {
	if (raiz == NULL) return;
	liberar(raiz->esq);
	liberar(raiz->dir);
	free(raiz);
}

#endif