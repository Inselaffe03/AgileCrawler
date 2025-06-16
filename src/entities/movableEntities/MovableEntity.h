//
// Created by Justus on 13.05.2025.
//

#ifndef FH_PROJEKT_MOVABLEENTITY_H
#define FH_PROJEKT_MOVABLEENTITY_H

#include <iostream>
#include <box2d/box2d.h>
#include <SFML/Graphics/Texture.hpp>
#include "SFML/Graphics/Sprite.hpp"
#include "SFML/Graphics/RenderWindow.hpp"
#include "SFML/Graphics/RenderWindow.hpp"
#include <cassert>
#include "../../Items/Effects.h"


#include "../../Constants.h"

namespace Entity
{
    class MovableEntity {
        std::string texturePath;
        int textureTopPos, textureLeftPos, textureWidth, textureHeigth;
        sf::Texture m_texture;
        float scale;
        b2ShapeId m_shapeID;
    public:
        b2BodyId m_bodyId;
        bool bm_isSpawned;
        sf::Sprite m_sprite;
        std::vector<Effects> m_currentEffects;

        /// ctor
        /// \param _texturePath path to the combined sprite
        /// \param _textureTopPos top pixel position of the sprite to render
        /// \param _textureLeftPos left pixel position of the sprite to render
        /// \param _textureWidth width of the sprite to render
        /// \param _textureHeigth heigth of the sprite to render
        MovableEntity(std::string _texturePath, int _textureTopPos, int _textureLeftPos, int _textureWidth,
                      int _textureHeigth, float _scale);

        virtual ~MovableEntity();

        /// Spawns the Entity in the world
        /// \param worldId the id to the physics world
        /// \param position the starting position of the entity
        /// \param scale scaling
        void Spawn(b2WorldId worldId, b2Vec2 position, b2BodyType type = b2_dynamicBody);

        /// destroys the object and its childs
        virtual void Despawn();

        /// get position of the physics body
        /// \return position
        b2Vec2 getPosition() const;

        /// set position of players physics body
        /// \param _position new position
        void setPosition(b2Vec2 _position);

        /// set position of players physics body
        /// \param x x position
        /// \param y y position
        void setPosition(float x, float y);

        /// get linear velocity of the physics body
        /// \return linear velocity
        b2Vec2 getLinearVelocity() const;

        /// set linear velocity of the pyhsics body
        /// \param new linear velocity
        void setLinearVelocity(b2Vec2 velocity) const;

        /// set linear velocity of the pyhsics body
        /// \param x new x-axis linear velocity
        /// \param y new y-axis linear velocity
        void setLinearVelocity(float x, float y) const;

        /// get rotation of the physics body
        /// \return rotation. Get Angle of b2Rot with b2Rot_GetAngle(...) as radians.
        b2Rot getRotation() const;

        /// set rotation of the physics body
        /// \param rotation new rotation, Convert radians to b2Rot with b2MakeRot(...).
        void setRotation(b2Rot rotation) const;

        /// get angular velocity of the pyhsics body
        /// \return angular velocity in radians per second
        float getAngularVelocity() const;

        /// set angular velocity of the pyhsics body
        /// \param a new angulat velocity in radians per second
        void setAngularVelocity(float a) const;

        b2ShapeId getShapeId() const {
            return m_shapeID;
        }

        /// update physics. Call this before the render()
        virtual void update(float deltaTime);

        /// render the object to the window
        /// \param window the window, the object is drawn to
        virtual void render(sf::RenderWindow &window);

        /// update the effects of the entity
        virtual void updateEffects();

        /// checks if the entity has a specific effect
        bool hasEffect(effectType effectType) const;

        bool isSpawned() const {
            return bm_isSpawned;
        }
        /// ostream
        friend std::ostream &operator<<(std::ostream &os, MovableEntity const &d);

        void onHit(int damage) const;
    protected:
        int m_effectFrameCounter { 0 };
    };
}
#endif //FH_PROJEKT_MOVABLEENTITY_H
