//
// Created by Oskar Neuhuber on 25.10.22.
//

#pragma once
#include <algorithm>
#include <iostream>
#include <memory>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace ecs {
using EntityId = std::size_t;

using TypeId = std::size_t;
struct TypeIdProvider {
    template <class T>
    static TypeId get()
    {
        static auto id = nextId++;
        return id;
    }
    static TypeId nextId;
};

template <typename T>
TypeId getComponentType()
{
    return TypeIdProvider::get<T>();
}

class IComponentSet {
  public:
    virtual ~IComponentSet() = default;
    virtual void erase(EntityId id) = 0;
};

template <typename T>
class ComponentSet : public IComponentSet {
  public:
    void add(EntityId id, T &&component);
    void erase(EntityId id) override;
    size_t size() const;
    T &get(EntityId id);
    bool contains(EntityId id) const;

  private:
    std::unordered_map<EntityId, T> components{};
};

class System {
  public:
    virtual ~System() = default;

    template <class T>
    T &getComponent(EntityId id) const;

    void addRequiredComponent(const TypeId &type, std::shared_ptr<IComponentSet> componentSet);

    bool satisfiesRequirements(const std::unordered_set<TypeId> &components) const;
    void addEntity(EntityId entityId);

    void removeEntity(EntityId entityId);

  private:
    std::unordered_set<TypeId> requiredComponents{};

  protected:
    std::vector<EntityId> fiEntities{};
    std::unordered_set<EntityId> entities{};
    std::unordered_map<TypeId, std::shared_ptr<IComponentSet>> componentSets;
};

class ECS{
  public:
    EntityId createEntity();
    void deleteEntity(EntityId entity);

    template <typename T>
    void registerComponent();

    template <typename T>
    void addComponent(EntityId entityId, T &&component);

    template <class T, typename... R>
    void createSystem();

    template <class T>
    T &getComponent(EntityId id) const;

    template <class T>
    bool hasComponent(EntityId id) const;

    template <typename T>
    T &getSystem();

    void clearExcept(const std::vector<EntityId>& except);

  private:
    EntityId nextId{};
    std::vector<EntityId> entitiesVector{};
    std::unordered_map<EntityId, std::unordered_set<TypeId>> entities;
    std::unordered_map<TypeId, std::shared_ptr<IComponentSet>> componentSets;
    std::unordered_map<TypeId , std::unique_ptr<System>> systems{};

};
} // namespace ecs
#include "ECS.ipp"
