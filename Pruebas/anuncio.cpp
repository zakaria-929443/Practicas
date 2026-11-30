//-------------------------------------------------------------------------------------------
// Practica 4 EDA - Fichero: anuncio.cpp
// Autores: Zakaria Larbi Bounsabia Dinedane (NIP 929443)
// Autores: Carlos García García (932167)        
// Autores: David Hudrea Pavlov  (868573)        
//-------------------------------------------------------------------------------------------
#include "anuncio.hpp"

void crearAnuncio(string id, string t, string descrip, string categ, Fecha publi, Fecha fin, anuncio& a){
    a.identificador = id;
    a.titulo = t;
    a.descripcion = descrip;
    a.categoria = categ;
    a.publicacion = publi;
    a.finalizacion = fin;
}

string suIdentificador(const anuncio& a){
    return a.identificador;
}

string suTitulo(const anuncio& a){
    return a.titulo;
}

string suDescripcion(const anuncio& a){
    return a.descripcion;
}

string suCategoria(const anuncio& a){
    return a.categoria;
}


void cambiarDescripcion(anuncio& a, string descrip){
    a.descripcion = descrip;
}

void cambiarCategoria(anuncio& a, string categ){
    a.categoria = categ;
}

void cambiarTitulo(anuncio& a, string t){
    a.titulo = t;
}

Fecha suPublicacion(const anuncio& a){
    return a.publicacion;
}

Fecha suFinalizacion(const anuncio& a){
    return a.finalizacion;
}

