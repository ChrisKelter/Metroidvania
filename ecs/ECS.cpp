//
// Created by Oskar Neuhuber on 26.10.22.
//

#include "ECS.h"
namespace ecs {

std::size_t TypeIdProvider::nextId = 0;

EntityId ECS::createEntity()
{
    auto id = nextId++;
    entities[id] = {};
    entitiesVector.push_back(id);
    assert(entities.size() == entitiesVector.size());
    return id;
}

void ECS::deleteEntity(EntityId entity)
{
    for (const auto &[_,system] : systems) {
        system->removeEntity(entity);
    }

    for (const TypeId &type : entities.at(entity)) {
        componentSets[type]->erase(entity);
    }

    entities.erase(entity);
    entitiesVector.erase(std::remove(entitiesVector.begin(), entitiesVector.end(), entity), entitiesVector.end());
}

void ECS::clearExcept(const std::vector<EntityId>& except) {
    const auto copy = entitiesVector;
    for (auto entity : copy) {
        if (std::find(except.begin(), except.end(), entity) == except.end()) {
            deleteEntity(entity);
        }
    }
    assert(entities.size() == except.size());
    assert(entitiesVector.size() == except.size());
}

void System::addRequiredComponent(const TypeId &type, std::shared_ptr<IComponentSet> componentSet)
{
    requiredComponents.insert(type);
    componentSets.insert(std::make_pair(type, std::move(componentSet)));
}

bool System::satisfiesRequirements(const std::unordered_set<TypeId> &components) const
{
    return std::all_of(
        requiredComponents.begin(), requiredComponents.end(),
        [&components](const TypeId &componentType) {
            if (auto search = components.find(componentType); search != components.end()) {
                return true;
            }
            return false;
            /* cpp 20: components.contains(componentType);*/
        });
}

void System::addEntity(EntityId entity)
{
    entities.insert(entity);
    fiEntities.push_back(entity);
}

void System::removeEntity(EntityId entity)
{
    entities.erase(entity);
    fiEntities.erase(std::remove(fiEntities.begin(), fiEntities.end(), entity), fiEntities.end());
}

} // namespace ecs
