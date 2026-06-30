#include "Inimigo.hpp"
#include <cmath>
#include <cstdlib>

Inimigo::Inimigo(float px, float py, int t){
    x = px;
    y = py;
    tipo = t;
    timerTiro = 0;
    ativo = true;
    raio = 14;

    if(t == 0){
        vida = 30;
        velocidade = 60;
        raio = 14;
        recarga = 2.0;
        cor = sf::Color(220, 40, 40);
    }
    else if(t == 1){
        vida = 20;
        velocidade = 115;
        raio = 11;
        recarga = 1.4;
        cor = sf::Color(230, 120, 30);
    }
    else{
        vida = 80;
        velocidade = 32;
        raio = 20;
        recarga = 3.0;
        cor = sf::Color(130, 20, 60);
    }
}

void Inimigo::update(float dt, float alvoX, float alvoY){
    float dx = alvoX - x;
    float dy = alvoY - y;
    float d = sqrt(dx*dx + dy*dy);
    if(d > 1){
        x = x + (dx/d) * velocidade * dt;
        y = y + (dy/d) * velocidade * dt;
    }
    timerTiro = timerTiro + dt;
}

bool Inimigo::podeAtirar(){
    if(timerTiro >= recarga){
        timerTiro = 0;
        return true;
    }
    return false;
}

void Inimigo::tomaDano(int dano){
    vida = vida - dano;
    if(vida <= 0){
        vida = 0;
        ativo = false;
    }
}

bool Inimigo::vivo(){
    if(vida > 0) return true;
    return false;
}

int Inimigo::dropMunicao(){
    if(tipo == 0) return 5 + rand() % 8;
    if(tipo == 1) return 3 + rand() % 6;
    return 12 + rand() % 14;
}

void Inimigo::desenhar(sf::RenderWindow& janela){
    sf::CircleShape c(raio);
    c.setOrigin({raio, raio});
    c.setPosition({x, y});
    c.setFillColor(cor);
    c.setOutlineThickness(2);
    c.setOutlineColor(sf::Color(60, 0, 0));
    janela.draw(c);
}
