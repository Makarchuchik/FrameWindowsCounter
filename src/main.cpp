
#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(FWCInput, GJBaseGameLayer) {
    void handleButton(bool down, int button, bool isPlayer1) {
        GJBaseGameLayer::handleButton(down, button, isPlayer1);

        if (!down || button != 1 || m_isEditor)
            return;

        auto player = isPlayer1 ? m_player1 : m_player2;

        if (!player || !m_objectLayer || player->m_isDead)
            return;

        auto marker = CCDrawNode::create();

        CCPoint points[32];

        for (int i = 0; i < 32; i++) {
            float angle = i * 6.2831853f / 32.f;
            points[i] = ccp(
                cosf(angle) * 8.f,
                sinf(angle) * 8.f
            );
        }

        marker->drawPolygon(
            points,
            32,
            ccc4f(0, 0, 0, 0),
            1.5f,
            ccc4f(0, 1, 0, 1)
        );

        marker->setPosition(player->getPosition());
        marker->setTag(927401);
        m_objectLayer->addChild(marker, 999);
    }
};

class $modify(FWCReset, PlayLayer) {
    void resetLevel() {
        if (m_objectLayer) {
            while (auto marker =
                m_objectLayer->getChildByTag(927401)) {
                marker->removeFromParent();
            }
        }

        PlayLayer::resetLevel();
    }
};


