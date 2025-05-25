//
// Created by pat on 5/20/25.
//

#ifndef EXPERIENCE_H
#define EXPERIENCE_H
#include "../StaticEntity.h"
#include "../../movableEntities/Player.h"
#include "FadingText.h"

namespace Entity
{
    class Experience : public StaticEntity
    {
    public:
        Experience(int amount, std::string texturePath, int textureTopPos, int textureLeftPos, int textureWidth,
                   int textureHeigth)
            : m_xpAmount(amount), StaticEntity(texturePath, textureTopPos, textureLeftPos, textureWidth, textureHeigth)
        {
        };

        ~Experience() = default;

        int getExp() const;

    private:
        int m_xpAmount { 0 };
    };
}

#endif //EXPERIENCE_H
