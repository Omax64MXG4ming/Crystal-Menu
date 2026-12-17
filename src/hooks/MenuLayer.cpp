#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

#include "../ui/CrystalButton.hpp"

using namespace geode::prelude;

class $modify(CrystalMenuMainLayer, MenuLayer) {

    bool init() {
        if (!MenuLayer::init()) {
            return false;
        }

        auto button = CrystalButton::create();

        if (button) {
            button->setID("crystal-menu-button"_spr);
            this->addChild(button, 100);
        }

        return true;
    }
};
