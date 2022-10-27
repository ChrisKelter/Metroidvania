//
// Created by Oskar Neuhuber on 25.10.22.
//
#pragma once

namespace ecs {
template <typename T>
void ComponentSet<T>::add(EntityId id, T &&component)
{
    components[id] = component;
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
    return components[id];
}

template <class T>
T &System::getComponent(EntityId id)
{
    return static_cast<ComponentSet<T> *>(componentSets[getComponentType<T>()].get())->get(id);
}


template <typename T>
void ECS::registerComponent()
{
    componentSets[getComponentType<T>()] = std::make_shared<ComponentSet<T>>();
}

template <typename T>
void ECS::addComponent(EntityId entityId, T &&component)
{
    auto componentType = getComponentType<T>();
    std::cout << "Adding component " << componentType << " to entity " << entityId << std::endl;
    entities[entityId].insert(componentType);
    std::cout << "Entity " << entityId << " now has " << entities[entityId].size() << " components" << std::endl;

    auto set = std::static_pointer_cast<ComponentSet<T>>(componentSets[componentType]);
    set->add(entityId, std::forward<T>(component));
    std::cout << "Component set " << componentType << " now has " << set->size() << " components" << std::endl;

    for (const auto &system : systems) {
        if (satisfiesRequirements(entities[entityId], system->requiredComponents)) {
            system->entities.insert(entityId);
            std::cout << "System " << system->requiredComponents.size() << " now has " << system->entities.size()
                      << " entities" << std::endl;
        }
    }
}

template <class T, typename... R>
std::shared_ptr<T> ECS::createSystem()
{
    static_assert(std::is_base_of<System, T>::value, "T must inherit from System");
    std::shared_ptr<System> system;
    system = std::make_shared<T>();
    system->requiredComponents = {getComponentType<R>()...};

    for (const auto &component : system->requiredComponents) {
        system->componentSets[component] = componentSets[component];
    }

    for (auto [id, components] : entities) {
        if (satisfiesRequirements(components, system->requiredComponents)) {
            system->entities.insert(id);
        }
    }

    systems.push_back(system);
    return std::static_pointer_cast<T>(system);
}

} // namespace ecs
