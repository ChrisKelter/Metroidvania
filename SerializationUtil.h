//
// Created by Oskar Neuhuber on 19.01.23.
//

#pragma once
#include "Serializer.h"
#include "components/components.h"
#include <toml.hpp>

struct SerializationUtil {
    static float asFloat(const toml::value &value)
    {
        return value.is_floating() ? value.as_floating() : value.as_integer();
    }


};

