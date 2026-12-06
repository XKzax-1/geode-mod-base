#include <Geode/Geode.hpp>

using namespace geode::prelude;

// Sự kiện tự động chạy một lần khi game vừa tải xong
$on_game(Loaded) {
    // 1. Lấy thông tin phiên bản game và Geode
    auto gdVersion = Loader::get()->getGameVersion();
    auto geodeVersion = Loader::get()->getVersion();

    // 2. Thống kê tình trạng toàn bộ mod đã cài
    int enabledCount = 0;
    int disabledCount = 0;
    int failedCount = 0;

    for (auto* mod : Loader::get()->getAllMods()) {
        if (mod->failedToLoad()) {
            failedCount++;
        } else if (mod->isEnabled()) {
            enabledCount++;
        } else {
            disabledCount++;
        }
    }

    // 3. Tạo dòng trạng thái mod với màu sắc trực quan
    std::string modStatus = (failedCount > 0)
        ? fmt::format("<cg>{} đang bật</c> | <cr>{} bị lỗi</c>", enabledCount, failedCount)
        : fmt::format("<cg>{} đang bật</c> | <cy>{} đang tắt</c>", enabledCount, disabledCount);

    // 4. Tạo nội dung thông báo hoàn chỉnh
    auto message = fmt::format(
        "Bạn đang chơi Geometry Dash phiên bản: <cg>{}</c>\n"
        "Phiên bản Geode hiện tại: <cy>{}</c>\n"
        "Tình trạng Mod: {}",
        gdVersion,
        geodeVersion,
        modStatus
    );

    // 5. Hiển thị bảng thông báo lên màn hình
    FLAlertLayer::create(
        "Version Info",
        message,
        "OK"
    )->show();
}
