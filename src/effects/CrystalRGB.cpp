#include "CrystalRGB.hpp"
#include "../config/CrystalConfig.hpp"

namespace CrystalRGB {

    bool isEnabled() {
        return CrystalConfig::getBool("rgb", false);
    }

    void setEnabled(bool enabled) {
        CrystalConfig::setBool("rgb", enabled);
    }

    void remove(CCNode* node) {
        if (!node) return;

        node->stopActionByTag(9001);
        node->setColor({255, 255, 255});
    }

    void apply(CCNode* node) {
        if (!node || !isEnabled()) return;

        node->stopActionByTag(9001);

        auto sequence = CCSequence::create(
            CCTintTo::create(0.8f, 255, 50, 100),
            CCTintTo::create(0.8f, 100, 50, 255),
            CCTintTo::create(0.8f, 50, 220, 255),
            CCTintTo::create(0.8f, 50, 255, 130),
            CCTintTo::create(0.8f, 255, 220, 50),
            nullptr
        );

        auto repeat = CCRepeatForever::create(sequence);
        repeat->setTag(9001);

        node->runAction(repeat);
    }
}
