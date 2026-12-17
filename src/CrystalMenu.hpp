#pragma once

#include <Geode/Geode.hpp>
#include <Geode/binding/CCMenuItemSpriteExtra.hpp>
#include <Geode/binding/ButtonSprite.hpp>

using namespace geode::prelude;

class CrystalMenuLayer : public CCLayerColor {
protected:
    CCNode* m_panel = nullptr;
    bool m_open = true;

    bool m_noClip = false;
    bool m_speedhack = false;
    bool m_rgb = false;
    bool m_hitboxes = false;

    bool init() override;

    void onClose(CCObject*);
    void onToggleNoClip(CCObject*);
    void onToggleSpeedhack(CCObject*);
    void onToggleRGB(CCObject*);
    void onToggleHitboxes(CCObject*);

    void updateToggle(
        CCObject* sender,
        bool& value
    );

public:
    static CrystalMenuLayer* create();

    void showMenu();
    void hideMenu();
};
