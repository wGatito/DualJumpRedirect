#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>

using namespace geode::prelude;

class $modify(DualJumpRedirect, GJBaseGameLayer) {
    struct Fields {
        bool held[2] = {};
        bool sent[2] = {};
        bool redirect = false;
    };

    void routeJump(bool down, bool player1) {
        m_fields->sent[!player1] = down;
        GJBaseGameLayer::handleButton(
            down,
            static_cast<int>(PlayerButton::Jump),
            player1
        );
    }

    void syncMode() {
        auto& f = *m_fields.self();

        if (!m_levelSettings || !m_levelSettings->m_twoPlayerMode) {
            f = {};
            return;
        }

        bool redirect = Mod::get()->getSettingValue<bool>("enabled") && !m_gameState.m_isDualMode;

        if (f.redirect == redirect)
            return;

        f.redirect = redirect;

        bool p1 = f.held[0] || (redirect && f.held[1]);
        bool p2 = !redirect && f.held[1];

        if (f.sent[1] && !p2)
            routeJump(false, false);

        if (f.sent[0] != p1)
            routeJump(p1, true);

        if (!f.sent[1] && p2)
            routeJump(true, false);
    }

    void handleButton(bool down, int button, bool isPlayer1) {
        if (button != static_cast<int>(PlayerButton::Jump)
            || !m_levelSettings
            || !m_levelSettings->m_twoPlayerMode) {
            GJBaseGameLayer::handleButton(down, button, isPlayer1);
            return;
        }

        syncMode();

        m_fields->held[!isPlayer1] = down;

        routeJump(down, isPlayer1 || m_fields->redirect);
    }

    void update(float dt) {
        syncMode();
        GJBaseGameLayer::update(dt);
        syncMode();
    }
};
