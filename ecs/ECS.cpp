//
// Created by Oskar Neuhuber on 26.10.22.
//

#include "ECS.h"
namespace ecs {
EntityId ECS::createEntity()
{
    auto id = nextId++;
    entities[id] = {};
    std::cout << "Created entity " << id << std::endl;
    return id;
}

bool ECS::satisfiesRequirements(const std::unordered_set<ComponentType> &components,
                                const std::unordered_set<ComponentType> &requiredComponents)
{
    return std::all_of(requiredComponents.begin(), requiredComponents.end(),
                       [&components](ComponentType componentType) { return components.contains(componentType); });
}

void ECS::removeEntity(EntityId i)
{
    std::cout << "Removing entity " << i << std::endl;
    std::cout << "entitycount: " << entities.size() << std::endl;
    std::cout << "componentCounts: " << componentSets.size() << std::endl;
    for (const auto &[key, val] : componentSets) {
        std::cout << "componentCount " << key << " : " << val->size() << std::endl;
    }
    std::cout << "systemCounts: " << systems.size() << std::endl;
    for (const auto &system : systems) {
        std::cout << "systemCount " << system->requiredComponents.size() << " : " << system->entities.size()
                  << std::endl;
    }

    for (ComponentType type : entities[i]) {
        componentSets[type]->erase(i);
    }

    for (const auto &system : systems) {
        system->entities.erase(i);
    }
    entities.erase(i);

    std::cout << "Removed entity " << i << std::endl;

    std::cout << "entitycount: " << entities.size() << std::endl;
    std::cout << "componentCounts: " << componentSets.size() << std::endl;
    for (const auto &[key, val] : componentSets) {
        std::cout << "componentCount " << key << " : " << val->size() << std::endl;
    }
    std::cout << "systemCounts: " << systems.size() << std::endl;
    for (const auto &system : systems) {
        std::cout << "systemCount " << system->requiredComponents.size() << " : " << system->entities.size()
                  << std::endl;
    }
}
} // namespace ecs
