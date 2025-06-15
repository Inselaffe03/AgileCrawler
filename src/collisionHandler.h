//
// Created by patrik on 5/31/25.
//

#ifndef COLLISSIONHANDLER_H
#define COLLISSIONHANDLER_H

#include <box2d/box2d.h>

class collisionHandler
{
public:
    collisionHandler() = default;

    ~collisionHandler() = default;

    // Method to handle collision between two objects
    void handleCollision(const b2WorldId& world);

private:
    void handlePlayerCollision(const void *otherUserData,  b2ShapeId shapeIdA, b2ShapeId shapeIdB);

    void handleEnemyCollision(b2ShapeId shapeIdA, b2ShapeId shapeIdB);
};


#endif //COLLISSIONHANDLER_H
