//-------------------------------------------------------------------------------------------
// Practica 4 EDA - Fichero: anuncio.hpp
// Autores: Zakaria Larbi Bounsabia Dinedane (NIP 929443)
// Autores: Carlos García García (932167)          
// Autores: David Hudrea Pavlov  (868573)
//-------------------------------------------------------------------------------------------
#ifndef  ANUNCIO_HPP
#define  ANUNCIO_HPP

#include "fecha.hpp"
#include<iostream>
using namespace std;

struct anuncio;
/*
* Devuelve un anuncio compuesto con identificador ID, título t, descripción descrip, categoría     
* categ, y con fecha de publicación publi y fecha de finalización fi.
*/
void crearAnuncio(string id, string t, string descrip, string categ, Fecha publi, Fecha fin, anuncio& a);

string suIdentificador(const anuncio& a);

string suTitulo(const anuncio& a);

string suDescripcion(const anuncio& a);

string suCategoria(const anuncio& a);

void cambiarDescripcion(anuncio& a, string descrip);

void cambiarCategoria(anuncio& a, string categ);

void cambiarTitulo(anuncio& a, string t);

Fecha suPublicacion(const anuncio& a);

Fecha suFinalizacion(const anuncio& a);



struct anuncio {
  friend void crearAnuncio(string id, string t, string descrip, string categ, Fecha publi, Fecha fin, anuncio& a);
  friend string suIdentificador(const anuncio& a);
  friend string suTitulo(const anuncio& a);
  friend string suDescripcion(const anuncio& a);
  friend string suCategoria(const anuncio& a);
  friend void cambiarDescripcion(anuncio& a, string descrip);
  friend void cambiarCategoria(anuncio& a, string categ);
  friend void cambiarTitulo(anuncio& a, string t);
  friend Fecha suPublicacion(const anuncio& a);
  friend Fecha suFinalizacion(const anuncio& a);

  private:
    // Representación de los valores del TAD.
    string identificador;
    string titulo;
    string descripcion;
    string categoria;
    Fecha publicacion;
    Fecha finalizacion;
};

#endif
