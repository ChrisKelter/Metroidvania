//
// Created by Oskar Neuhuber on 25.10.22.
//
#pragma once

#include <cassert>
#include <utility>


namespace ecs {
template <typename T>
void ComponentSet<T>::add(EntityId id, T &&component)
{
    components.insert(std::make_pair(id, std::move(component)));
}

template <typename T>
void ComponentSet<T>::erase(EntityId id)
{
    components.erase(id);
}

template <typename T>
size_t ComponentSet<T>::size() const
{
    return components.size();
}

template <typename T>
T &ComponentSet<T>::get(EntityId id)
{
    return components.at(id);
}

template <typename T>
bool ComponentSet<T>::contains(EntityId id) const
{
    return components.find(id) != components.end();
}

template <class T>
T &System::getComponent(EntityId id)
{
    assert(std::find(requiredComponents.begin(), requiredComponents.end(), getComponentType<T>()) != requiredComponents.end());
    auto &componentSet = componentSets.at(getComponentType<T>());
    auto tSet = std::static_pointer_cast<ComponentSet<T>>(componentSet);
    T &t = tSet->get(id);
    return t;
}

template <class T>
T &ECS::getComponent(EntityId id) const
{
    auto componentSet = std::static_pointer_cast<ComponentSet<T>>(componentSets.at(getComponentType<T>()));
    T &t = componentSet->get(id);
    return t;
}

template <class T>
bool ECS::hasComponent(EntityId id) const
{
    const auto componentSet = std::static_pointer_cast<ComponentSet<T>>(componentSets.at(getComponentType<T>()));
    return componentSet->contains(id);
}

template <typename T>
void ECS::registerComponent()
{
    componentSets.insert(std::make_pair(getComponentType<T>(), std::make_shared<ComponentSet<T>>()));
}

template <typename T>
void ECS::addComponent(EntityId entityId, T &&component)
{
    auto type = getComponentType<T>();
    std::cout << "Adding component " << type << " to entity " << entityId << std::endl;
    auto &componentTypes = entities.at(entityId);
    componentTypes.insert(type);
    std::cout << "Entity " << entityId << " now has " << componentTypes.size() << " components" << std::endl;

    assert(componentSets.find(type) != componentSets.end()); // Component must be registered first
    auto set = std::static_pointer_cast<ComponentSet<T>>(componentSets.at(type));
    set->add(entityId, std::forward<T>(component));
    std::cout << "Component set " << type << " now has " << set->size() << " components" << std::endl;

    for (auto &[_, system] : systems) {
        if (system->satisfiesRequirements(componentTypes)) {
            system->addEntity(entityId);
        }
    }
}

template <class T, typename... R>
void ECS::createSystem()
{
    static_assert(std::is_base_of<System, T>::value, "T must inherit from System");

    const auto id = TypeIdProvider::get<T>();
    systems[id] = std::make_unique<T>();
    std::unique_ptr<System> &system = systems[id];

    (registerComponent<R>(),...);
    for (const auto required : {getComponentType<R>()...}) {
        system->addRequiredComponent(required, componentSets.at(required));
    }

    for (auto entity : entitiesVector) {
        auto components = entities.at(entity);

        if (system->satisfiesRequirements(components)) {
            system->addEntity(entity);
        }
    }
}

template <typename T>
T& ECS::getSystem()
{
    const auto id = TypeIdProvider::get<T>();
    return static_cast<T &>(*systems.at(id));
}

} // namespace ecs
