#pragma once

#include <Geode/Geode.hpp>

using namespace geode::prelude;

class CrystalPopup : public Popup<> {
protected:
    bool setup() override;

    void onClose(CCObject*);
    void onToggle(CCObject* sender);

    void addToggle(
        const char* title,
        const char* key,
        float y
    );

public:
    static CrystalPopup* create();
};
