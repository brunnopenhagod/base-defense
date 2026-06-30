#include "Jogo.hpp"
#include <cstdlib>
#include <cmath>
#include <iostream>
#include <optional>

Jogo::Jogo() : janela(sf::VideoMode({1000u, 700u}), "Base Defense"){
    larguraTela = 1000;
    alturaTela = 700;
    janela.setFramerateLimit(60);

    estado = 0;
    timerSpawn = 0;
    intervaloSpawn = 0.7;
    timerOnda = 0;
    intervaloOnda = 6;
    tempoTotal = 0;
    tempoPraVencer = 120;
    abatidos = 0;

    temFonte = false;
    if(fonte.openFromFile("assets/DejaVuSans.ttf")) temFonte = true;
    else if(fonte.openFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf")) temFonte = true;
    else if(fonte.openFromFile("C:/Windows/Fonts/arial.ttf")) temFonte = true;

    heroi = new Heroi(500, 470);
    base = new Base(390, 275, 220, 150);
}

Jogo::~Jogo(){
    delete heroi;
    delete base;
}

void Jogo::rodar(){
    sf::Clock relogio;
    while(janela.isOpen()){
        float dt = relogio.restart().asSeconds();
        if(dt > 0.05) dt = 0.05;
        eventos();
        if(estado == 0) atualizar(dt);
        desenhar();
    }
}

void Jogo::eventos(){
    while(const std::optional<sf::Event> ev = janela.pollEvent()){
        if(ev->is<sf::Event::Closed>()) janela.close();

        if(const auto* mb = ev->getIf<sf::Event::MouseButtonPressed>()){
            if(mb->button == sf::Mouse::Button::Right && estado == 0){
                heroi->setDestino(mb->position.x, mb->position.y);
            }
        }

        if(const auto* kp = ev->getIf<sf::Event::KeyPressed>()){
            if(kp->code == sf::Keyboard::Key::Escape) janela.close();
            if(kp->code == sf::Keyboard::Key::P){
                if(estado == 0) estado = 1;
                else if(estado == 1) estado = 0;
            }
            if(kp->code == sf::Keyboard::Key::R){
                if(estado == 2 || estado == 3) reiniciar();
            }
            if(kp->code == sf::Keyboard::Key::Q && estado == 0){
                if(heroi->podeAtirar()){
                    sf::Vector2i m = sf::Mouse::getPosition(janela);
                    Projetil* p = new Projetil(heroi->x, heroi->y, m.x, m.y, 0);
                    projeteis.add(p);
                    heroi->gastaMunicao();
                }
            }
        }
    }
}

void Jogo::atualizar(float dt){
    tempoTotal = tempoTotal + dt;
    heroi->atualizar(dt);
    base->update(dt);

    timerOnda = timerOnda + dt;
    if(timerOnda >= intervaloOnda){
        gerarOnda();
        timerOnda = 0;
        if(intervaloOnda > 2.5) intervaloOnda = intervaloOnda - 0.3;
    }

    timerSpawn = timerSpawn + dt;
    if(timerSpawn >= intervaloSpawn && !filaSpawn.vazia()){
        spawnar();
        timerSpawn = 0;
    }

    // mexe os inimigos
    NoInimigo* a = inimigos.cabeca;
    while(a != nullptr){
        Inimigo* in = a->dado;
        in->update(dt, base->centroX(), base->centroY());
        if(in->podeAtirar()){
            if(base->bateu(in->x, in->y, in->raio)){
                base->tomaDano(5);
            }
            else{
                Projetil* p = new Projetil(in->x, in->y, heroi->x, heroi->y, 1);
                projeteis.add(p);
            }
        }
        a = a->prox;
    }

    // mexe os tiros
    NoProjetil* b = projeteis.cabeca;
    while(b != nullptr){
        b->dado->update(dt);
        b = b->prox;
    }

    // mexe as municoes
    NoMunicao* c = municoes.cabeca;
    while(c != nullptr){
        c->dado->update(dt);
        c = c->prox;
    }

    colisoes();
    limpar();

    if(base->destruida() || !heroi->vivo()) estado = 3;
    else if(tempoTotal >= tempoPraVencer) estado = 2;
}

void Jogo::gerarOnda(){
    int qtd = 2 + (int)(tempoTotal / 20);
    if(qtd > 8) qtd = 8;
    for(int i = 0; i < qtd; i++){
        int s = rand() % 100;
        int t;
        if(tempoTotal > 60 && s < 20) t = 2;
        else if(tempoTotal > 30 && s < 50) t = 1;
        else t = 0;
        filaSpawn.push(t);
    }
}

void Jogo::spawnar(){
    int t = filaSpawn.front();
    filaSpawn.pop();

    // sorteia uma das 4 bordas
    int b = rand() % 4;
    float px = 0, py = 0;
    if(b == 0){ px = rand() % larguraTela; py = 10; }
    else if(b == 1){ px = rand() % larguraTela; py = alturaTela - 10; }
    else if(b == 2){ px = 10; py = rand() % alturaTela; }
    else{ px = larguraTela - 10; py = rand() % alturaTela; }

    Inimigo* in = new Inimigo(px, py, t);
    inimigos.add(in);
}

void Jogo::colisoes(){
    // tiros
    NoProjetil* p = projeteis.cabeca;
    while(p != nullptr){
        Projetil* proj = p->dado;
        if(proj->ativo == false){ p = p->prox; continue; }

        if(proj->dono == 0){
            // tiro do heroi nos inimigos
            NoInimigo* j = inimigos.cabeca;
            while(j != nullptr){
                Inimigo* in = j->dado;
                float dx = proj->x - in->x;
                float dy = proj->y - in->y;
                float dist = sqrt(dx*dx + dy*dy);
                if(dist < proj->raio + in->raio){
                    in->tomaDano(proj->dano);
                    proj->ativo = false;
                    break;
                }
                j = j->prox;
            }
        }
        else{
            // tiro do inimigo no heroi ou na base
            float dx = proj->x - heroi->x;
            float dy = proj->y - heroi->y;
            float dist = sqrt(dx*dx + dy*dy);
            if(dist < proj->raio + heroi->raio){
                heroi->tomaDano(proj->dano);
                proj->ativo = false;
            }
            else if(base->bateu(proj->x, proj->y, proj->raio)){
                base->tomaDano(proj->dano);
                proj->ativo = false;
            }
        }
        p = p->prox;
    }

    // heroi pegando municao
    NoMunicao* m = municoes.cabeca;
    while(m != nullptr){
        Municao* mun = m->dado;
        if(mun->ativo){
            float dx = heroi->x - mun->x;
            float dy = heroi->y - mun->y;
            float dist = sqrt(dx*dx + dy*dy);
            if(dist < heroi->raio + mun->raio){
                heroi->pegaMunicao(mun->qtd);
                mun->ativo = false;
            }
        }
        m = m->prox;
    }
}

void Jogo::limpar(){
    NoInimigo* a = inimigos.cabeca;
    while(a != nullptr){
        Inimigo* in = a->dado;
        if(in->ativo == false){
            Municao* mun = new Municao(in->x, in->y, in->dropMunicao());
            municoes.add(mun);
            abatidos++;
            //std::cout << "inimigo abatido " << abatidos << "\n";
            delete in;
            a = inimigos.remover(a);
        }
        else{
            a = a->prox;
        }
    }

    NoProjetil* b = projeteis.cabeca;
    while(b != nullptr){
        if(b->dado->ativo == false){
            delete b->dado;
            b = projeteis.remover(b);
        }
        else{
            b = b->prox;
        }
    }

    NoMunicao* c = municoes.cabeca;
    while(c != nullptr){
        if(c->dado->ativo == false){
            delete c->dado;
            c = municoes.remover(c);
        }
        else{
            c = c->prox;
        }
    }
}

void Jogo::reiniciar(){
    // limpa tudo antes de comecar de novo
    NoInimigo* a = inimigos.cabeca;
    while(a != nullptr){ delete a->dado; a = a->prox; }
    inimigos.limpar();
    NoProjetil* b = projeteis.cabeca;
    while(b != nullptr){ delete b->dado; b = b->prox; }
    projeteis.limpar();
    NoMunicao* c = municoes.cabeca;
    while(c != nullptr){ delete c->dado; c = c->prox; }
    municoes.limpar();
    while(!filaSpawn.vazia()) filaSpawn.pop();

    delete heroi;
    delete base;
    heroi = new Heroi(500, 470);
    base = new Base(390, 275, 220, 150);

    estado = 0;
    timerSpawn = 0;
    intervaloSpawn = 0.7;
    timerOnda = 0;
    intervaloOnda = 6;
    tempoTotal = 0;
    abatidos = 0;
}

void Jogo::texto(std::string s, float x, float y, int tam, sf::Color cor){
    if(!temFonte) return;
    sf::Text t(fonte, s, tam);
    t.setFillColor(cor);
    t.setPosition({x, y});
    janela.draw(t);
}

void Jogo::desenhar(){
    janela.clear(sf::Color(225, 225, 220));

    base->desenhar(janela);

    NoMunicao* c = municoes.cabeca;
    while(c != nullptr){ c->dado->desenhar(janela); c = c->prox; }

    NoInimigo* a = inimigos.cabeca;
    while(a != nullptr){ a->dado->desenhar(janela); a = a->prox; }

    NoProjetil* b = projeteis.cabeca;
    while(b != nullptr){ b->dado->desenhar(janela); b = b->prox; }

    heroi->desenhar(janela);

    sf::Color preto(20, 20, 20);
    std::string vida = "Vida: " + std::to_string(heroi->vida) + "/" + std::to_string(heroi->vidaMax);
    std::string mun = "Municao: " + std::to_string(heroi->municao);
    texto(vida, larguraTela - 200, 15, 20, preto);
    texto(mun, larguraTela - 200, 40, 20, preto);

    int rest = (int)(tempoPraVencer - tempoTotal);
    if(rest < 0) rest = 0;
    texto("Tempo: " + std::to_string(rest) + "s", 15, 15, 20, preto);
    texto("Base: " + std::to_string(base->estrutura) + "/" + std::to_string(base->estruturaMax), 15, 40, 20, preto);
    texto("Abatidos: " + std::to_string(abatidos), 15, 65, 20, preto);
    texto("[botao direito] mover  [Q] atirar  [P] pausa  [Esc] sair", 15, alturaTela - 30, 16, sf::Color(80, 80, 80));

    if(estado == 1){
        texto("PAUSADO", larguraTela/2 - 70, alturaTela/2 - 20, 40, sf::Color(30, 30, 120));
    }
    else if(estado == 2){
        texto("VITORIA! a base aguentou", larguraTela/2 - 180, alturaTela/2 - 30, 36, sf::Color(20, 120, 20));
        texto("aperta R pra jogar de novo", larguraTela/2 - 160, alturaTela/2 + 15, 22, preto);
    }
    else if(estado == 3){
        texto("DERROTA", larguraTela/2 - 90, alturaTela/2 - 30, 40, sf::Color(150, 20, 20));
        texto("aperta R pra jogar de novo", larguraTela/2 - 160, alturaTela/2 + 20, 22, preto);
    }

    janela.display();
}
