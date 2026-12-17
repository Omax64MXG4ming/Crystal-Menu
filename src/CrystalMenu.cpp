#include "CrystalMenu.hpp"

bool CrystalMenuLayer::init() {
    if (!CCLayerColor::initWithColor(
        {0, 0, 0, 120}
    )) {
        return false;
    }

    auto winSize = CCDirector::sharedDirector()
        ->getWinSize();

    this->setContentSize(winSize);

    // Main panel
    m_panel = CCLayerColor::create(
        {15, 25, 48, 245},
        270.f,
        220.f
    );

    m_panel->setPosition({
        (winSize.width - 270.f) / 2.f,
        (winSize.height - 220.f) / 2.f
    });

    this->addChild(m_panel);

    // Header
    auto title = CCLabelBMFont::create(
        "CRYSTAL MENU",
        "bigFont.fnt"
    );

    title->setScale(0.65f);
    title->setColor({85, 205, 255});
    title->setPosition({135.f, 195.f});

    m_panel->addChild(title);

    auto subtitle = CCLabelBMFont::create(
        "GEODE MOD MENU",
        "goldFont.fnt"
    );

    subtitle->setScale(0.35f);
    subtitle->setPosition({135.f, 176.f});

    m_panel->addChild(subtitle);

    // Buttons
    auto menu = CCMenu::create();
    menu->setPosition({0, 0});

    m_panel->addChild(menu);

    auto closeSprite = ButtonSprite::create(
        "X",
        "goldFont.fnt",
        "GJ_button_04.png",
        0.65f
    );

    auto closeButton = CCMenuItemSpriteExtra::create(
        closeSprite,
        this,
        menu_selector(CrystalMenuLayer::onClose)
    );

    closeButton->setPosition({250.f, 200.f});
    menu->addChild(closeButton);

    // Category
    auto player = CCLabelBMFont::create(
        "PLAYER",
        "bigFont.fnt"
    );

    player->setScale(0.48f);
    player->setColor({85, 205, 255});
    player->setPosition({135.f, 151.f});

    m_panel->addChild(player);

    // No Clip
    auto noClipLabel = CCLabelBMFont::create(
        "No Clip (Practice)",
        "bigFont.fnt"
    );

    noClipLabel->setScale(0.40f);
    noClipLabel->setAnchorPoint({0.f, 0.5f});
    noClipLabel->setPosition({20.f, 122.f});

    m_panel->addChild(noClipLabel);

    auto off = CCSprite::createWithSpriteFrameName(
        "GJ_checkOff_001.png"
    );

    auto on = CCSprite::createWithSpriteFrameName(
        "GJ_checkOn_001.png"
    );

    if (off && on) {
        auto toggle = CCMenuItemToggler::create(
            off,
            on,
            this,
            menu_selector(
                CrystalMenuLayer::onToggleNoClip
            )
        );

        toggle->setPosition({235.f, 122.f});
        menu->addChild(toggle);
    }

    // Speedhack
    auto speedLabel = CCLabelBMFont::create(
        "Speedhack",
        "bigFont.fnt"
    );

    speedLabel->setScale(0.40f);
    speedLabel->setAnchorPoint({0.f, 0.5f});
    speedLabel->setPosition({20.f, 91.f});

    m_panel->addChild(speedLabel);

    if (auto spriteOff = CCSprite::createWithSpriteFrameName(
        "GJ_checkOff_001.png"
    )) {
        if (auto spriteOn = CCSprite::createWithSpriteFrameName(
            "GJ_checkOn_001.png"
        )) {
            auto toggle = CCMenuItemToggler::create(
                spriteOff,
                spriteOn,
                this,
                menu_selector(
                    CrystalMenuLayer::onToggleSpeedhack
                )
            );

            toggle->setPosition({235.f, 91.f});
            menu->addChild(toggle);
        }
    }

    // Visuals
    auto visuals = CCLabelBMFont::create(
        "VISUALS",
        "bigFont.fnt"
    );

    visuals->setScale(0.48f);
    visuals->setColor({85, 205, 255});
    visuals->setPosition({135.f, 62.f});

    m_panel->addChild(visuals);

    // RGB
    auto rgbLabel = CCLabelBMFont::create(
        "RGB Effects",
        "bigFont.fnt"
    );

    rgbLabel->setScale(0.40f);
    rgbLabel->setAnchorPoint({0.f, 0.5f});
    rgbLabel->setPosition({20.f, 35.f});

    m_panel->addChild(rgbLabel);

    auto rgbOff = CCSprite::createWithSpriteFrameName(
        "GJ_checkOff_001.png"
    );

    auto rgbOn = CCSprite::createWithSpriteFrameName(
        "GJ_checkOn_001.png"
    );

    if (rgbOff && rgbOn) {
        auto toggle = CCMenuItemToggler::create(
            rgbOff,
            rgbOn,
            this,
            menu_selector(
                CrystalMenuLayer::onToggleRGB
            )
        );

        toggle->setPosition({235.f, 35.f});
        menu->addChild(toggle);
    }

    return true;
}

CrystalMenuLayer* CrystalMenuLayer::create() {
    auto ret = new CrystalMenuLayer();

    if (ret && ret->init()) {
        ret->autorelease();
        return ret;
    }

    CC_SAFE_DELETE(ret);
    return nullptr;
}

void CrystalMenuLayer::onClose(CCObject*) {
    hideMenu();
}

void CrystalMenuLayer::showMenu() {
    m_open = true;
    this->setVisible(true);
}

void CrystalMenuLayer::hideMenu() {
    m_open = false;
    this->removeFromParentAndCleanup(true);
}

void CrystalMenuLayer::updateToggle(
    CCObject* sender,
    bool& value
) {
    value = !value;

    log::info(
        "Crystal Menu setting: {}",
        value ? "ON" : "OFF"
    );
}

void CrystalMenuLayer::onToggleNoClip(CCObject* sender) {
    updateToggle(sender, m_noClip);
}

void CrystalMenuLayer::onToggleSpeedhack(CCObject* sender) {
    updateToggle(sender, m_speedhack);
}

void CrystalMenuLayer::onToggleRGB(CCObject* sender) {
    updateToggle(sender, m_rgb);
}

void CrystalMenuLayer::onToggleHitboxes(CCObject* sender) {
    updateToggle(sender, m_hitboxes);
}
