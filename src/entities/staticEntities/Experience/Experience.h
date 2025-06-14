//
// Created by pat on 5/20/25.
//

#ifndef EXPERIENCE_H
#define EXPERIENCE_H
#include "../StaticEntity.h"
#include "../../movableEntities/Player/Player.h"
#include "FadingText.h"

namespace Entity
{
    class Experience : public StaticEntity
    {
    public:
        Experience() = delete;

        Experience(int amount)
            : m_xpAmount { amount },
              StaticEntity("../../assets/experience_points.png", 0, 0, 52, 52)
        {
        };

        ~Experience() = default;

        ///
        /// @return the m_xpAmount
        int getExp() const;

    private:
        int m_xpAmount;
    };
}

#endif //EXPERIENCE_H
