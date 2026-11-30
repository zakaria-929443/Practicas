    //-------------------------------------------------------------------------------------------
    // Fichero:   coleccionITF.hpp
    // Autores: Zakaria Larbi Bounsabia Dinedane (NIP 929443)
    // Autores: Carlos García García (932167)          
    // Autores: David Hudrea Pavlov  (868573)
    //
    //-------------------------------------------------------------------------------------------

    #ifndef COLECCIONITF_HPP
    #define COLECCIONITF_HPP
    #include "fecha.hpp"
    #include "pila.hpp"
    #include<iostream>
    using namespace std;

    /*
    Los valores del TAD colecciónITF representan colecciones de "ítems temáticos
    fechados" (ITF) con identificadores NO repetidos. Cada ítem i queda
    caracterizado por tres datos accesibles a través del parámetro formal ITF:

    - identificador(i): cadena con el identificador único del ítem.
    - tema(i):          cadena con el tema del ítem.
    - fecha(i):         fecha asociada al ítem.

    Los ítems se mantienen ordenados de menor a mayor según su identificador
    (orden lexicográfico creciente).

    El TAD define operaciones que permiten:
    - Crear la colección y consultar su tamaño o si está vacía.
    - Añadir, actualizar y borrar ítems a partir de su identificador.
    - Consultar la existencia de un ítem (por identificador) o de un tema.
    - Listar, como cadena, los identificadores de los ítems obsoletos (por fecha)
        o de los ítems de un tema dado.
    - Purgar por fecha y zanjar (eliminar) por tema.
    - Recorrer ordenadamente los ítems mediante un iterador.

    Requisitos sobre el tipo genérico ITF:
    - Debe ofrecer las operaciones identificador, tema y fecha indicadas arriba.
    - Los identificadores son únicos dentro de la colección y admiten las
        comparaciones '<' y '==' (orden lexicográfico).
    */

    /* -------------------------------------------------------------------------
    Estructura de tipo genérico que representa una colección de ítems temáticos
    fechados (ITF), ordenados crecientemente según su identificador.
    ------------------------------------------------------------------------- */
    template<typename ITF>struct coleccionITF;

    /* -------------------------------------------------------------------------
    Crea una colección vacía (sin ítems).

    Entrada:
        c-> colección de tipo coleccionITF, pasada por referencia.
    Salida:
        La colección queda inicializada y vacía.
    ------------------------------------------------------------------------- */
    template<typename ITF> void crear(coleccionITF<ITF>& c);

    /* -------------------------------------------------------------------------
    Añade a la colección el ítem "i", siempre que no exista ya en ella
    ningún ítem con el mismo identificador que "i".

    Entradas:
        c-> colección de tipo coleccionITF, pasada por referencia.
        i-> ítem (ITF) que se desea añadir a la colección.
    Salida:
        La colección se modifica añadiendo "i" (manteniendo el orden creciente
        por identificador); si ya existía un ítem con ese identificador, la
        colección queda igual.
    ------------------------------------------------------------------------- */
    template<typename ITF> void anadir(coleccionITF<ITF>& c, const  ITF& i);

    /* -------------------------------------------------------------------------
    Sustituye en la colección el ítem cuyo identificador coincide con el de "i"
    por el propio "i", si dicho identificador existe en la colección.

    Entradas:
        c-> colección de tipo coleccionITF, pasada por referencia.
        i-> ítem (ITF) con la nueva información a almacenar.
    Salida:
        La colección se modifica reemplazando el ítem que tenía el mismo
        identificador que "i"; si no existe ningún ítem con ese identificador,
        la colección queda igual.
    ------------------------------------------------------------------------- */
    template<typename ITF> void actualizar(coleccionITF<ITF>& c,const  ITF& i);

    /* -------------------------------------------------------------------------
    Elimina de la colección el ítem cuyo identificador es igual a "ident",
    si existe en ella.

    Entradas:
        c-> colección de tipo coleccionITF, pasada por referencia.
        ident-> identificador del ítem que se desea eliminar.
    Salida:
        La colección se modifica eliminando dicho ítem; si no hay ningún ítem
        con identificador "ident", la colección queda igual.
    ------------------------------------------------------------------------- */
    template<typename ITF> void borrar(coleccionITF<ITF>&c,const string& ident);

    /* -------------------------------------------------------------------------
    Comprueba si en la colección existe algún ítem cuyo identificador
    sea igual a "ident".

    Entradas:
        c-> colección constante de tipo coleccionITF.
        ident-> identificador del ítem a buscar.
    Salida:
        Verdadero si existe un ítem con identificador "ident"; falso en caso
        contrario.
    ------------------------------------------------------------------------- */
    template<typename ITF> bool esta(const coleccionITF<ITF>&c,const string& ident);

    /* -------------------------------------------------------------------------
    Obtiene el ítem de la colección cuyo identificador es igual a "ident",
    en caso de que exista.

    Entradas:
        c-> colección constante de tipo coleccionITF.
        ident-> identificador del ítem que se desea obtener.
    Salidas:
        i-> parámetro donde se devuelve el ítem localizado (si existe).
        Valor de retorno: verdadero si existe un ítem con identificador
                            "ident"; falso en caso contrario.
    ------------------------------------------------------------------------- */
    template<typename ITF> bool obtenerITF(const coleccionITF<ITF>&c, const string& ident, ITF& i);

    /* -------------------------------------------------------------------------
    Devuelve la cadena resultante de concatenar los identificadores de todos
    los ítems de la colección cuya fecha es estrictamente anterior a "f",
    separados entre sí por la cadena "separador".

    Entradas:
        c-> colección constante de tipo coleccionITF.
        f-> fecha de referencia; se consideran los ítems con fecha estrictamente anterior a ella.
        separador-> cadena que se intercala entre identificadores consecutivos.
    Salida:
        Cadena con los identificadores siguiendo un post-orden de los items
        obsoletos respecto a "f"; cadena vacía si no hay ninguno.
    ------------------------------------------------------------------------- */
    template<typename ITF> string obsoletos(const coleccionITF<ITF>&c,const Fecha& f, const string& separador );

    /* -------------------------------------------------------------------------
    Elimina de la colección todos los ítems cuya fecha sea estrictamente
    anterior a la fecha "f".

    Entradas:
        c-> colección de tipo coleccionITF, pasada por referencia.
        f-> fecha de referencia; se eliminan los ítems con fecha estrictamente anterior a ella.
    Salida:
        La colección se modifica eliminando todos los ítems obsoletos respecto a "f".
    ------------------------------------------------------------------------- */
    template<typename ITF> void purgar(coleccionITF<ITF>&c,const Fecha& f);

    /* -------------------------------------------------------------------------
    Comprueba si en la colección existe algún ítem cuyo tema sea igual a "t".

    Entradas:
        c-> colección constante de tipo coleccionITF.
        t-> tema que se desea buscar.
    Salida:
        Verdadero si existe al menos un ítem con tema "t"; falso en caso contrario.
    ------------------------------------------------------------------------- */
    template<typename ITF> bool existeTema(const coleccionITF<ITF>&c,const string& t);

    /* -------------------------------------------------------------------------
    Devuelve la cadena resultante de concatenar los identificadores de todos
    los ítems de la colección cuyo tema es igual a "t", separados entre sí por
    la cadena "separador". (Operación de consulta: no modifica la colección.)

    Entradas:
        c-> colección constante de tipo coleccionITF.
        t-> tema cuyos ítems se desean listar.
        separador-> cadena que se intercala entre identificadores consecutivos.
    Salida:
        Cadena con los identificadores (en pre-orden del árbol) de los ítems del
        tema "t"; cadena vacía si no hay ninguno.
    ------------------------------------------------------------------------- */
    template<typename ITF> string delTema(const coleccionITF<ITF>& c, const string& t, const string& separador);

    /* -------------------------------------------------------------------------
    Elimina de la colección todos los ítems cuyo tema sea igual a "t".

    Entradas:
        c-> colección de tipo coleccionITF, pasada por referencia.
        t-> tema cuyos ítems se desean eliminar.
    Salida:
        La colección se modifica eliminando todos los ítems con tema "t".
    ------------------------------------------------------------------------- */
    template<typename ITF> void zanjarTema(coleccionITF<ITF>& c, const string& t);

    /* -------------------------------------------------------------------------
    Indica si la colección está vacía.

    Entrada:
        c-> colección constante de tipo coleccionITF.
    Salida:
        Verdadero si la colección no contiene ningún ítem; falso en caso contrario.
    ------------------------------------------------------------------------- */
    template<typename ITF> bool  esVacia(const coleccionITF<ITF>& c);

    /* -------------------------------------------------------------------------
    Devuelve el número de ítems que contiene la colección.

    Entrada:
        c-> colección constante de tipo coleccionITF.
    Salida:
        Número entero de ítems de la colección.
    ------------------------------------------------------------------------- */
    template<typename ITF> int tamanyo(const coleccionITF<ITF>& c);


    //PR4

    template<typename ITF> 
    typename coleccionITF<ITF>::Nodo* buscarRec(typename coleccionITF<ITF>::Nodo* nodo, const string& ident);


    template<typename ITF>
    void anadirRec(typename coleccionITF<ITF>::Nodo*& nodo, const ITF& i,bool& anadido);


    template<typename ITF>
    void borrarMaximo(typename coleccionITF<ITF>::Nodo*& nodo, ITF& elemento);

    template<typename ITF>
    void quitarRec(typename coleccionITF<ITF>::Nodo*& nodo, const string& ident,bool& borrado);


    template<typename ITF>
    void delTemaRec(typename coleccionITF<ITF>::Nodo* nodo, const string& t,
                    const string& separador, string& res, bool& primer);

    template<typename ITF>
    void purgarRec(typename coleccionITF<ITF>::Nodo*& nodo, const Fecha& f, int& borrados);

    template<typename ITF>
    void zanjarTemaRec(typename coleccionITF<ITF>::Nodo*& nodo, const string& t, int& borrados);  

    template<typename ITF>
    void obsoletosRec(typename coleccionITF<ITF>::Nodo* nodo, const Fecha& f, const string& separador, string& res, bool& primer);

    template<typename ITF>
    void existeTemaRec(typename coleccionITF<ITF>::Nodo* nodo, const string& t, bool& existe);

    template<typename ITF>
    void liberarRec(typename coleccionITF<ITF>::Nodo*& nodo);



    template<typename ITF>
    void liberar(coleccionITF<ITF>& c);


    //Funciones del iterador

    /* Las siguientes operaciones corresponden al iterador, que recorre los ítems de
    la colección visitando siempre antes los de identificador (lexicográficamente)
    menor. */

    /* -------------------------------------------------------------------------
    Inicializa el iterador de la colección para comenzar a recorrer sus ítems,
    de forma que el primero en visitarse sea el de identificador (lexicográfico)
    menor.

    Entrada:
        c-> colección de tipo coleccionITF, pasada por referencia.
    Salida:
        La colección queda preparada para iniciar un recorrido secuencial
        ordenado crecientemente por identificador.
    ------------------------------------------------------------------------- */
    template<typename ITF> void iniciarIterador(coleccionITF<ITF>& c);

    /* -------------------------------------------------------------------------
    Comprueba si queda algún ítem por visitar con el iterador de la colección.

    Entrada:
        c-> colección constante de tipo coleccionITF.
    Salida:
        Verdadero si todavía queda algún ítem por visitar; falso si ya se ha
        visitado el último.
    ------------------------------------------------------------------------- */
    template<typename ITF> bool existeSiguiente(const coleccionITF<ITF>& c);

    /* -------------------------------------------------------------------------
    Devuelve el siguiente ítem a visitar con el iterador de la colección.
    Operación parcial: solo está definida si existeSiguiente(c) es verdadero.

    Entrada:
        c-> colección constante de tipo coleccionITF.
    Salida:
        i-> parámetro donde se devuelve el ítem actual al que apunta el iterador.
    ------------------------------------------------------------------------- */
    template<typename ITF> void siguiente(const coleccionITF<ITF>& c, ITF& i);

    /* -------------------------------------------------------------------------
    Avanza el iterador de la colección para que el siguiente ítem a visitar sea
    el de menor identificador de entre los que aún no se han visitado.
    Operación parcial: solo está definida si existeSiguiente(c) es verdadero.

    Entrada:
        c-> colección de tipo coleccionITF, pasada por referencia.
    Salida:
        El iterador queda situado en el siguiente ítem del recorrido.
    ------------------------------------------------------------------------- */
    template<typename ITF> void avanza(coleccionITF<ITF>& c);




    //Declaracion del TAD generico

    template<typename ITF>
    struct coleccionITF{
        friend void crear<ITF>(coleccionITF<ITF>& c);
        friend void anadir<ITF>(coleccionITF<ITF>& c,const ITF& i);
        friend void actualizar<ITF>(coleccionITF<ITF>& c,const ITF& i);
        friend void borrar<ITF>(coleccionITF<ITF>&c,const string& ident);
        friend bool esta<ITF>(const coleccionITF<ITF>&c,const string& ident);
        friend bool obtenerITF<ITF>(const coleccionITF<ITF>&c, const string& ident, ITF& i);
        friend string obsoletos<ITF>(const coleccionITF<ITF>&c,const Fecha& f, const string& separador );
        friend void purgar<ITF>(coleccionITF<ITF>&c,const Fecha& f);
        friend bool existeTema<ITF>(const coleccionITF<ITF>&c,const string& t);
        friend string delTema<ITF>(const coleccionITF<ITF>& c, const string& t, const string& separador);
        friend void zanjarTema<ITF>(coleccionITF<ITF>& c, const string& t);
        friend bool  esVacia<ITF>(const coleccionITF<ITF>& c);
        friend int tamanyo<ITF>(const coleccionITF<ITF>& c);
        //Funciones del iterador
        friend void iniciarIterador<ITF>(coleccionITF<ITF>& c);
        friend bool existeSiguiente<ITF>(const coleccionITF<ITF>& c);
        friend void siguiente<ITF>(const coleccionITF<ITF>& c, ITF& i);
        friend void avanza<ITF>(coleccionITF<ITF>& c);
        friend void liberar<ITF>(coleccionITF<ITF>& c);



        private:
            /*
            Representación interna del TAD:
            La colección se implementa mediante una lista enlazada simple de nodos
            ordenados crecientemente por el identificador del ítem. El iterador se
            apoya en un puntero que recorre esa misma lista.

            */
            struct Nodo{
                ITF elemento;   // Ítem (ITF) almacenado en el nodo
                Nodo* izqda;   // Puntero al subárbol izquierdo 
                Nodo* drcha;   // Puntero al subárbol derecho
            };
            Nodo* raiz;        // Puntero al nodo raíz del árbol binario de búsqueda
            int tamanyo;        // Número de ítems (nodos) de la colección
            Pila<Nodo*> iterPila; // Pila  para implementar el iterador

            friend Nodo* buscarRec<ITF>(Nodo* nodo, const string& ident);
            friend void anadirRec<ITF>(Nodo*& nodo, const ITF& i,bool& anadido);
            friend void borrarMaximo<ITF>(Nodo*& nodo, ITF& elemento);
            friend void liberarRec<ITF>(Nodo*& nodo);
            friend void quitarRec<ITF>(Nodo*& nodo, const string& ident,bool& borrado);
            friend void delTemaRec<ITF>(Nodo* nodo, const string& t,const string& separador, string& res, bool& primer);
            friend void purgarRec<ITF>(Nodo*& nodo, const Fecha& f, int& borrados);
            friend void zanjarTemaRec<ITF>(Nodo*& nodo, const string& t, int& borrados);
            friend void obsoletosRec<ITF>(Nodo* nodo, const Fecha& f, const string& separador, string& res, bool& primer);
            friend void existeTemaRec<ITF>(Nodo* nodo, const string& t, bool& existe);
            

    };  

    //Funciones recursivas auxiliares
    template<typename ITF>
    void liberarRec(typename coleccionITF<ITF>::Nodo*& nodo){
        if(nodo != nullptr){
            liberarRec<ITF>(nodo->izqda);//primero se libera el subarbol izquierdo
            liberarRec<ITF>(nodo->drcha);//luego el derecho
            delete nodo;//y por ultimo el nodo actual (recorrido en post-orden)
            nodo = nullptr;
        }
    }


    template<typename ITF>
    typename coleccionITF<ITF>::Nodo* buscarRec(typename coleccionITF<ITF>::Nodo* nodo, const string& ident){
        if(nodo == nullptr || identificador(nodo->elemento) == ident){
            return nodo;//o no esta (nullptr) o es justo este nodo
        }else if(ident < identificador(nodo->elemento)){
            return buscarRec<ITF>(nodo->izqda, ident);//el buscado es menor, se baja por la izquierda
        }else{
            return buscarRec<ITF>(nodo->drcha, ident);//es mayor, se baja por la derecha
        }
    }

    template<typename ITF>
    void anadirRec(typename coleccionITF<ITF>::Nodo*& nodo, const ITF& i,bool& anadido){
        if(nodo == nullptr){//hueco libre: se crea aqui el nuevo nodo (hoja)
            nodo = new typename coleccionITF<ITF>::Nodo;
            nodo->elemento = i;
            nodo->izqda = nullptr;
            nodo->drcha = nullptr;
            anadido = true;
        }else if(identificador(i) < identificador(nodo->elemento)){
            anadirRec<ITF>(nodo->izqda, i, anadido);//menor, baja por la izquierda
        }else if(identificador(nodo->elemento) < identificador(i)){
            anadirRec(nodo->drcha, i, anadido);//mayor, baja por la derecha
        }else{
            anadido = false; // Ya existe un nodo con el mismo identificador
        }
    }

    //Borra el maximo (el nodo mas a la derecha) del subarbol y lo devuelve en elemento.
    //Precondicion: nodo != nullptr.
    template<typename ITF>
    void borrarMaximo(typename coleccionITF<ITF>::Nodo*& nodo, ITF& elemento){
        if(nodo->drcha == nullptr){//el maximo es el nodo mas a la derecha del todo
            elemento = nodo->elemento;
            typename coleccionITF<ITF>::Nodo* aux = nodo;
            nodo = nodo->izqda;//en su sitio se engancha su hijo izquierdo
            delete aux;
        }else{
            borrarMaximo<ITF>(nodo->drcha, elemento);//todavia hay nodos mas a la derecha
        }
    }

    //Borra de forma recursiva el nodo con identificador ident (los 3 casos del ABB).
    template<typename ITF>
    void quitarRec(typename coleccionITF<ITF>::Nodo*& nodo, const string& ident, bool& borrado){
        if(nodo == nullptr){
            borrado = false;//no esta en el arbol
        }else if(ident < identificador(nodo->elemento)){
            quitarRec<ITF>(nodo->izqda, ident, borrado);//menor, baja por la izquierda
        }else if(identificador(nodo->elemento) < ident){
            quitarRec<ITF>(nodo->drcha, ident, borrado);//mayor, baja por la derecha
        }else{//nodo encontrado, 3 casos
            if(nodo->izqda == nullptr){//es hoja o solo tiene hijo derecho
                typename coleccionITF<ITF>::Nodo* aux = nodo;
                nodo = nodo->drcha;//se sube el hijo derecho en su lugar
                delete aux;
            }else{//tiene dos hijos: se coloca en su sitio el maximo del subarbol izquierdo
                borrarMaximo<ITF>(nodo->izqda, nodo->elemento);
            }
            borrado = true;
        }
    }

    //Libera toda la memoria del arbol y deja la coleccion vacia.
    template<typename ITF>
    void liberar(coleccionITF<ITF>& c){
        liberarRec<ITF>(c.raiz);//libera todos los nodos del arbol (deja c.raiz a nullptr)
        c.tamanyo = 0;
        liberar(c.iterPila);//libera la pila del iterador
    }



    /* -------------------------------------------------------------------------
    Crea una colección vacía (sin ítems).

    Entrada:
        c-> colección de tipo coleccionITF, pasada por referencia.
    Salida:
        La colección queda inicializada y vacía.
    ------------------------------------------------------------------------- */
    template<typename ITF>
    void crear(coleccionITF<ITF>& c){
        c.raiz = nullptr;//arbol vacio
        c.tamanyo = 0;
        crearVacia(c.iterPila);//pila del iterador vacia
    }

    /* -------------------------------------------------------------------------
    Comprueba si en la colección existe algún ítem cuyo identificador
    sea igual a "ident".

    Entradas:
        c-> colección constante de tipo coleccionITF.
        ident-> identificador del ítem a buscar.
    Salida:
        Verdadero si existe un ítem con identificador "ident"; falso en caso
        contrario.
    ------------------------------------------------------------------------- */
    template<typename ITF>
    bool esta(const coleccionITF<ITF>&c,const string& ident){
        return buscarRec<ITF>(c.raiz, ident) != nullptr;//esta si buscarRec devuelve un nodo
    }

    /* -------------------------------------------------------------------------
    Añade a la colección el ítem "i", siempre que no exista ya en ella
    ningún ítem con el mismo identificador que "i".

    Entradas:
        c-> colección de tipo coleccionITF, pasada por referencia.
        i-> ítem (ITF) que se desea añadir a la colección.
    Salida:
        La colección se modifica añadiendo "i" (manteniendo el orden creciente
        por identificador); si ya existía un ítem con ese identificador, la
        colección queda igual.
    ------------------------------------------------------------------------- */
    template<typename ITF>
    void anadir(coleccionITF<ITF>& c, const  ITF& i){
        bool anadido = false;
        anadirRec<ITF>(c.raiz, i, anadido);
        if(anadido){//solo se cuenta si de verdad se ha insertado (no estaba repetido)
            c.tamanyo++;
        }
    }

    /* -------------------------------------------------------------------------
    Sustituye en la colección el ítem cuyo identificador coincide con el de "i"
    por el propio "i", si dicho identificador existe en la colección.

    Entradas:
        c-> colección de tipo coleccionITF, pasada por referencia.
        i-> ítem (ITF) con la nueva información a almacenar.
    Salida:
        La colección se modifica reemplazando el ítem que tenía el mismo
        identificador que "i"; si no existe ningún ítem con ese identificador,
        la colección queda igual.
    ------------------------------------------------------------------------- */
    template<typename ITF>
    void actualizar(coleccionITF<ITF>& c, const  ITF& i){
        typename coleccionITF<ITF>::Nodo* aux = buscarRec<ITF>(c.raiz, identificador(i));
        if(aux != nullptr){//si existe ese identificador, se sustituye su elemento por el nuevo
            aux->elemento = i;
        }
    }

    /* -------------------------------------------------------------------------
    Elimina de la colección el ítem cuyo identificador es igual a "ident",
    si existe en ella.

    Entradas:
        c-> colección de tipo coleccionITF, pasada por referencia.
        ident-> identificador del ítem que se desea eliminar.
    Salida:
        La colección se modifica eliminando dicho ítem; si no hay ningún ítem
        con identificador "ident", la colección queda igual.
    ------------------------------------------------------------------------- */
    template<typename ITF>
    void borrar(coleccionITF<ITF>&c,const string& ident){
        bool borrado = false;
        quitarRec<ITF>(c.raiz, ident, borrado);
        if(borrado){//solo baja el tamaño si existia y se ha borrado
            c.tamanyo--;
        }
    }

    /* -------------------------------------------------------------------------
    Obtiene el ítem de la colección cuyo identificador es igual a "ident",
    en caso de que exista.

    Entradas:
        c-> colección constante de tipo coleccionITF.
        ident-> identificador del ítem que se desea obtener.
    Salidas:
        i-> parámetro donde se devuelve el ítem localizado (si existe).
        Valor de retorno: verdadero si existe un ítem con identificador
                            "ident"; falso en caso contrario.
    ------------------------------------------------------------------------- */
    template<typename ITF>
    bool obtenerITF(const coleccionITF<ITF>&c, const string& ident, ITF& i){
        typename coleccionITF<ITF>::Nodo* aux = buscarRec<ITF>(c.raiz, ident);
        if(aux != nullptr){//si lo encuentra, se devuelve su elemento en i
            i = aux->elemento;
            return true;
        }
        return false;
    }


    template<typename ITF>
    void obsoletosRec(typename coleccionITF<ITF>::Nodo* nodo, const Fecha& f, const string& separador, string& res, bool& primer){
        //Post-orden: primero el subarbol izquierdo, luego el derecho y finalmente el nodo actual
        if(nodo != nullptr){
            obsoletosRec<ITF>(nodo->izqda, f, separador, res, primer);
            obsoletosRec<ITF>(nodo->drcha, f, separador, res, primer);
            if(anterior(fecha(nodo->elemento), f)){
                if(!primer){
                    res += separador;
                }
                res += identificador(nodo->elemento);
                primer = false;
            }
        }
    }
    /* -------------------------------------------------------------------------
    Devuelve la cadena resultante de concatenar los identificadores de todos
    los ítems de la colección cuya fecha es estrictamente anterior a "f",
    separados entre sí por la cadena "separador".

    Entradas:
        c-> colección constante de tipo coleccionITF.
        f-> fecha de referencia; se consideran los ítems con fecha estrictamente anterior a ella.
        separador-> cadena que se intercala entre identificadores consecutivos.
    Salida:
        Cadena con los identificadores siguiendo un post-orden de los items
        obsoletos respecto a "f"; cadena vacía si no hay ninguno.
    ------------------------------------------------------------------------- */
    template<typename ITF>
    string obsoletos(const coleccionITF<ITF>&c,const Fecha& f, const string& separador ){
        
        string resultado="";
        using Nodo = typename coleccionITF<ITF>::Nodo;
        Nodo* aux = c.raiz;
        bool primer=true;
        obsoletosRec<ITF>(aux, f, separador, resultado, primer);
        return resultado;
        
    }

    template<typename ITF>
    void purgarRec(typename coleccionITF<ITF>::Nodo*& nodo, const Fecha& f, int& borrados){
        bool borrado = false;
        if(nodo != nullptr){
            purgarRec<ITF>(nodo->izqda, f, borrados);
            purgarRec<ITF>(nodo->drcha, f, borrados);
            if(anterior(fecha(nodo->elemento), f)){//si la fecha es anterior a f, el item es obsoleto y se borra
                quitarRec<ITF>(nodo, identificador(nodo->elemento),borrado);
                if(borrado){
                    borrados++;
                }

            }
        }
    }
    /* -------------------------------------------------------------------------
    Elimina de la colección todos los ítems cuya fecha sea estrictamente
    anterior a la fecha "f".

    Entradas:
        c-> colección de tipo coleccionITF, pasada por referencia.
        f-> fecha de referencia; se eliminan los ítems con fecha estrictamente anterior a ella.
    Salida:
        La colección se modifica eliminando todos los ítems obsoletos respecto a "f".
    ------------------------------------------------------------------------- */
    template<typename ITF>
    void purgar(coleccionITF<ITF>&c,const Fecha& f){
        int borrados = 0;
        purgarRec<ITF>(c.raiz, f, borrados);
        c.tamanyo -= borrados;

    }


    template<typename ITF>
    void existeTemaRec(typename coleccionITF<ITF>::Nodo* nodo, const string& t, bool& existe){
        if(nodo != nullptr && !existe){
            if(tema(nodo->elemento) == t){
                existe = true;
            }else{//el tema no ordena el arbol, hay que mirar los dos subarboles
                existeTemaRec<ITF>(nodo->izqda, t, existe);
                existeTemaRec<ITF>(nodo->drcha, t, existe);
            }
        }
    }

    /* -------------------------------------------------------------------------
    Comprueba si en la colección existe algún ítem cuyo tema sea igual a "t".

    Entradas:
        c-> colección constante de tipo coleccionITF.
        t-> tema que se desea buscar.
    Salida:
        Verdadero si existe al menos un ítem con tema "t"; falso en caso contrario.
    ------------------------------------------------------------------------- */
    template<typename ITF>
    bool existeTema(const coleccionITF<ITF>&c,const string& t){
        using Nodo = typename coleccionITF<ITF>::Nodo;
        Nodo* aux = c.raiz;
        bool existe = false;
        existeTemaRec<ITF>(aux, t, existe);
        return existe;
    }


    template<typename ITF>//Preorden: primero el nodo actual, luego el izquierdo y finalmente el derecho
    void delTemaRec(typename coleccionITF<ITF>::Nodo* nodo, const string& t,
                    const string& separador, string& res, bool& primer){
        if(nodo != nullptr){
            if(tema(nodo->elemento) == t){
                if(!primer){
                    res += separador;
                }
                res += identificador(nodo->elemento);
                primer = false;
            }
            delTemaRec<ITF>(nodo->izqda, t, separador, res, primer);
            delTemaRec<ITF>(nodo->drcha, t, separador, res, primer);
        }
    }
    /* -------------------------------------------------------------------------
    Devuelve la cadena resultante de concatenar los identificadores de todos
    los ítems de la colección cuyo tema es igual a "t", separados entre sí por
    la cadena "separador". (Operación de consulta: no modifica la colección.)

    Entradas:
        c-> colección constante de tipo coleccionITF.
        t-> tema cuyos ítems se desean listar.
        separador-> cadena que se intercala entre identificadores consecutivos.
    Salida:
        Cadena con los identificadores (en pre-orden del árbol) de los ítems del
        tema "t"; cadena vacía si no hay ninguno.
    ------------------------------------------------------------------------- */
    template<typename ITF>
    string delTema(const coleccionITF<ITF>& c, const string& t, const string& separador){
        
        string resultado="";
        using Nodo = typename coleccionITF<ITF>::Nodo;
        Nodo* aux = c.raiz;
        bool primer=true;
        delTemaRec<ITF>(aux, t, separador, resultado, primer);
        return resultado;
    }


    template<typename ITF>
    void zanjarTemaRec(typename coleccionITF<ITF>::Nodo*& nodo, const string& t, int& borrados){
        bool borrado = false;
        if(nodo != nullptr){
            zanjarTemaRec<ITF>(nodo->izqda, t, borrados);
            zanjarTemaRec<ITF>(nodo->drcha, t, borrados);
            if(tema(nodo->elemento) == t){//si el item es de ese tema, se borra del arbol
                quitarRec<ITF>(nodo, identificador(nodo->elemento),borrado);
                if(borrado){
                    borrados++;
                }
            }
        }
    }

    /* -------------------------------------------------------------------------
    Elimina de la colección todos los ítems cuyo tema sea igual a "t".

    Entradas:
        c-> colección de tipo coleccionITF, pasada por referencia.
        t-> tema cuyos ítems se desean eliminar.
    Salida:
        La colección se modifica eliminando todos los ítems con tema "t".
    ------------------------------------------------------------------------- */
    template<typename ITF>
    void zanjarTema(coleccionITF<ITF>& c, const string& t){
        
        int borrados = 0;
        zanjarTemaRec<ITF>(c.raiz, t, borrados);
        c.tamanyo -= borrados;

    }

    /* -------------------------------------------------------------------------
    Indica si la colección está vacía.

    Entrada:
        c-> colección constante de tipo coleccionITF.
    Salida:
        Verdadero si la colección no contiene ningún ítem; falso en caso contrario.
    ------------------------------------------------------------------------- */
    template<typename ITF>
    bool  esVacia(const coleccionITF<ITF>& c){
        return c.raiz == nullptr;
    }

    /* -------------------------------------------------------------------------
    Devuelve el número de ítems que contiene la colección.

    Entrada:
        c-> colección constante de tipo coleccionITF.
    Salida:
        Número entero de ítems de la colección.
    ------------------------------------------------------------------------- */
    template<typename ITF>
    int tamanyo(const coleccionITF<ITF>& c){
        return c.tamanyo;
    }

    //Funciones del iterador

    /* -------------------------------------------------------------------------
    Inicializa el iterador de la colección para comenzar a recorrer sus ítems,
    de forma que el primero en visitarse sea el de identificador (lexicográfico)
    menor.

    Entrada:
        c-> colección de tipo coleccionITF, pasada por referencia.
    Salida:
        La colección queda preparada para iniciar un recorrido secuencial
        ordenado crecientemente por identificador.
    ------------------------------------------------------------------------- */
    template<typename ITF> void iniciarIterador(coleccionITF<ITF>& c){
        liberar(c.iterPila);//por si quedaba algo de un recorrido anterior
        typename coleccionITF<ITF>::Nodo* aux = c.raiz;
        while(aux != nullptr){//se apila todo el camino izquierdo desde la raiz
            apilar(c.iterPila, aux);
            aux = aux->izqda;
        }
    }

    /* -------------------------------------------------------------------------
    Comprueba si queda algún ítem por visitar con el iterador de la colección.

    Entrada:
        c-> colección constante de tipo coleccionITF.
    Salida:
        Verdadero si todavía queda algún ítem por visitar; falso si ya se ha
        visitado el último.
    ------------------------------------------------------------------------- */
    template<typename ITF> bool existeSiguiente(const coleccionITF<ITF>& c){
        return !esVacia(c.iterPila);//queda algo por visitar si la pila no esta vacia
    }

    /* -------------------------------------------------------------------------
    Devuelve el siguiente ítem a visitar con el iterador de la colección.
    Operación parcial: solo está definida si existeSiguiente(c) es verdadero.

    Entrada:
        c-> colección constante de tipo coleccionITF.
    Salida:
        i-> parámetro donde se devuelve el ítem actual al que apunta el iterador.
    ------------------------------------------------------------------------- */
    template<typename ITF> void siguiente(const coleccionITF<ITF>& c, ITF& i){
        typename coleccionITF<ITF>::Nodo* aux;
        bool error;
        cima(c.iterPila, aux, error);//la cima de la pila es el siguiente a visitar (in-orden)
        if(!error){
            i = aux->elemento;
        }
    }

    /* -------------------------------------------------------------------------
    Avanza el iterador de la colección para que el siguiente ítem a visitar sea
    el de menor identificador de entre los que aún no se han visitado.
    Operación parcial: solo está definida si existeSiguiente(c) es verdadero.

    Entrada:
        c-> colección de tipo coleccionITF, pasada por referencia.
    Salida:
        El iterador queda situado en el siguiente ítem del recorrido.
    ------------------------------------------------------------------------- */
    template<typename ITF> void avanza(coleccionITF<ITF>& c){
        typename coleccionITF<ITF>::Nodo* aux;
        bool error;
        cima(c.iterPila, aux, error);
        if(!error){
            desapilar(c.iterPila);//se quita el nodo ya visitado
            aux = aux->drcha;//y se apila el camino izquierdo de su hijo derecho
            while(aux != nullptr){
                apilar(c.iterPila, aux);
                aux = aux->izqda;
            }
        }
    }

    #endif
