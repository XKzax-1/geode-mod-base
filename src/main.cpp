#include <Geode/Geode.hpp>

using namespace geode::prelude;

$on_game(Loaded) {
    auto gdVersion = Loader::get()->getGameVersion();
    auto geodeVersion = Loader::get()->getVersion();

    int enabledCount = 0;
    int disabledCount = 0;
    int failedCount = 0;

    for (auto* mod : Loader::get()->getAllMods()) {
        if (mod->failedToLoad()) {
            failedCount++;
        }
        else if (mod->isEnabled()) {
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
