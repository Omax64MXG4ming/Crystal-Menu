#include "CrystalButton.hpp"
#include "CrystalPopup.hpp"

bool CrystalButton::init() {
    if (!CCNode::init()) {
        return false;
    }

    auto winSize =
        CCDirector::sharedDirector()->getWinSize();

    auto menu = CCMenu::create();
    menu->setPosition({0, 0});

    auto crystal = CCLabelBMFont::create(
        "C",
        "bigFont.fnt"
    );

    crystal->setColor({85, 205, 255});
    crystal->setScale(0.85f);

    auto button = CCMenuItemSpriteExtra::create(
        crystal,
        this,
        menu_selector(CrystalButton::onOpen)
    );

    button->setID("crystal-open-button"_spr);

    button->setPosition({0, 0});
    menu->addChild(button);

    this->addChild(menu);

    this->setPosition({
        winSize.width - 35.f,
        winSize.height - 45.f
    });

    return true;
}

CrystalButton* CrystalButton::create() {
    auto ret = new CrystalButton();

    if (ret && ret->init()) {
        ret->autorelease();
        return ret;
    }

    CC_SAFE_DELETE(ret);
    return nullptr;
}

void CrystalButton::onOpen(CCObject*) {
    auto popup = CrystalPopup::create();

    if (popup) {
        popup->show();
    }
}
