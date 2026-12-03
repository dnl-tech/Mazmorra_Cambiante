#include "juego.h"
#include <algorithm>
#include <cmath>
#include <utility>

int Inventario::cantidad(Objeto objeto)const{
    auto it=existencias.find(objeto);
    return it==existencias.end()? 0: it->second;
}

void Inventario::recoger(Objeto objeto){recoger(objeto, 1);}
void::Inventario::recoger(Objeto objeto, int unidades){
    if (unidades>0)
    {
        existencias[objeto]+=unidades;
    }
}

bool Inventario::usar(Objeto objeto){
    if (cantidad(objeto)==0)
    {
        return false;
    --existencias[objeto];
    return true;
    }
    
}