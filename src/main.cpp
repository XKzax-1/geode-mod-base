#include <Geode/Geode.hpp>

using namespace geode::prelude;

// Sự kiện này tự động chạy ngay khi game vừa load xong màn hình khởi đầu
$on_game(Loaded) {
    // Lấy phiên bản Geometry Dash và phiên bản Geode hiện tại
    auto gdVersion = Loader::get()->getGameVersion();
    auto geodeVersion = Loader::get()->getVersion().toVString();

    // Tạo nội dung thông báo
    auto message = fmt::format(
        "Bạn đang chơi Geometry Dash phiên bản: <cg>{}</c>\nPhiên bản Geode hiện tại: <cy>{}</c>",
        gdVersion,
        geodeVersion
    );

    // Hiển thị bảng thông báo (Popup) lên màn hình
    FLAlertLayer::create(
        "Thông Tin Phiên Bản",
        message,
        "OK"
    )->show();
}
