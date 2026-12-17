#include "CrystalConfig.hpp"

namespace CrystalConfig {

    bool getBool(const std::string& key, bool fallback) {
        return Mod::get()->getSavedValue<bool>(
            key,
            fallback
        );
    }

    void setBool(const std::string& key, bool value) {
        Mod::get()->setSavedValue<bool>(
            key,
            value
        );
    }

    float getFloat(const std::string& key, float fallback) {
        return Mod::get()->getSavedValue<float>(
            key,
            fallback
        );
    }

    void setFloat(const std::string& key, float value) {
        Mod::get()->setSavedValue<float>(
            key,
            value
        );
    }
}
