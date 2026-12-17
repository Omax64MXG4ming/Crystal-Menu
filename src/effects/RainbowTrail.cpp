#include "RainbowTrail.hpp"

namespace RainbowTrail {

    constexpr int ACTION_TAG = 9002;

    void remove(CCNode* node) {
        if (!node) return;

        node->stopActionByTag(ACTION_TAG);
        node->setColor({255, 255, 255});
    }

    void apply(CCNode* node) {
        if (!node) return;

        node->stopActionByTag(ACTION_TAG);

        auto sequence = CCSequence::create(
            CCTintTo::create(0.35f, 255, 0, 0),
            CCTintTo::create(0.35f, 255, 150, 0),
            CCTintTo::create(0.35f, 255, 255, 0),
            CCTintTo::create(0.35f, 0, 255, 0),
            CCTintTo::create(0.35f, 0, 150, 255),
            CCTintTo::create(0.35f, 100, 0, 255),
            nullptr
        );

        auto repeat = CCRepeatForever::create(sequence);

        repeat->setTag(ACTION_TAG);

        node->runAction(repeat);
    }
}
