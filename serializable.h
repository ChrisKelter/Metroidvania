//
// Created by Oskar Neuhuber on 19.01.23.
//

#pragma once

#include "toml/value.hpp"
template <typename T>
struct serializable {
    virtual void apply(T &t, const toml::table &saveData) = 0;
    virtual toml::table create(const T &t) = 0;
};
