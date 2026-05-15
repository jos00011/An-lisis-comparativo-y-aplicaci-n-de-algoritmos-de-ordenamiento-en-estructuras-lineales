#include <iostream>
#include <chrono>

using namespace std;

struct Nodo {
    int dato = 0;
    Nodo* siguiente;
    Nodo* anterior;
};

class ListaDoble{
    private:
        Nodo* Inicio;
        Nodo* Final;

        Nodo* dividir(Nodo* cabeza) {
            Nodo* rapido = cabeza;
            Nodo* lento = cabeza;
            while (rapido->siguiente && rapido->siguiente->siguiente) {
                rapido = rapido->siguiente->siguiente;
                lento = lento->siguiente;
            }
            Nodo* temp = lento->siguiente;
            lento->siguiente = nullptr;
            if (temp) temp->anterior = nullptr;
            return temp;
        }

        Nodo* merge(Nodo* izq, Nodo* der) {
            if (!izq) return der;
            if (!der) return izq;

            if (izq->dato <= der->dato) {
                izq->siguiente = merge(izq->siguiente, der);
                if (izq->siguiente) izq->siguiente->anterior = izq;
                izq->anterior = nullptr;
                return izq;
            } else {
                der->siguiente = merge(izq, der->siguiente);
                if (der->siguiente) der->siguiente->anterior = der;
                der->anterior = nullptr;
                return der;
            }
        }

        Nodo* mergeSortRec(Nodo* nodo) {
            if (!nodo || !nodo->siguiente) return nodo;
            Nodo* segundaMitad = dividir(nodo);
            nodo = mergeSortRec(nodo);
            segundaMitad = mergeSortRec(segundaMitad);
            return merge(nodo, segundaMitad);
        }

        // QUICKSORT Functions

        void intercambiar(Nodo* a, Nodo* b) {
            int temp = a->dato;
            a->dato = b->dato;
            b->dato = temp;
        }

        Nodo* particion(Nodo* bajo, Nodo* alto) {
            int pivote = alto->dato;
            Nodo* i = bajo->anterior;

            for (Nodo* j = bajo; j != alto; j = j->siguiente) {
                if (j->dato <= pivote) {
                    // Si i es nullptr, significa que empezamos el intercambio en el primer nodo
                    i = (i == nullptr) ? bajo : i->siguiente;
                    intercambiar(i, j);
                }
            }
            i = (i == nullptr) ? bajo : i->siguiente;
            intercambiar(i, alto);
            return i;
        }

        void quickSortRec(Nodo* bajo, Nodo* alto) {
            if (alto != nullptr && bajo != alto && bajo != alto->siguiente) {
                Nodo* p = particion(bajo, alto);
                quickSortRec(bajo, p->anterior);
                quickSortRec(p->siguiente, alto);
            }
        }

    public:
        ListaDoble(){
            Inicio = Final = nullptr;
        }

        void agregarInicio(int d){
            Nodo* nuevo = new Nodo{d, Inicio, nullptr};
            if(!Inicio){
                Inicio = Final = nuevo;
            }
            else {
                Inicio->anterior = nuevo;
                Inicio = nuevo;
            }
        }

        void agregarFinal(int d){
            Nodo* nuevo = new Nodo{d, nullptr, Final};
            if(!Final){
                Inicio = Final = nuevo;
            }
            else {
                Final->siguiente = nuevo;
                Final = nuevo;
            }
        }

        void eliminarInicio(){
            if(!Inicio) return;
            Nodo* temp = Inicio;
            Inicio = Inicio->siguiente;

            if(Inicio){
                Inicio->anterior = nullptr;
            }
            else {
                Final = nullptr;
            }

            delete temp;
        }

        void eliminarFinal(){
            if(!Final) return;
            Nodo* temp = Final;
            Final = Final->anterior;

            if(Final){
                Final->siguiente = nullptr;
            }
            else {
                Inicio = nullptr;
            }

            delete temp;
        }

