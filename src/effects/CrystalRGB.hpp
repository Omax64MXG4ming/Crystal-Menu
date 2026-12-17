#pragma once

#include <Geode/Geode.hpp>

using namespace geode::prelude;

namespace CrystalRGB {
    void apply(CCNode* node);
    void remove(CCNode* node);
    bool isEnabled();
    void setEnabled(bool enabled);
}
