//
// Created by pat on 6/12/25.
//

#ifndef RAYCASTING_H
#define RAYCASTING_H

bool performRayCastOnSegments(const b2Vec2& rayOrigin, const b2Vec2& rayEnd, Room& room,
                              const b2CastOutput& playerHitOutput);

bool performRaycastAndCheckHit(const b2Vec2& rayOrigin, const b2Vec2& rayEnd, const b2BodyId& playerBodyId,
                               Room& room);
#endif //RAYCASTING_H
