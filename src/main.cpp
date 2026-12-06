#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <fmt/ranges.h>

using namespace geode::prelude;

void showVersionPopup() {
    auto gdVersion = Loader::get()->getGameVersion();
    auto geodeVersion = Loader::get()->getVersion().toVString();

    int enabledCount = 0;
    int disabledCount = 0;
    std::vector<std::string> failedMods;

    for (auto* mod : Loader::get()->getAllMods()) {
        if (mod->failedToLoad()) {
            failedMods.push_back(mod->getName());
        } else if (mod->isLoaded()) {
            enabledCount++;
        } else {
            disabledCount++;
        }
    }

    std::string modStatus;
    if (!failedMods.empty()) {
        modStatus = fmt::format(
            "<cg>{} đang bật</c> | <cy>{} đang tắt</c>\n<cr>Lỗi ({}): {}</c>",
            enabledCount, disabledCount, failedMods.size(), fmt::join(failedMods, ", ")
        );
    } else {
        modStatus = fmt::format(
            "<cg>{} đang bật</c> | <cy>{} đang tắt</c>",
            enabledCount, disabledCount
        );
    }

    auto message = fmt::format(
        "Nền tảng: <cb>{}</c>\n"
        "Geometry Dash: <cg>{}</c>\n"
        "Geode: <cy>{}</c>\n"
        "Tình trạng Mod: {}",
        GEODE_PLATFORM_NAME,
        gdVersion,
        geodeVersion,
        modStatus
    );

    auto plainText = fmt::format(
        "Platform: {}\nGD: {}\nGeode: {}\nMods: {} enabled, {} disabled, {} failed",
        GEODE_PLATFORM_NAME, gdVersion, geodeVersion, enabledCount, disabledCount, failedMods.size()
    );

    geode::createQuickPopup(
        "System Info",
        message,
        "Đóng", "Sao chép",
        [plainText](auto, bool btn2) {
            if (btn2) {
                clipboard::write(plainText);
                Notification::create("Đã sao chép thông số!", NotificationIcon::Success)->show();
            }
        }
    );
}

class $modify(MyMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) {
            return false;
        }

        auto sprite = CircleButtonSprite::createWithSpriteFrameName(
            "GJ_infoIcon_001.png",
            1.0f,
            CircleBaseColor::Green,
            CircleBaseSize::MediumAlt
        );

        auto myButton = CCMenuItemSpriteExtra::create(
            sprite,
            this,
            menu_selector(MyMenuLayer::onVersionButton)
        );
        myButton->setID("version-info-button"_spr);

        if (auto menu = this->getChildByID("bottom-menu")) {
            myButton->setZOrder(100);
            menu->addChild(myButton);
            menu->updateLayout();
        }

        return true;
    }

    void onVersionButton(CCObject*) {
        showVersionPopup();
    }
};
