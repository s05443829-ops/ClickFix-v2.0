
#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

class $modify(ClickFixMenu, MenuLayer) {

    bool init() {
        if (!MenuLayer::init())
            return false;

        auto size = CCDirector::sharedDirector()->getWinSize();

        auto menu = CCMenu::create();
        menu->setPosition({0, 0});

        // Estado do ClickFix
        auto state = CCLabelBMFont::create(
            "",
            "bigFont.fnt"
        );

        state->setID("clickfix-state");
        state->setScale(0.45f);
        state->setPosition({size.width - 100, size.height - 35});
        this->addChild(state, 101);

        updateState();

        // Botão de ativar/desativar
        addButton("CLICKFIX", 0,
            size.width - 100, size.height - 65, menu);

        // Texto dos ticks
        auto ticks = CCLabelBMFont::create(
            "",
            "bigFont.fnt"
        );

        ticks->setID("clickfix-ticks");
        ticks->setScale(0.55f);
        ticks->setPosition({size.width - 100, size.height - 100});
        this->addChild(ticks, 101);

        updateTicks();

        // Ajustes de ticks
        addButton("-1", -1, size.width - 180,
            size.height - 135, menu);
        addButton("+1", 1, size.width - 20,
            size.height - 135, menu);

        addButton("-5", -5, size.width - 180,
            size.height - 175, menu);
        addButton("+5", 5, size.width - 20,
            size.height - 175, menu);

        addButton("-10", -10, size.width - 180,
            size.height - 215, menu);
        addButton("+10", 10, size.width - 20,
            size.height - 215, menu);

        this->addChild(menu, 100);

        return true;
    }

    void addButton(
        const char* text,
        int amount,
        float x,
        float y,
        CCMenu* menu
    ) {
        auto sprite = ButtonSprite::create(text);

        auto button = CCMenuItemSpriteExtra::create(
            sprite,
            this,
            menu_selector(ClickFixMenu::onButton)
        );

        button->setTag(amount);
        button->setScale(0.65f);
        button->setPosition({x, y});

        menu->addChild(button);
    }

    void onButton(CCObject* sender) {
        auto button =
            static_cast<CCMenuItemSpriteExtra*>(sender);

        int amount = button->getTag();

        if (amount == 0) {
            bool enabled =
                Mod::get()->getSettingValue<bool>(
                    "clickfix-enabled"
                );

            Mod::get()->setSettingValue<bool>(
                "clickfix-enabled", !enabled
            );

            updateState();
            return;
        }

        int64_t ticks =
            Mod::get()->getSettingValue<int64_t>(
                "frame-ticks"
            );

        ticks += amount;

        if (ticks < 1) ticks = 1;
        if (ticks > 1000) ticks = 1000;

        Mod::get()->setSettingValue<int64_t>(
            "frame-ticks", ticks
        );

        updateTicks();
    }

    void updateState() {
        bool enabled =
            Mod::get()->getSettingValue<bool>(
                "clickfix-enabled"
            );

        auto label = this->getChildByID("clickfix-state");

        if (label) {
            static_cast<CCLabelBMFont*>(label)->setString(
                enabled ? "CLICKFIX: ON" : "CLICKFIX: OFF"
            );
        }
    }

    void updateTicks() {
        int64_t ticks =
            Mod::get()->getSettingValue<int64_t>(
                "frame-ticks"
            );

        auto label = this->getChildByID("clickfix-ticks");

        if (label) {
            static_cast<CCLabelBMFont*>(label)->setString(
                fmt::format("{} TICKS", ticks).c_str()
            );
        }
    }
};
