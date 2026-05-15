import time
import random
import sys

# Aumentamos el límite de recursión para QuickSort y MergeSort con muchos datos
sys.setrecursionlimit(10000)

class Nodo:
    def __init__(self, dato):
        self.dato = dato
        self.siguiente = None
        self.anterior = None

class ListaDoble:
    def __init__(self):
        self.inicio = None
        self.final = None

    def agregar_final(self, d):
        nuevo = Nodo(d)
        if not self.final:
            self.inicio = self.final = nuevo
        else:
            nuevo.anterior = self.final
            self.final.siguiente = nuevo
            self.final = nuevo

    # --- ALGORITMOS ---

    def bubble_sort(self):
        if not self.inicio: return
        intercambiado = True
        while intercambiado:
            intercambiado = False
            actual = self.inicio
            while actual.siguiente:
                if actual.dato > actual.siguiente.dato:
                    actual.dato, actual.siguiente.dato = actual.siguiente.dato, actual.dato
                    intercambiado = True
                actual = actual.siguiente

    def selection_sort(self):
        i = self.inicio
        while i:
            min_nodo = i
            j = i.siguiente
            while j:
                if j.dato < min_nodo.dato:
                    min_nodo = j
                j = j.siguiente
            i.dato, min_nodo.dato = min_nodo.dato, i.dato
            i = i.siguiente

    def insertion_sort(self):
        if not self.inicio: return
        i = self.inicio.siguiente
        while i:
            clave = i.dato
            j = i.anterior
            while j and j.dato > clave:
                j.siguiente.dato = j.dato
                j = j.anterior
            if not j:
                self.inicio.dato = clave
            else:
                j.siguiente.dato = clave
            i = i.siguiente

    # --- MERGE SORT ---
    def _dividir(self, cabeza):
        rapido = lento = cabeza
        while rapido.siguiente and rapido.siguiente.siguiente:
            rapido = rapido.siguiente.siguiente
            lento = lento.siguiente
        temp = lento.siguiente
        lento.siguiente = None
        if temp: temp.anterior = None
        return temp

    def _merge(self, izq, der):
        if not izq: return der
        if not der: return izq
        if izq.dato <= der.dato:
            izq.siguiente = self._merge(izq.siguiente, der)
            if izq.siguiente: izq.siguiente.anterior = izq
            izq.anterior = None
            return izq
        else:
            der.siguiente = self._merge(izq, der.siguiente)
            if der.siguiente: der.siguiente.anterior = der
            der.anterior = None
            return der

    def _merge_sort_rec(self, nodo):
        if not nodo or not nodo.siguiente: return nodo
        segunda = self._dividir(nodo)
        nodo = self._merge_sort_rec(nodo)
        segunda = self._merge_sort_rec(segunda)
        return self._merge(nodo, segunda)

    def ordenar_merge(self):
        self.inicio = self._merge_sort_rec(self.inicio)
        temp = self.inicio
        while temp and temp.siguiente: temp = temp.siguiente
        self.final = temp

    # --- QUICK SORT ---
    def _particion(self, bajo, alto):
        pivote = alto.dato
        i = bajo.anterior
        j = bajo
        while j != alto:
            if j.dato <= pivote:
                i = bajo if i is None else i.siguiente
                i.dato, j.dato = j.dato, i.dato
            j = j.siguiente
        i = bajo if i is None else i.siguiente
        i.dato, alto.dato = alto.dato, i.dato
        return i

    def _quick_sort_rec(self, bajo, alto):
        if alto and bajo != alto and bajo != alto.siguiente:
            p = self._particion(bajo, alto)
            self._quick_sort_rec(bajo, p.anterior)
            self._quick_sort_rec(p.siguiente, alto)

    def ordenar_quick(self):
        self._quick_sort_rec(self.inicio, self.final)

def comparar_algoritmos(cantidad):
    listas = [ListaDoble() for _ in range(5)]
    datos = [random.randint(0, 10000) for _ in range(cantidad)]
    
    for l in listas:
        for d in datos: l.agregar_final(d)

    nombres = ["Bubble", "Selection", "Insertion", "Merge", "Quick"]
    metodos = [listas[0].bubble_sort, listas[1].selection_sort, 
               listas[2].insertion_sort, listas[3].ordenar_merge, 
               listas[4].ordenar_quick]

    print(f"--- Comparación Python ({cantidad} elementos) ---")
    for nombre, metodo in zip(nombres, metodos):
        inicio = time.time()
        metodo()
        fin = time.time()
        ms = (fin - inicio) * 1000
        print(f"{nombre} Sort: {ms:.2f} ms")

if __name__ == "__main__":
    comparar_algoritmos(2000)