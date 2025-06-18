//
// Created by patrik on 6/17/25.
//

#ifndef TEMPLATEFUNKTIONS_H
#define TEMPLATEFUNKTIONS_H
#include <functional> // Erforderlich für std::function
#include <box2d/box2d.h>
#include "../entityHandler.h"

template<typename T>
void spawnNPCs(
    std::vector<T*>& roomNpcVector,
    const std::vector<b2Vec2>& spawnPoints,
    const std::function<void(const b2Vec2&)>& creationFunc)
{
    if (roomNpcVector.empty())
    {
        for (const auto& spawnPoint : spawnPoints)
        {
            creationFunc(spawnPoint);
            auto& allNpcs = entityHandler::getInstance().getNPCs();
            if (!allNpcs.empty())
            {
                T* newNpc = static_cast<T*>(allNpcs.back().get());
                roomNpcVector.push_back(newNpc);
            }
        }
    }
}

template<typename T>
void despawnAndClear(std::vector<T*>& entityVector)
{
    if (entityVector.empty()) return;

    for (auto* entity : entityVector)
    {
        if (entity)
        {
            entity->Despawn();
        }
    }
    entityVector.clear();
}
#endif //TEMPLATEFUNKTIONS_H
