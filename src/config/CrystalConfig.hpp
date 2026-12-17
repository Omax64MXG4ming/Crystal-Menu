#pragma once

#include <Geode/Geode.hpp>

using namespace geode::prelude;

namespace CrystalConfig {
    bool getBool(const std::string& key, bool fallback = false);
    void setBool(const std::string& key, bool value);

    float getFloat(const std::string& key, float fallback = 1.f);
    void setFloat(const std::string& key, float value);
}
