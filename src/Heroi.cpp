#include "Heroi.hpp"
#include <cmath>

Heroi::Heroi(float px, float py){
    x = px;
    y = py;
    raio = 14;
    velocidade = 200;
    vida = 100;
    vidaMax = 100;
    municao = 50;
    destX = px;
    destY = py;
    temDestino = false;
}

void Heroi::setDestino(float dx, float dy){
    destX = dx;
    destY = dy;
    temDestino = true;
}

void Heroi::atualizar(float dt){
    if(temDestino){
        float dx = destX - x;
        float dy = destY - y;
        float d = sqrt(dx*dx + dy*dy);
        if(d > 1){
            x = x + (dx/d) * velocidade * dt;
            y = y + (dy/d) * velocidade * dt;
        }
        if(d < 2) temDestino = false;
    }
}

bool Heroi::podeAtirar(){
    if(municao > 0) return true;
    return false;
}

void Heroi::gastaMunicao(){
    municao = municao - 1;
    if(municao < 0) municao = 0;
}

void Heroi::pegaMunicao(int q){
    municao = municao + q;
}

void Heroi::tomaDano(int dano){
    vida = vida - dano;
    if(vida < 0) vida = 0;
}

bool Heroi::vivo(){
    if(vida > 0) return true;
    return false;
}

void Heroi::desenhar(sf::RenderWindow& janela){
    sf::CircleShape c(raio);
    c.setOrigin({raio, raio});
    c.setPosition({x, y});
    c.setFillColor(sf::Color(170, 200, 230));
    c.setOutlineThickness(2);
    c.setOutlineColor(sf::Color(40, 60, 90));
    janela.draw(c);
}
