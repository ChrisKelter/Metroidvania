//
// Created by Oskar Neuhuber on 25.10.22.
//

#pragma once
#include <iostream>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <memory>
#include <algorithm>

namespace ecs {
using EntityId = std::size_t;

using ComponentType = std::size_t;
template <typename T>
ComponentType getComponentType()
{
    return typeid(T).hash_code();
}

class IComponentSet {
  public:
    virtual ~IComponentSet() = default;
    virtual void erase(EntityId id) = 0;
    virtual size_t size() const = 0;
};

template <typename T>
class ComponentSet : public IComponentSet {
    std::unordered_map<EntityId, T> components{};

  public:
    void add(EntityId id, T &&component);
    void erase(EntityId id) override;
    size_t size() const override;
    T &get(EntityId id);
};

class System {
  public:
    virtual ~System() = default;
    std::unordered_set<ComponentType> requiredComponents{};
    std::unordered_set<EntityId> entities{};
    std::unordered_map<ComponentType, std::shared_ptr<IComponentSet>> componentSets;

    template <class T>
    T &getComponent(EntityId id);
};

class ECS {
  public:
    EntityId createEntity();

    template <typename T>
    void registerComponent();

    static bool satisfiesRequirements(const std::unordered_set<ComponentType> &components,
                                      const std::unordered_set<ComponentType> &requiredComponents);

    template <typename T>
    void addComponent(EntityId entityId, T &&component);

    template <class T, typename... R>
    std::shared_ptr<T> createSystem();

    void removeEntity(EntityId i);

  private:
    EntityId nextId{};
    std::unordered_map<EntityId, std::unordered_set<ComponentType>> entities;
    std::unordered_map<ComponentType, std::shared_ptr<IComponentSet>> componentSets;
    std::vector<std::shared_ptr<System>> systems{};
};
} // namespace ecs
#include "ECS.ipp"
