#include "CrystalPopup.hpp"
#include "../config/CrystalConfig.hpp"

#include <Geode/binding/CCMenuItemToggler.hpp>
#include <Geode/binding/CCMenuItemSpriteExtra.hpp>
#include <Geode/binding/ButtonSprite.hpp>

bool CrystalPopup::setup() {
    this->setTitle("Crystal Menu");

    auto size = m_mainLayer->getContentSize();

    m_header = CCLabelBMFont::create(
    "CRYSTAL MENU",
    "bigFont.fnt"
);

m_header->setScale(0.45f);
m_header->setColor({85, 205, 255});
m_header->setPosition({
    size.width / 2,
    size.height - 28.f
});

m_mainLayer->addChild(m_header);

if (CrystalRGB::isEnabled()) {
    CrystalRGB::apply(m_header);
}

    // Content container
    m_content = CCNode::create();
    m_content->setPosition({0, 0});

    m_mainLayer->addChild(m_content);

    // Category menu
    auto categories = CCMenu::create();
    categories->setPosition({
        size.width / 2,
        size.height - 62.f
    });

    m_mainLayer->addChild(categories);

    const char* names[] = {
        "PLAYER",
        "GAME",
        "VISUAL",
        "SETTINGS"
    };

    for (int i = 0; i < 4; i++) {
        auto sprite = ButtonSprite::create(
            names[i],
            65,
            true,
            "goldFont.fnt",
            "GJ_button_04.png",
            25.f,
            0.45f
        );

        auto item = CCMenuItemSpriteExtra::create(
            sprite,
            this,
            menu_selector(CrystalPopup::onCategory)
        );

        item->setTag(i);
        item->setPosition({
            -92.f + (i * 61.f),
            0.f
        });

        categories->addChild(item);
    }

    showCategory(0);

    return true;
}

CrystalPopup* CrystalPopup::create() {
    auto ret = new CrystalPopup();

    if (ret && ret->init(
        300.f,
        205.f,
        "GJ_square01.png"
    )) {
        ret->autorelease();
        return ret;
    }

    CC_SAFE_DELETE(ret);
    return nullptr;
}

void CrystalPopup::onCategory(CCObject* sender) {
    auto item = static_cast<CCMenuItemSpriteExtra*>(sender);

    showCategory(item->getTag());
}

void CrystalPopup::showCategory(int page) {
    m_currentPage = page;

    m_content->removeAllChildrenWithCleanup(true);

    switch (page) {
        case 0:
            addToggle("Practice No Clip", "noclip", 95.f);
            addToggle("Freeze Player", "freeze", 65.f);
            break;

        case 1:
            addToggle("Auto Practice", "auto-practice", 95.f);
            addToggle("Instant Respawn", "instant-respawn", 65.f);
            break;

        case 2:
            addToggle("RGB Effects", "rgb", 95.f);
            addToggle("Hitbox Display", "hitboxes", 65.f);
            addToggle("Rainbow Trail", "rainbow-trail", 35.f);
            break;

        case 3: {
            auto label = CCLabelBMFont::create(
                "CRYSTAL MENU V1.0.0",
                "goldFont.fnt"
            );

            label->setScale(0.45f);
            label->setPosition({150.f, 75.f});

            m_content->addChild(label);
            break;
        }
    }
}

void CrystalPopup::addToggle(
    const char* title,
    const char* key,
    float y
) {
    auto label = CCLabelBMFont::create(
        title,
        "bigFont.fnt"
    );

    label->setScale(0.42f);
    label->setAnchorPoint({0.f, 0.5f});
    label->setPosition({25.f, y});

    m_content->addChild(label);

    auto off = CCSprite::createWithSpriteFrameName(
        "GJ_checkOff_001.png"
    );

    auto on = CCSprite::createWithSpriteFrameName(
        "GJ_checkOn_001.png"
    );

    if (!off || !on) return;

    auto menu = CCMenu::create();
    menu->setPosition({0, 0});

    m_content->addChild(menu);

    auto toggle = CCMenuItemToggler::create(
        off,
        on,
        this,
        menu_selector(CrystalPopup::onToggle)
    );

    toggle->setTag(id);
m_toggleKeys[id] = key;
    );

    toggle->toggle(
        CrystalConfig::getBool(key, false)
    );

    menu->addChild(toggle);

    toggle->setPosition({260.f, y});
}

void CrystalPopup::onToggle(CCObject* sender) {
    auto toggle =
        static_cast<CCMenuItemToggler*>(sender);

    auto it = m_toggleKeys.find(toggle->getTag());

    if (it == m_toggleKeys.end()) {
        return;
    }

    const auto& key = it->second;
    const bool enabled = toggle->isToggled();

    CrystalConfig::setBool(key, enabled);

    if (key == "rgb" && m_header) {
        if (enabled) {
            CrystalRGB::apply(m_header);
        }
        else {
            CrystalRGB::remove(m_header);
        }
    }
}
