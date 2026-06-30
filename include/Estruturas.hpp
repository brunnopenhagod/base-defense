#ifndef ESTRUTURAS_HPP
#define ESTRUTURAS_HPP

// aqui ficam as listas encadeadas e a fila que a gente usa no jogo.
// a gente fez uma lista pra cada tipo pq nao sabia fazer uma so que servisse pra todas

class Inimigo;
class Projetil;
class Municao;

// ---------- lista de inimigos ----------
struct NoInimigo {
    Inimigo* dado;
    NoInimigo* ant;
    NoInimigo* prox;
};
class ListaInimigo {
public:
    NoInimigo* cabeca;
    NoInimigo* fim;
    ListaInimigo(){ cabeca = nullptr; fim = nullptr; }
    void add(Inimigo* p){
        NoInimigo* n = new NoInimigo;
        n->dado = p; n->ant = nullptr; n->prox = nullptr;
        if(cabeca == nullptr){ cabeca = n; fim = n; }
        else { fim->prox = n; n->ant = fim; fim = n; }
    }
    NoInimigo* remover(NoInimigo* n){
        NoInimigo* p = n->prox;
        if(n->ant != nullptr) n->ant->prox = n->prox; else cabeca = n->prox;
        if(n->prox != nullptr) n->prox->ant = n->ant; else fim = n->ant;
        delete n;
        return p;
    }
    void limpar(){
        NoInimigo* a = cabeca;
        while(a != nullptr){ NoInimigo* p = a->prox; delete a; a = p; }
        cabeca = nullptr; fim = nullptr;
    }
};

// ---------- lista de projeteis ----------
struct NoProjetil {
    Projetil* dado;
    NoProjetil* ant;
    NoProjetil* prox;
};
class ListaProjetil {
public:
    NoProjetil* cabeca;
    NoProjetil* fim;
    ListaProjetil(){ cabeca = nullptr; fim = nullptr; }
    void add(Projetil* p){
        NoProjetil* n = new NoProjetil;
        n->dado = p; n->ant = nullptr; n->prox = nullptr;
        if(cabeca == nullptr){ cabeca = n; fim = n; }
        else { fim->prox = n; n->ant = fim; fim = n; }
    }
    NoProjetil* remover(NoProjetil* n){
        NoProjetil* p = n->prox;
        if(n->ant != nullptr) n->ant->prox = n->prox; else cabeca = n->prox;
        if(n->prox != nullptr) n->prox->ant = n->ant; else fim = n->ant;
        delete n;
        return p;
    }
    void limpar(){
        NoProjetil* a = cabeca;
        while(a != nullptr){ NoProjetil* p = a->prox; delete a; a = p; }
        cabeca = nullptr; fim = nullptr;
    }
};

// ---------- lista de municoes ----------
struct NoMunicao {
    Municao* dado;
    NoMunicao* ant;
    NoMunicao* prox;
};
class ListaMunicao {
public:
    NoMunicao* cabeca;
    NoMunicao* fim;
    ListaMunicao(){ cabeca = nullptr; fim = nullptr; }
    void add(Municao* p){
        NoMunicao* n = new NoMunicao;
        n->dado = p; n->ant = nullptr; n->prox = nullptr;
        if(cabeca == nullptr){ cabeca = n; fim = n; }
        else { fim->prox = n; n->ant = fim; fim = n; }
    }
    NoMunicao* remover(NoMunicao* n){
        NoMunicao* p = n->prox;
        if(n->ant != nullptr) n->ant->prox = n->prox; else cabeca = n->prox;
        if(n->prox != nullptr) n->prox->ant = n->ant; else fim = n->ant;
        delete n;
        return p;
    }
    void limpar(){
        NoMunicao* a = cabeca;
        while(a != nullptr){ NoMunicao* p = a->prox; delete a; a = p; }
        cabeca = nullptr; fim = nullptr;
    }
};

// ---------- fila pro spawn dos inimigos ----------
struct NoFila {
    int dado;
    NoFila* prox;
};
class FilaInt {
public:
    NoFila* frente;
    NoFila* tras;
    FilaInt(){ frente = nullptr; tras = nullptr; }
    void push(int t){
        NoFila* n = new NoFila;
        n->dado = t; n->prox = nullptr;
        if(tras == nullptr){ frente = n; tras = n; }
        else { tras->prox = n; tras = n; }
    }
    int front(){ return frente->dado; }
    void pop(){
        if(frente == nullptr) return;
        NoFila* p = frente;
        frente = frente->prox;
        if(frente == nullptr) tras = nullptr;
        delete p;
    }
    bool vazia(){
        if(frente == nullptr) return true;
        return false;
    }
};

#endif
