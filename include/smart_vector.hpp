#pragma once

#include <vector>
#include <utility>
#include <algorithm>
#include <ranges>
#include <optional>
#include <initializer_list>
#include <concepts>
#include <stdexcept>
#include <cstddef>
#include <iterator>
#include <functional>
#include <type_traits>

template <typename T>
//? Este concept excluye a cualquier caracter, booleano o sus variaciones. Solo admite a tipos numéricos compatibles con std::sort()
concept sortable_numeric_type = 
    (std::integral<T> || std::floating_point<T>) &&
    !std::same_as<std::remove_cv_t<T>, bool> &&
    !std::same_as<std::remove_cv_t<T>, char> &&
    !std::same_as<std::remove_cv_t<T>, signed char> &&
    !std::same_as<std::remove_cv_t<T>, unsigned char> &&
    !std::same_as<std::remove_cv_t<T>, wchar_t> &&
    !std::same_as<std::remove_cv_t<T>, char8_t> &&
    !std::same_as<std::remove_cv_t<T>, char16_t> &&
    !std::same_as<std::remove_cv_t<T>, char32_t> &&
    std::totally_ordered<T> &&
    std::movable<T>;

template <typename T>
class smart_vector{

    //* AUN NO ACEPTAMOS <bool>
    static_assert(!std::is_same_v<std::remove_cv_t<T>, bool>, "[smart_vector] The smart_vector doesn't handle <bool> yet.");

    private:
        std::vector<T> data_;
    public:
        //* SECCIÓN DE ALIAS NECESARIOS

        using value_type = T;
        using size_type = std::size_t;
        using iterator = typename std::vector<T>::iterator;
        using const_iterator = typename std::vector<T>::const_iterator;

        //* SECCIÓN DE CONSTRUCTORES

        smart_vector() = default;
        smart_vector(std::initializer_list<T> values) : data_(values) {}

        //* SECCIÓN DE MÉTODOS NECESARIOS PARA COMPATIBILIDAD
        
        //? Método .size()
        [[nodiscard("[smart_vector] Call to .size() is being discarded.")]] 
        std::size_t size() const noexcept{ // [[nodiscard(...)]] asegura que si sellama, el compilador avise que (en caso de no usarse para nada) se está ignorando.
            return data_.size();
        }

        //? Método .is_empty()
        [[nodiscard("[smart_vector] Call to .is_empty() is being discarded.")]] 
        bool is_empty() const noexcept{
            return data_.empty();
        }

        //? Método(s) .begin()
        iterator begin() noexcept{ return data_.begin(); }
        const_iterator begin() const noexcept{ return data_.begin(); }

        //? Método(s) .end()
        iterator end() noexcept{ return data_.end(); }
        const_iterator end() const noexcept{ return data_.end(); }

        //? Sobrecarga de operadores [] para acceso con índices
        T& operator[](std::size_t index){ 
            if(index >= data_.size()){
                throw std::out_of_range("[smart_vector] Given index is invalid.");
            }
            return data_[index]; 
        }
        const T& operator[](std::size_t index) const{ 
            if(index >= data_.size()){
                throw std::out_of_range("[smart_vector] Given index is invalid.");
            }
            return data_.at(index); 
        }

        //* SECCIÓN DE MÉTODOS PROPIOS DE LA LIBRERÍA
        void push(T value){
            data_.push_back(std::move(value)); //Usamos std::move() porque nos asegura 0 o 1 copia + 1 o 2 movimientos. Básicamentes, más que mover datos, lo que hace es "decir" al compilador que ya no usaremosd la variable, y que si puede tomar su memoria, que lo haga para optimizar.
        }

        void insert(std::size_t index, T value){
            if(index > data_.size()){
                throw std::out_of_range("[smart_vector] The given index is invalid."); //out_of_range es una herramineta de la STL para errores de este tipo.
            }
            data_.insert(data_.begin() + index, std::move(value));
        }

        T pop(std::optional<std::size_t> index = std::nullopt){
            /*SECCIÓN PARA VALIDAR*/
            if(data_.empty()){ //Si el vector está vacío, es un error
                throw std::out_of_range("[smart_vector] The smart_vector is empty.");
            }
            if(index.has_value() && *index >= data_.size()){ //Si el índice es mayor, es un error también.
                throw std::out_of_range("[smart_vector] The given index is invalid.");
            }

            /*SECCIÓN DONDE TODO YA ES VÁLIDO*/
            T value;
            if(index){ //Lo que verifica esto no es un booleano como tal, sino que revisa si el std::optional tiene un valor dentro o no
                //Entonces, si efectivamente hay un valor, accedemos y borramos.
                value = data_.at(*index);
                auto idx = static_cast<std::iter_difference_t<*index>;
                data_.erase(data_.begin() + idx);
            } else{
                //Si no, por defecto tomamos el último elemento y guardamos su valor.
                value = data_.back();
                data_.pop_back();
            }

            return value;
        }

        void clear() noexcept{
            data_.clear();
        }

        void sort() requires sortable_numeric_type<T>{
            std::ranges::sort(data_);
        }

        void reverse(){
            std::ranges::reverse(data_);
        }

        [[nodiscard("[smart_vector] Call to .filter() is being discarded.")]] 
        smart_vector<T> filter(std::predicate<const T&> auto pred) const{
            smart_vector<T> result;
            for(std::size_t i = 0; i < data_.size(); i++){
                if(std::invoke(pred, data_[i])){
                    result.push(data_[i]);
                }
            }
            return result;
        }

        [[nodiscard("[smart_vector] Call to .search() is being discarded.")]] 
        std::optional<std::size_t> search(const T& value) const requires std::equality_comparable<T>{
            auto it = std::ranges::find(data_, value);
            if(it == data_.end()){
                return std::nullopt;
            }
            return static_cast<std::size_t>(std::distance(data_.begin(), it));
        }
};