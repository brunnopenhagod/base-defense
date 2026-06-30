#include "Municao.hpp"

Municao::Municao(float px, float py, int q){
    x = px;
    y = py;
    qtd = q;
    raio = 9;
    tempoVida = 10;
    ativo = true;
}

void Municao::update(float dt){
    tempoVida = tempoVida - dt;
    if(tempoVida <= 0) ativo = false;
}

void Municao::desenhar(sf::RenderWindow& janela){
    sf::RectangleShape r(sf::Vector2f(raio*2, raio*2));
    r.setOrigin({raio, raio});
    r.setPosition({x, y});
    if(tempoVida < 3 && ((int)(tempoVida*6) % 2 == 0))
        r.setFillColor(sf::Color(90, 140, 60));
    else
        r.setFillColor(sf::Color(60, 170, 60));
    r.setOutlineThickness(2);
    r.setOutlineColor(sf::Color(20, 80, 20));
    janela.draw(r);
}
