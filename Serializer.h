//
// Created by Oskar Neuhuber on 19.01.23.
//

#pragma once

#include "toml/value.hpp"
template <typename T>
struct Serializer {};

template <typename T>
concept Serializable = requires {
   {Serializer<T>::key()} -> std::convertible_to<std::string>;
   Serializer<T>::apply(std::declval<T&>(), std::declval<const toml::table&>());
   {Serializer<T>::create(std::declval<const T &>())} -> std::convertible_to<toml::table>;
};
