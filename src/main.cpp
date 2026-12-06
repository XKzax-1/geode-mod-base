#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

class $modify(MyMenuLayer, MenuLayer) {
    void onPlay(CCObject* sender) {
        FLAlertLayer::create("Xin chao!", "Day la du an doc lap cua toi!", "OK")->show();
    }
};
