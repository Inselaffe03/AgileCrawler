//
// Created by pat on 5/20/25.
//

#ifndef STATICENTITY_H
#define STATICENTITY_H
#include <string>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <box2d/box2d.h>
#include <SFML/Graphics/RenderWindow.hpp>
#include <cassert>
#include <iostream>
#include <SFML/Graphics/ConvexShape.hpp>
#include "../../Constants.h"

namespace Entity
{
    class StaticEntity {
        std::string texturePath;
        int textureTopPos, textureLeftPos, textureWidth, textureHeight;
        sf::Texture m_texture;
        sf::Sprite m_sprite;

        /// loads the stored configuration into the texture and sprite attribute
        void loadTextureAndSprite();
    public:
        b2BodyId m_bodyId;
        bool bm_isSpawned;

        b2Vec2 m_startPos { };

        /// ctor without setting the texture
        ///
        StaticEntity();

        /// ctor with setting the texture
        /// \param _texturePath path to the combined sprite
        /// \param _textureTopPos top pixel position of the sprite to render
        /// \param _textureLeftPos left pixel position of the sprite to render
        /// \param _textureWidth width of the sprite to render
        /// \param _textureHeight height of the sprite to render
        StaticEntity(std::string _texturePath, int _textureTopPos, int _textureLeftPos, int _textureWidth,
                      int _textureHeight);

        virtual ~StaticEntity();

        ///
        /// \param _texturePath path to the combined sprite
        /// \param _textureTopPos top pixel position of the sprite to render
        /// \param _textureLeftPos left pixel position of the sprite to render
        /// \param _textureWidth width of the sprite to render
        /// \param _textureHeight height of the sprite to render
        void setTexture(std::string _texturePath, int _textureTopPos, int _textureLeftPos, int _textureWidth,
                        int _textureHeight);

        /// Spawns the Entity in the world
        /// \param worldId the id to the physics world
        /// \param position the starting position of the entity
        /// \param scale scaling
        void Spawn(b2WorldId worldId, b2Vec2 position, float scale);

        /// destroys the object and its childs
        void Despawn();

        /// get position of the physics body
        /// \return position
        b2Vec2 getPosition() const;

        ///
        /// @return true if it is spawned
        bool isSpawned() const
        {
            return bm_isSpawned;
        }

        /// render the object to the window
        /// \param window the window, the object is drawn to
        void render(sf::RenderWindow &window);
    };
}

#endif //STATICENTITY_H
