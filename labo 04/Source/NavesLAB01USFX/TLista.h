// NavesUSFX_012026 - Laboratorio 04
// Contenedor LISTA ENLAZADA implementado con TEMPLATES (estructura de datos propia).
// NO usa TArray: es una lista simplemente enlazada hecha desde cero.

#pragma once

#include "CoreMinimal.h"

template <typename T>
class TLista
{
private:
	// Nodo: cada elemento guarda su dato y un puntero al siguiente
	struct Nodo
	{
		T Dato;
		Nodo* Siguiente;

		Nodo(const T& EnDato) : Dato(EnDato), Siguiente(nullptr) {}
	};

	Nodo* Cabeza;   // primer nodo
	Nodo* Cola;     // ultimo nodo (para insertar al final en O(1))
	int32 Cantidad; // numero de elementos

public:
	// Constructor: lista vacia
	TLista() : Cabeza(nullptr), Cola(nullptr), Cantidad(0) {}

	// Destructor: libera toda la memoria reservada
	~TLista()
	{
		Limpiar();
	}

	// --- Regla de los tres (copia segura de la lista) ---
	TLista(const TLista& Otra) : Cabeza(nullptr), Cola(nullptr), Cantidad(0)
	{
		for (Nodo* N = Otra.Cabeza; N != nullptr; N = N->Siguiente)
		{
			Agregar(N->Dato);
		}
	}

	TLista& operator=(const TLista& Otra)
	{
		if (this != &Otra)
		{
			Limpiar();
			for (Nodo* N = Otra.Cabeza; N != nullptr; N = N->Siguiente)
			{
				Agregar(N->Dato);
			}
		}
		return *this;
	}

	// Insertar un elemento al FINAL de la lista
	void Agregar(const T& Dato)
	{
		Nodo* Nuevo = new Nodo(Dato);
		if (Cabeza == nullptr)
		{
			Cabeza = Nuevo;
			Cola = Nuevo;
		}
		else
		{
			Cola->Siguiente = Nuevo;
			Cola = Nuevo;
		}
		Cantidad++;
	}

	// Insertar un elemento al INICIO de la lista
	void AgregarInicio(const T& Dato)
	{
		Nodo* Nuevo = new Nodo(Dato);
		Nuevo->Siguiente = Cabeza;
		Cabeza = Nuevo;
		if (Cola == nullptr)
		{
			Cola = Nuevo;
		}
		Cantidad++;
	}

	// Obtener el dato en una posicion dada (recorre la lista)
	T Obtener(int32 Indice) const
	{
		Nodo* N = Cabeza;
		int32 i = 0;
		while (N != nullptr && i < Indice)
		{
			N = N->Siguiente;
			i++;
		}
		check(N != nullptr); // el indice debe ser valido
		return N->Dato;
	}

	// Eliminar el elemento en una posicion dada
	bool Eliminar(int32 Indice)
	{
		if (Indice < 0 || Indice >= Cantidad)
		{
			return false;
		}

		Nodo* AEliminar = nullptr;

		if (Indice == 0)
		{
			AEliminar = Cabeza;
			Cabeza = Cabeza->Siguiente;
			if (Cabeza == nullptr)
			{
				Cola = nullptr;
			}
		}
		else
		{
			Nodo* Anterior = Cabeza;
			for (int32 i = 0; i < Indice - 1; i++)
			{
				Anterior = Anterior->Siguiente;
			}
			AEliminar = Anterior->Siguiente;
			Anterior->Siguiente = AEliminar->Siguiente;
			if (AEliminar == Cola)
			{
				Cola = Anterior;
			}
		}

		delete AEliminar;
		Cantidad--;
		return true;
	}

	int32 Tamano() const { return Cantidad; }

	bool EstaVacia() const { return Cantidad == 0; }

	// Liberar toda la memoria de los nodos
	void Limpiar()
	{
		Nodo* Actual = Cabeza;
		while (Actual != nullptr)
		{
			Nodo* Temp = Actual;
			Actual = Actual->Siguiente;
			delete Temp;
		}
		Cabeza = nullptr;
		Cola = nullptr;
		Cantidad = 0;
	}
};
