//
// Created by chris on 26.11.2022.
//

#ifndef CPP_METROIDVANIA_BUILDER_H
#define CPP_METROIDVANIA_BUILDER_H

#include "../ecs/ECS.h"

class Builder {
  protected:
    ecs::ECS &_ecs;

  public:
    explicit Builder(ecs::ECS &ecs);
};

#endif // CPP_METROIDVANIA_BUILDER_H
