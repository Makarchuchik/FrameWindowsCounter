
#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <cmath>
#include <string>

using namespace geode::prelude;

class $modify(FWCInput, GJBaseGameLayer) {
    void handleButton(bool down, int button, bool isPlayer1) {
if (!m_isEditor && button == 1) {
    log::info(
        "FWC: step={}, down={}, player1={}",
        m_gameState.m_currentProgress,
        down,
        isPlayer1
    );
}

if (down && button == 1 && !m_isEditor) {
    auto p = isPlayer1 ? m_player1 : m_player2;

    if (p && !p->m_isDead) {
        log::info(
            "FWC_STATE: step={}, x={}, y={}, vy={}, ground={}, flipped={}",
            m_gameState.m_currentProgress,
            p->getPositionX(),
            p->getPositionY(),
            p->m_yVelocity,
            p->m_isOnGround,
            p->m_isUpsideDown
        );
    }
}

        GJBaseGameLayer::handleButton(down, button, isPlayer1);

        if (!down || button != 1 || m_isEditor)
            return;

        auto player = isPlayer1 ? m_player1 : m_player2;

        if (!player || !m_objectLayer || player->m_isDead)
            return;

        static int frames = 0;
        frames = frames % 11 + 1;

        float r, g, b;

        if (frames <= 8) {
            float t = (frames - 1) / 7.f;
            r = 1.f - t;
            g = t;
            b = 0.f;
        } else {
            float t = (frames - 8) / 3.f;
            r = 0.f;
            g = 1.f;
            b = t;
        }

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
            ccc4f(r, g, b, 1)
        );

        auto label = CCLabelBMFont::create(
            std::to_string(frames).c_str(),
            "bigFont.fnt"
        );

        label->setScale(0.35f);
        label->setPosition(ccp(15.f, 0.f));
        label->setColor(ccc3(
            static_cast<GLubyte>(r * 255),
            static_cast<GLubyte>(g * 255),
            static_cast<GLubyte>(b * 255)
        ));

        marker->addChild(label);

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
