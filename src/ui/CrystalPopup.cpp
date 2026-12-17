#include "CrystalPopup.hpp"
#include "../config/CrystalConfig.hpp"

#include <Geode/binding/CCMenuItemToggler.hpp>
#include <Geode/binding/ButtonSprite.hpp>

bool CrystalPopup::setup() {
    this->setTitle("Crystal Menu");

    auto size = m_mainLayer->getContentSize();

    auto subtitle = CCLabelBMFont::create(
        "CRYSTAL MOD MENU",
        "goldFont.fnt"
    );

    subtitle->setScale(0.45f);
    subtitle->setColor({85, 205, 255});
    subtitle->setPosition({
        size.width / 2,
        size.height - 35
    });

    m_mainLayer->addChild(subtitle);

    addToggle("RGB Effects", "rgb", 115.f);
    addToggle("Hitbox Display", "hitboxes", 80.f);

    auto footer = CCLabelBMFont::create(
        "CRYSTAL MENU V1.0.0",
        "bigFont.fnt"
    );

    footer->setScale(0.3f);
    footer->setOpacity(150);
    footer->setPosition({
        size.width / 2,
        22.f
    });

    m_mainLayer->addChild(footer);

    return true;
}

CrystalPopup* CrystalPopup::create() {
    auto ret = new CrystalPopup();

    if (ret && ret->init(280.f, 190.f, "GJ_square01.png")) {
        ret->autorelease();
        return ret;
    }

    CC_SAFE_DELETE(ret);
    return nullptr;
}

void CrystalPopup::addToggle(
    const char* title,
    const char* key,
    float y
) {
    auto menu = CCMenu::create();
    menu->setPosition({0, 0});

    m_mainLayer->addChild(menu);

    auto label = CCLabelBMFont::create(
        title,
        "bigFont.fnt"
    );

    label->setScale(0.45f);
    label->setAnchorPoint({0.f, 0.5f});
    label->setPosition({25.f, y});

    m_mainLayer->addChild(label);

    auto off = CCSprite::createWithSpriteFrameName(
        "GJ_checkOff_001.png"
    );

    auto on = CCSprite::createWithSpriteFrameName(
        "GJ_checkOn_001.png"
    );

    if (!off || !on) return;

    auto toggle = CCMenuItemToggler::create(
        off,
        on,
        this,
        menu_selector(CrystalPopup::onToggle)
    );

    toggle->setTag(
        key[0] == 'r' ? 1 : 2
    );

    toggle->setPosition({235.f, y});

    toggle->toggle(
        CrystalConfig::getBool(key, false)
    );

    menu->addChild(toggle);
}

void CrystalPopup::onToggle(CCObject* sender) {
    auto toggle = static_cast<CCMenuItemToggler*>(sender);

    const bool enabled = toggle->isToggled();

    if (toggle->getTag() == 1) {
        CrystalConfig::setBool("rgb", enabled);
    }
    else if (toggle->getTag() == 2) {
        CrystalConfig::setBool("hitboxes", enabled);
    }

    log::info(
        "Crystal Menu: {}",
        enabled ? "ON" : "OFF"
    );
}

void CrystalPopup::onClose(CCObject*) {
    this->onClose(nullptr);
}
