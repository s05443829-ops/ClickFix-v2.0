
#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

class $modify(ClickFixMenu, MenuLayer) {
    bool init() {
        if (!MenuLayer::init())
            return false;

        log::info("ClickFix: MenuLayer carregado!");

        auto menu = this->getChildByID("bottom-menu");

        if (!menu) {
            log::error("ClickFix: bottom-menu nao encontrado!");
            return true;
        }

        auto sprite = ButtonSprite::create("CLICKFIX");

        auto button = CCMenuItemSpriteExtra::create(
            sprite,
            this,
            menu_selector(ClickFixMenu::onClick)
        );

        menu->addChild(button);
        menu->updateLayout();

        return true;
    }

    void onClick(CCObject*) {
        FLAlertLayer::create(
            "ClickFix Mobile",
            "O menu esta funcionando!",
            "OK"
        )->show();
    }
};
