
#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/utils/NodeIDs.hpp>

using namespace geode::prelude;

class $modify(ClickFixMenuLayer, MenuLayer) {

    static void onModify(auto& self) {
        self.setHookPriority(
            "MenuLayer::init",
            geode::node_ids::GEODE_ID_PRIORITY
        );
    }

    bool init() {
        if (!MenuLayer::init())
            return false;

        NodeIDs::provideFor(this);

        auto menu = static_cast<CCMenu*>(
            this->getChildByID("bottom-menu")
        );

        if (!menu) {
            log::error("ClickFix: bottom-menu nao encontrado!");
            return true;
        }

        auto sprite = ButtonSprite::create("CLICKFIX");

        auto button = CCMenuItemSpriteExtra::create(
            sprite,
            this,
            menu_selector(ClickFixMenuLayer::onClick)
        );

        button->setID("clickfix-button"_spr);

        menu->addChild(button);
        menu->updateLayout();

        log::info("ClickFix: botao criado!");

        return true;
    }

    void onClick(CCObject*) {
        FLAlertLayer::create(
            "ClickFix Mobile",
            "O botao esta funcionando!",
            "OK"
        )->show();
    }
};
