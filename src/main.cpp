#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

// Hàm tạo và hiển thị bảng thông số
void showVersionPopup() {
    auto gdVersion = Loader::get()->getGameVersion();
    auto geodeVersion = Loader::get()->getVersion();

    int enabledCount = 0;
    int disabledCount = 0;
    int failedCount = 0;

    for (auto* mod : Loader::get()->getAllMods()) {
        if (mod->failedToLoad()) {
            failedCount++;
        }
        else if (mod->isLoaded()) {
            enabledCount++;
        }
        else {
            disabledCount++;
        }
    }

    std::string modStatus;
    if (failedCount > 0) {
        modStatus = fmt::format("<cg>{} đang bật</c> | <cr>{} bị lỗi</c>", enabledCount, failedCount);
    } else {
        modStatus = fmt::format("<cg>{} đang bật</c> | <cy>{} đang tắt</c>", enabledCount, disabledCount);
    }

    auto message = fmt::format(
        "Bạn đang chơi Geometry Dash phiên bản: <cg>{}</c>\n"
        "Phiên bản Geode hiện tại: <cy>{}</c>\n"
        "Tình trạng Mod: {}",
        gdVersion,
        geodeVersion,
        modStatus
    );

    FLAlertLayer::create("Version Info", message, "OK")->show();
}

// Thêm nút hình chữ "i" vào màn hình chính (MenuLayer)
class $modify(MyMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) {
            return false;
        }

        // Tạo nút hình chữ "i" tròn màu xanh đặc trưng của game
        auto sprite = CCSprite::createWithSpriteFrameName("GJ_infoBtn_001.png");
        sprite->setScale(0.85f); // Thu nhỏ nhẹ cho vừa vặn với hàng nút dưới cùng
        
        auto myButton = CCMenuItemSpriteExtra::create(
            sprite,
            this,
            menu_selector(MyMenuLayer::onVersionButton)
        );
        myButton->setID("version-info-button"_spr);

        // Gắn nút vào thanh menu dưới cùng (bottom-menu)
        if (auto menu = this->getChildByID("bottom-menu")) {
            myButton->setZOrder(100); // Ép nút luôn nằm ở vị trí cuối cùng bên phải
            menu->addChild(myButton);
            menu->updateLayout();
        }

        return true;
    }

    void onVersionButton(CCObject*) {
        showVersionPopup();
    }
};
