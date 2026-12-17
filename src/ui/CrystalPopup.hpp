#pragma once

#include <Geode/Geode.hpp>

using namespace geode::prelude;

class CrystalPopup : public Popup<> {
protected:
    CCNode* m_content = nullptr;
    int m_currentPage = 0;

    bool setup() override;

    void onCategory(CCObject* sender);
    void showCategory(int page);

    void addToggle(
        const char* title,
        const char* key,
        float y
    );

public:
    static CrystalPopup* create();
};

#include <unordered_map>

std::unordered_map<int, std::string> m_toggleKeys;
int m_nextToggleId = 1;

void onToggle(CCObject* sender);

#include "../effects/CrystalRGB.hpp"

CCLabelBMFont* m_header = nullptr;
