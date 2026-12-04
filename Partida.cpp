#include "juego.h"
#include <algorithm>
#include <cmath>
#include <utility>

int Inventario::cantidad(Objeto objeto)const{
    auto it=existencias.find(objeto);
    return it==existencias.end()? 0: it->second;
}

void Inventario::recoger(Objeto objeto){recoger(objeto, 1);}
void Inventario::recoger(Objeto objeto, int unidades){
    if (unidades>0)
    {
        existencias[objeto]+=unidades;
    }
}

bool Inventario::usar(Objeto objeto){
    if (cantidad(objeto)==0)
    {
        return false;
    }
    --existencias[objeto];
    return true;
}

Patida::Partida(bool variante): mapa_(variante){
    bolsa.recoger(Objeto::Pocion);
    prepararSala(0);
}

Posicion Partida::puntoInteres(int id){
    if (id==1)
    {
        return {157, 82};
    }
    if (id==2||id==5)
    {
        return{105, 105};
        return {160, 100};
    }
}

void Partida::prepararSala(int id){
    auto &s=salas[id];
    if (s.visitada)
    {
        return;
    }
    s.visitada=true;
    s.oleada=prepararOleada(id);
}