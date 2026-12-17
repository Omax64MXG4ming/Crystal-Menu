#pragma once

#include <Geode/Geode.hpp>

using namespace geode::prelude;

class CrystalButton : public CCNode {
protected:
    bool init();

    void onOpen(CCObject*);

public:
    static CrystalButton* create();
};
