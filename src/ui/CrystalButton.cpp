#include "CrystalButton.hpp"
#include "CrystalPopup.hpp"

CCNode* CrystalButton::create(CCNode* parent) {
    if (!parent) return nullptr;

    auto winSize =
        CCDirector::sharedDirector()->getWinSize();

    auto menu = CCMenu::create();
    menu->setPosition({0, 0});

    auto crystal = CCLabelBMFont::create(
        "C",
        "bigFont.fnt"
    );

    crystal->setScale(0.9f);
    crystal->setColor({85, 205, 255});

    auto button = CCMenuItemSpriteExtra::create(
        crystal,
        parent,
        nullptr
    );

    // Use a selector through a dedicated menu item
    button->setTarget(
        nullptr,
        nullptr
    );

    menu->setPosition({
        winSize.width - 35.f,
        winSize.height - 45.f
    });

    parent->addChild(menu, 100);

    return menu;
}
