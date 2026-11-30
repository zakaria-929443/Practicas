//-------------------------------------------------------------------------------------------
// Practica 4 EDA - Fichero: practica4.cpp (programa de prueba)
// Autores: Zakaria Larbi Bounsabia Dinedane (NIP 929443)
// Autores: Carlos García García (932167)    
// Autores: David Hudrea Pavlov  (868573)        
//-------------------------------------------------------------------------------------------

//He juntado los ifs A y C en bloques segun que datos necesita cada operacion

#include <iostream>
#include <string>
#include <fstream>

#include "coleccionITF.hpp"
#include "anuncio.hpp"
#include "fecha.hpp"

using namespace std;

const string separador = ":::";

//Bool para crear fecha sacando el dia mes y año
bool crearFecha(const string& fecha, Fecha& f){
    int anyo = stoi(fecha.substr(0, 4)); //para evitar los '-'
    int mes = stoi(fecha.substr(5, 2));
    int dia = stoi(fecha.substr(8, 2));
    bool error;
    crear(dia, mes, anyo, f, error);
    return error;
}

//String para poner la fecha
string escribirFecha(const Fecha& fecha){
    int a = anyo(fecha);
    int m = mes(fecha);
    int d = dia(fecha);
    //Vemos si son menores de 10 para poner 0
    string stmes = to_string(m);
    if(m < 10){
        stmes = "0" + stmes;
    }
    string stdia = to_string(d);
    if(d < 10){
        stdia = "0" + stdia;
    }
    return to_string(a) + "-" + stmes + "-" + stdia;
}

//Devuelve una cadena con toda la informacion
//Hay que ponerlo con otro estilo para el caso de LT pero este formato vale para A y O 
string Informacion(const anuncio& a){
    return suIdentificador(a) + separador + suTitulo(a) + separador + suCategoria(a) + separador
            + suDescripcion(a) + separador + escribirFecha(suPublicacion(a)) + separador
            + escribirFecha(suFinalizacion(a));
}

string identificador(const anuncio& a){
    return suIdentificador(a);
}

string tema(const anuncio& a){
    return suCategoria(a);
}

Fecha fecha(const anuncio& a){
    return suPublicacion(a);
}

