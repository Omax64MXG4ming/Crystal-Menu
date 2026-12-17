#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

#include "../CrystalMenu.hpp"

using namespace geode::prelude;

class $modify(CrystalMenuHook, MenuLayer) {

    bool init() {
        if (!MenuLayer::init()) {
            return false;
        }

        auto winSize =
            CCDirector::sharedDirector()->getWinSize();

        auto menu = CCMenu::create();
        menu->setPosition({0, 0});

        this->addChild(menu, 100);

        // Crystal floating button
        auto crystal = CCLabelBMFont::create(
            "◆",
            "bigFont.fnt"
        );

        crystal->setScale(0.85f);
        crystal->setColor({85, 205, 255});

        auto button = CCMenuItemSpriteExtra::create(
            crystal,
            this,
            menu_selector(CrystalMenuHook::onCrystal)
        );

        button->setPosition({
            winSize.width - 35.f,
            winSize.height - 45.f
        });

        button->setID("crystal-floating-button"_spr);

        menu->addChild(button);

        return true;
    }

    void onCrystal(CCObject*) {
        auto scene =
            CCDirector::sharedDirector()->getRunningScene();

        if (!scene) {
            return;
        }

        auto popup = CrystalMenuLayer::create();

        if (popup) {
            scene->addChild(popup, 9999);
        }
    }
};
