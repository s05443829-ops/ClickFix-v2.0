#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(ClickFixPlayLayer, PlayLayer) {
    void onEnter() {
        PlayLayer::onEnter();
        log::info("ClickFix Mobile ativo!");
    }
};
