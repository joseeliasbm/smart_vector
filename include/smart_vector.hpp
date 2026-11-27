#pragma once

#include <vector>
#include <iostream>
#include <utility>
#include <algorithm>
#include <ranges>
#include <optional>
#include <initializer_list>
#include <concepts>
#include <stdexcept>
#include <cstddef>

template <typename T>
class smart_vector{
    private:
        std::vector<T> data_;
    public:
        smart_vector() = default;
        smart_vector(std::initializer_list<T> values) : data_(values) {}

        [[nodiscard("[smart_vector] Call to .size() is being discarded.")]] std::size_t size() const{ // [[nodiscard(...)]] asegura que si sellama, el compilador avise que (en caso de no usarse para nada) se está ignorando.
            return data_.size();
        }

        void push(T value){
            data_.push_back(std::move(value)); //Usamos std::move() porque nos asegura 0 o 1 copia + 1 o 2 movimientos. Básicamentes, más que mover datos, lo que hace es "decir" al compilador que ya no usaremosd la variable, y que si puede tomar su memoria, que lo haga para optimizar.
        }

        void insert(std::size_t index, T value){
            if(index > data_.size()){
                throw std::out_of_range("[smart_vector] The given index is invalid."); //out_of_range es una herramineta de la STL para errores de este tipo.
            }
            data_.insert(data_.begin() + index, std::move(value));
        }

        T pop(std::optional<std::size_t> index = std::nullopt) const{
            /*SECCIÓN PARA VALIDAR*/
            if(data_.empty()){ //Si el vector está vacío, es un error
                throw std::out_of_range("[smart_vector] The smart_vector is empty.");
            }
            if(*index >= data_.size()){ //Si el índice es mayor, es un error también.
                throw std::out_of_range("[smart_vector] The given index is invalid.");
            }

            /*SECCIÓN DONDE TODO YA ES VÁLIDO*/
            T value;
            if(index){ //Lo que verifica esto no es un booleano como tal, sino que revisa si el std::optional tiene un valor dentro o no
                //Entonces, si efectivamente hay un valor, accedemos y borramos.
                value = data_.at(*index);
                data_.erase(data_.begin() + index);
            } else{
                //Si no, por defecto tomamos el último elemento y guardamos su valor.
                value = data_.back();
                data_.pop_back();
            }

            return value;
        }

        [[nodiscard("[smart_vector] Call to .empty() is being discarded.")]] bool empty() const{
            return data_.empty();
        }

        void clear(){
            data_.clear();
        }

        
};