//
// Created by patrik on 5/31/25.
//

#ifndef COLLISSIONHANDLER_H
#define COLLISSIONHANDLER_H

#include <box2d/box2d.h>
#include "entityHandler.h"

class collisionHandler {
public:
    collisionHandler() = default;
    ~collisionHandler() = default;

    // Method to handle collision between two objects
    static void handleCollision(const b2WorldId& world, entityHandler& entityHandler);
};



#endif //COLLISSIONHANDLER_H