int main(){

    coleccionITF<anuncio> c;
    crear(c);
    //Añadir funciones de inicio iterador
    
    //entrada
    ifstream f("entrada.txt");
    if(!f.is_open()){
        cerr<<"Error al abrir";
        return 0;
    }

    //salida
    ofstream salida("salida.txt");
    if(!salida.is_open()){
        cerr << "No se ha abierto el fichero salida";
        f.close();
        return 0;
    }

    //Bucle principal
    string instruccion;
    while(f >> instruccion){
        string resto;
        getline(f, resto);

        //Crear anuncio
        string id, t, descrip, categ;
        string stringPubli, stringFin; //Habra que cambiarlos a Fecha

        //Lectura de datos y operaciones segun instruccion.
        if(instruccion == "A" || instruccion == "C"){
            getline(f, id);
            getline(f, t);
            getline(f, descrip);
            getline(f ,categ);
            getline(f, stringPubli);
            getline(f, stringFin);

            Fecha publi, fin;
            crearFecha(stringPubli, publi);
            crearFecha(stringFin, fin);

            anuncio a;
            crearAnuncio(id, t, descrip, categ, publi, fin, a);

            //Si la instruccion es A añadimos, si es C actuallizamos
            if(instruccion == "A"){
                //Si es posible introducimos
                int tamanyo_a = tamanyo(c);
                anadir(c, a);
                if(tamanyo(c) != tamanyo_a){   //si se ha modificado el tamaño, se ha introducido
                    salida << "INTRODUCIDO: " << Informacion(a) << endl;
                }else{
                    salida << "NO INTRODUCIDO: " << Informacion(a) << endl;
                }
            }else{
                anuncio i;
                if(obtenerITF(c, id, i)){
                    actualizar(c, a);
                    salida << "CAMBIADO: " << Informacion(a) << endl;
                }else{
                    salida << "NO CAMBIADO: " << id << endl;
                }
            }


        }else if(instruccion == "O"){
            //Comprobamos si existe y obtenemos informacion
            getline(f, id);
            anuncio a;
            if(obtenerITF(c, id, a)){
                //Escribimos informacion
                salida << "LOCALIZADO: " + Informacion(a) << endl;
            }else{
                salida << "NO LOCALIZADO: " << id << endl;
            }


        }else if (instruccion == "E"){
            //Comprobamos si existe
            getline(f, id);
            if(esta(c, id)){
                salida << "EXISTENTE: " << id << endl;
            }else{
                salida << "DESCONOCIDO: " << id << endl;
            }


        }else if(instruccion == "B"){
            //Borramos si ya existe en la lista, usamos el tamaño como en A en vez de esta(c,a)
            getline(f, id);
            int tamanyo_a = tamanyo(c);
            borrar(c, id);
            if(tamanyo(c) != tamanyo_a){
                salida << "BORRADO: " << id << endl;
            }else{
                salida << "NO BORRADO: " << id << endl;
            }


        }else if(instruccion == "EC"){
            //Indicamos si existe esa categoria
            getline(f ,categ);
            if(existeTema(c, categ)){
                salida << "CATEGORIA CONOCIDA: " << categ << endl;
            }else{
                salida << "CATEGORIA DESCONOCIDA: " << categ << endl;
            }

        
        }else if(instruccion == "BC"){
            getline(f ,categ);
            if(existeTema(c, categ)){
                zanjarTema(c, categ);
                salida << "ELIMINADOS: " << categ << endl;
            }else{
                salida << "NO ELIMINADOS: " << categ << endl;
            }


        }else if(instruccion == "LC"){
            //Escribimos el id de todos los anuncios con la categoria
            getline(f ,categ);
            salida << "DE CATEGORIA: " << categ << " --- " << delTema(c, categ, separador) << " --- " << endl;


        }else if(instruccion == "P"){
            //Purgamos los anuncios con fecha inferior
            getline(f, stringPubli);
            Fecha fMax;
            crearFecha(stringPubli, fMax);
            //Si purgar no ha borrado el tamaño sera el mismo
            int tamanyo_a = tamanyo(c);
            purgar(c, fMax);
            if(tamanyo(c) != tamanyo_a){
                salida << "PURGADOS: " << stringPubli << endl;
            }else{
                salida << "NO PURGADOS: " << stringPubli << endl;
            }


        }else if(instruccion == "LO"){
            //Mostramos los anteriores a la fecha dada
            getline(f, stringPubli);
            Fecha fRef;
            crearFecha(stringPubli, fRef);
            salida << "ANTERIORES A: " << stringPubli << " --- " << obsoletos(c, fRef, separador)
            << " --- " << endl;


        }else{  //LT
            //Mostramos numero de anuncios y los datos en orden lexicografico
            salida << "-----LISTADO: " << tamanyo(c) << endl;
            iniciarIterador(c);
            //Prueba de buble
            while(existeSiguiente(c)){
                anuncio a;
                siguiente(c, a);
                salida << "[ " << suIdentificador(a) << " -de-> " << suCategoria(a)
                << " ;;; " << suTitulo(a) << " ] (" << escribirFecha(suPublicacion(a)) + ") --- " << suDescripcion(a)
                << " --- (" << escribirFecha(suFinalizacion(a)) << ")" << endl;
                avanza(c);
            }
            salida << "-----" << endl;
        }
    }
    
    f.close();
    salida.close();
    liberar(c);
    return 0;
}

//compilar g++ -std=c++11 -Wall *.cpp -o practica
// o g++ -std=c++11 -Wall fecha.cpp anuncio.cpp main.cpp -o practica
