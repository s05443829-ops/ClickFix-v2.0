
#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/PlayerObject.hpp>

using namespace geode::prelude;

class $modify(ClickFixMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init())
            return false;

        auto size = CCDirector::sharedDirector()->getWinSize();

        auto menu = CCMenu::create();
        menu->setPosition({0, 0});

        // Botão principal
        auto toggle = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("TOGGLE"),
            this,
            menu_selector(ClickFixMenuLayer::onToggle)
        );

        toggle->setPosition({size.width - 90, size.height - 45});
        menu->addChild(toggle);

        // Estado ON/OFF
        bool enabled =
            Mod::get()->getSettingValue<bool>("clickfix-enabled");

        auto state = CCLabelBMFont::create(
            enabled ? "CLICKFIX: ON" : "CLICKFIX: OFF",
            "bigFont.fnt"
        );

        state->setID("clickfix-state");
        state->setScale(0.45f);
        state->setPosition({size.width - 90, size.height - 75});
        this->addChild(state);

        // Valor atual
        updateTicksLabel();

        // Botões de ajuste
        auto addButton = [&](const char* name, int amount,
                             float x, float y) {
            auto button = CCMenuItemSpriteExtra::create(
                ButtonSprite::create(name),
                this,
                menu_selector(ClickFixMenuLayer::onTickChange)
            );

            button->setTag(amount);
            button->setScale(0.65f);
            button->setPosition({x, y});
            menu->addChild(button);
        };

        float center = size.width / 2;

        addButton("-1", -1, center - 100, 65);
        addButton("-5", -5, center, 65);
        addButton("-10", -10, center + 100, 65);

        addButton("+1", 1, center - 100, 25);
        addButton("+5", 5, center, 25);
        addButton("+10", 10, center + 100, 25);

        this->addChild(menu, 100);

        return true;
    }

    void updateTicksLabel() {
        auto ticks =
            Mod::get()->getSettingValue<int64_t>("frame-ticks");

        auto oldLabel = this->getChildByID("clickfix-ticks");

        if (oldLabel)
            oldLabel->removeFromParent();

        auto label = CCLabelBMFont::create(
            fmt::format("{} TICKS", ticks).c_str(),
            "bigFont.fnt"
        );

        label->setID("clickfix-ticks");
        label->setScale(0.65f);

        auto size = CCDirector::sharedDirector()->getWinSize();

        label->setPosition({size.width / 2, 100});

        this->addChild(label, 101);
    }

    void onToggle(CCObject*) {
        bool enabled =
            !Mod::get()->getSettingValue<bool>("clickfix-enabled");

        Mod::get()->setSettingValue<bool>(
            "clickfix-enabled", enabled
        );

        auto state = this->getChildByID("clickfix-state");

        if (state) {
            static_cast<CCLabelBMFont*>(state)->setString(
                enabled ? "CLICKFIX: ON" : "CLICKFIX: OFF"
            );
        }
    }

    void onTickChange(CCObject* sender) {
        auto button = static_cast<CCMenuItemSpriteExtra*>(sender);

        int64_t ticks =
            Mod::get()->getSettingValue<int64_t>("frame-ticks");

        ticks += button->getTag();

        if (ticks < 1)
            ticks = 1;

        if (ticks > 1000)
            ticks = 1000;

        Mod::get()->setSettingValue<int64_t>(
            "frame-ticks", ticks
        );

        updateTicksLabel();
    }
};

// Monitoramento de cliques
class $modify(ClickFixPlayerObject, PlayerObject) {
    bool pushButton(PlayerButton button) {
        return PlayerObject::pushButton(button);
    }

    bool releaseButton(PlayerButton button) {
        return PlayerObject::releaseButton(button);
    }
};
