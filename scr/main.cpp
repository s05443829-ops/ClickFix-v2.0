
#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp>

using namespace geode::prelude;

class $modify(ClickFixPlayerObject, PlayerObject) {
    bool pushButton(PlayerButton button) {
        bool result = PlayerObject::pushButton(button);

        static int clicks = 0;
        clicks++;

        if (clicks % 50 == 0) {
            log::info("ClickFix: {} pressionamentos detectados", clicks);
        }

        return result;
    }

    bool releaseButton(PlayerButton button) {
        bool result = PlayerObject::releaseButton(button);

        static int releases = 0;
        releases++;

        if (releases % 50 == 0) {
            log::info("ClickFix: {} solturas detectadas", releases);
        }

        return result;
    }
};
