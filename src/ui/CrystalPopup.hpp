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