        void mostrar(){
            Nodo* temp = Inicio;
            cout << "NULL <-> ";
            while (temp) {
                cout << temp->dato << " <-> ";
                temp = temp->siguiente;
            }
            cout << "NULL" << endl;
        }

        void bubbleSort() {
            if (!Inicio) return;
            bool intercambiado;
            do {
                intercambiado = false;
                Nodo* actual = Inicio;
                while (actual->siguiente) {
                    if (actual->dato > actual->siguiente->dato) {
                        swap(actual->dato, actual->siguiente->dato);
                        intercambiado = true;
                    }
                    actual = actual->siguiente;
                }
            } while (intercambiado);
        }

        void selectionSort() {
            for (Nodo* i = Inicio; i != nullptr; i = i->siguiente) {
                Nodo* min = i;
                for (Nodo* j = i->siguiente; j != nullptr; j = j->siguiente) {
                    if (j->dato < min->dato) min = j;
                }
                swap(i->dato, min->dato);
            }
        }

        void insertionSort() {
            if (!Inicio) return;
            Nodo* i = Inicio->siguiente;
            while (i) {
                int clave = i->dato;
                Nodo* j = i->anterior;
                while (j && j->dato > clave) {
                    j->siguiente->dato = j->dato;
                    j = j->anterior;
                }
                if (!j) Inicio->dato = clave;
                else j->siguiente->dato = clave;
                i = i->siguiente;
            }
        }

        void ordenarMergeSort() {
            Inicio = mergeSortRec(Inicio);
            // Re-actualizar el puntero Final
            Nodo* temp = Inicio;
            while (temp && temp->siguiente) temp = temp->siguiente;
            Final = temp;
        }

        void ordenarQuickSort() {
            quickSortRec(Inicio, Final);
        }

        ~ListaDoble() {
            while (Inicio) {
                eliminarInicio();
            }
        }
};

void compararAlgoritmos(int cantidad) {
    ListaDoble l1, l2, l3, l4, l5;
    
    for(int i=0; i<cantidad; i++) {
        int n = rand() % 10000;
        l1.agregarFinal(n);
        l2.agregarFinal(n);
        l3.agregarFinal(n);
        l4.agregarFinal(n);
        l5.agregarFinal(n);
    }

    cout << "--- Comparacion con " << cantidad << " elementos ---" << endl;

    // Medir Bubble
    auto start = chrono::high_resolution_clock::now();
    l1.bubbleSort();
    auto end = chrono::high_resolution_clock::now();
    cout << "Bubble Sort: " << chrono::duration_cast<chrono::milliseconds>(end - start).count() << "ms" << endl;

    // Medir Selection
    start = chrono::high_resolution_clock::now();
    l2.selectionSort();
    end = chrono::high_resolution_clock::now();
    cout << "Selection Sort: " << chrono::duration_cast<chrono::milliseconds>(end - start).count() << "ms" << endl;

    // Medir Insertion
    start = chrono::high_resolution_clock::now();
    l3.insertionSort();
    end = chrono::high_resolution_clock::now();
    cout << "Insertion Sort: " << chrono::duration_cast<chrono::milliseconds>(end - start).count() << "ms" << endl;

    // Medir Merge
    start = chrono::high_resolution_clock::now();
    l4.ordenarMergeSort();
    end = chrono::high_resolution_clock::now();
    cout << "Merge Sort: " << chrono::duration_cast<chrono::milliseconds>(end - start).count() << "ms" << endl;

    // Medir QuickSort
    start = chrono::high_resolution_clock::now();
    l5.ordenarQuickSort();
    end = chrono::high_resolution_clock::now();
    cout << "Quick Sort: " << chrono::duration_cast<chrono::milliseconds>(end - start).count() << "ms" << endl;

}

int main(){
    srand(time(0));
    compararAlgoritmos(2000);

    return 0;
}