#ifndef LISTARRAY_H
#define LISTARRAY_H

#include <ostream>
#include <stdexcept>
#include "List.h"

template <typename T> 
class ListArray : public List<T> { //hereda publicamente la anterior lista

    private:
	static const int MINSIZE = 2;    
        T* arr;
	int max;
	int n;
	void resize (int new_size){
                T* nuevo_arr = new T[new_size];
                for (int i = 0; i < n; i++){
                        nuevo_arr[i] = arr[i];
                }
                delete[] arr;
                arr = nuevo_arr;
                max = new_size;
	};
	

    public:
        ListArray (){
		max = MINSIZE;
		n = 0;
		arr = new T [MINSIZE];
	};
	~ListArray() override{
		delete [] arr;
	}
	T operator [] (int pos){
	if ( pos < 0 || pos >= n){
		throw std::out_of_range("Posicion fuera del rango");
		}
	return arr[pos];
	}
	friend std::ostream& operator <<(std::ostream &out, const ListArray<T> &list){
		out << "List => ";
			if(list.n == 0){
				out << "[]";
				return out;
			}

			out << "[" << std::endl;
			for(int i = 0; i < list.n; i++){
				out << "  " << list.arr[i];
				if(i < list.n-1) out << std::endl;
			}
			out << std::endl << "]";
			return out;
	}
	

	void insert(int pos, T e) override{
	    if(pos < 0 || pos > n){
		throw std::out_of_range("Posición inválida!");
		}

		if(n == max){
			resize(max * 2);
		}


		for(int i = n; i > pos; i--){
				arr[i] = arr[i-1];
			}

			arr[pos] = e;
			n++;
		}

		T remove(int pos) override{
			if(pos < 0 || pos >= n){
				throw std::out_of_range("Posición inválida!");
			}

			if(n == max){
				resize(max * 2);
			}

			T removed = arr[pos];

			for(int i = pos; i < n-1; i++){
				arr[i] = arr[i+1];
			}

			n--;

			if(n < max / 4 && max > MINSIZE){
				resize(max / 2);
			}

			return removed;
		}

		T get(int pos) const override{
			if(pos < 0 || pos >= n){
				throw std::out_of_range("Posición inválida!");
			}

			return arr[pos];
		}

		int search(T e) const override{
			for(int i = 0; i < n; i++){
				if(arr[i] == e){
					return i;
				}
			}

			return -1;
		}

		bool empty() const override {
			return n == 0;
		}

		int size() const override {
			return n;
		}

		void append(T e) override {
			insert(n, e);
		}

		void prepend(T e) override {
			insert(0, e);
		} 

};




#endif
