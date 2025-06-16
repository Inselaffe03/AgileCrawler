//
// Created by pat on 6/12/25.
//
#include <box2d/box2d.h>
#include "../../../Room.h"

bool performRayCastOnSegments(const b2Vec2& rayOrigin, const b2Vec2& rayEnd, Room& room,
                              const b2CastOutput& playerHitOutput) // Pass player's hit output
{
    for (auto roomSegmentShapeId: room.
         m_segmentShapes) // Assuming m_segmentShapes contains b2ShapeId of relevant shapes/bodies
    {
        if (b2Shape_IsValid(roomSegmentShapeId))
        {
            auto roomBody = b2Shape_GetBody(roomSegmentShapeId);
            b2Transform segmentBodyTransform = b2Body_GetTransform(roomBody);
            b2Vec2 localRayOrigin = b2InvTransformPoint(segmentBodyTransform, rayOrigin);
            b2Vec2 localRayEnd = b2InvTransformPoint(segmentBodyTransform, rayEnd);
            b2Vec2 localRayDirection = localRayEnd - localRayOrigin;

            b2RayCastInput input = { 0 };
            input.origin = localRayOrigin;
            input.translation = localRayDirection;
            input.maxFraction = 1.0f; // Raycast along the full potential path

            int shapeCount = b2Body_GetShapeCount(roomBody);
            if (shapeCount == 0)
            {
                continue;
            }
            std::vector<b2ShapeId> shapeIds(shapeCount);
            int returnCount = b2Body_GetShapes(roomBody, shapeIds.data(), shapeCount);

            for (int i = 0; i < returnCount; ++i)
            {
                b2ShapeId shapeId = shapeIds[i];

                if (b2Shape_GetType(shapeId) == b2_segmentShape)
                {
                    b2Segment segment = b2Shape_GetSegment(shapeId);
                    // The input ray is already in the local space of the body (segmentBodyTransform)
                    // b2Shape_GetSegment gives segment points also in local space of the body.
                    b2CastOutput segmentHitResult = b2RayCastSegment(&input, &segment, false);
                    if (segmentHitResult.hit)
                    {
                        // Compare fractions: if segment is hit at a smaller fraction than the player,
                        // it means the segment is closer.
                        if (segmentHitResult.fraction < playerHitOutput.fraction)
                        {
                            return false; // Obstruction found closer than the player
                        }
                    }
                }
            }
        }
    }
    // If all segments checked and no closer obstruction found
    return true;
}

// Modified to return true if hit, false otherwise
bool performRaycastAndCheckHit(const b2Vec2& rayOrigin, const b2Vec2& rayEnd, const b2BodyId& playerBodyId,
                               Room& room)
{
    b2Transform playerTransform = b2Body_GetTransform(playerBodyId);
    b2Vec2 localRayOrigin = b2InvTransformPoint(playerTransform, rayOrigin);
    b2Vec2 localRayEnd = b2InvTransformPoint(playerTransform, rayEnd);
    b2Vec2 localRayDirection = localRayEnd - localRayOrigin;

    b2RayCastInput input = { 0 };
    input.origin = localRayOrigin;
    input.translation = localRayDirection;
    input.maxFraction = 1.0f;

    int shapeCount = b2Body_GetShapeCount(playerBodyId);
    if (shapeCount == 0)
    {
        // std::cout << "Player body has no shapes to raycast against." << std::endl;
        return false;
    }
    // Using std::vector for safety over VLA
    std::vector<b2ShapeId> shapeIds(shapeCount);
    int returnCount = b2Body_GetShapes(playerBodyId, shapeIds.data(), shapeCount);

    for (int i = 0; i < returnCount; ++i)
    {
        b2ShapeId shapeId = shapeIds[i];

        if (b2Shape_GetType(shapeId) == b2_polygonShape)
        {
            b2Polygon polygon = b2Shape_GetPolygon(shapeId);
            b2CastOutput output = b2RayCastPolygon(&input, &polygon);
            if (output.hit)
            {

                if (performRayCastOnSegments(rayOrigin, rayEnd, room, output))
                {
                    return true;
                }
            }
        }
    }

    return false;
}
