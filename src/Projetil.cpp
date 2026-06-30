#include "Projetil.hpp"
#include <cmath>

Projetil::Projetil(float px, float py, float alvoX, float alvoY, int d){
    x = px;
    y = py;
    origX = px;
    origY = py;
    raio = 5;
    alcance = 350;
    dono = d;
    ativo = true;

    float dx = alvoX - px;
    float dy = alvoY - py;
    float tam = sqrt(dx*dx + dy*dy);
    if(tam == 0) tam = 1;
    dirX = dx / tam;
    dirY = dy / tam;

    if(d == 0){
        velocidade = 520;
        dano = 10;
    }
    else{
        velocidade = 300;
        dano = 8;
    }
}

void Projetil::update(float dt){
    x = x + dirX * velocidade * dt;
    y = y + dirY * velocidade * dt;
    float dx = x - origX;
    float dy = y - origY;
    if(sqrt(dx*dx + dy*dy) > alcance) ativo = false;
}

void Projetil::desenhar(sf::RenderWindow& janela){
    sf::CircleShape c(raio);
    c.setOrigin({raio, raio});
    c.setPosition({x, y});
    if(dono == 0) c.setFillColor(sf::Color(40, 90, 230));
    else c.setFillColor(sf::Color(200, 0, 200));
    janela.draw(c);
}
