// [Nguyễn Ngọc Quang] Factory Pattern: Khởi tạo phiên đấu giá động
class PhienFactory {
public:
    static std::unique_ptr<PhienDauGia> taoPhien(
        int loai, const std::string& maPhien, const TaiSan& ts,
        std::unique_ptr<LuatGia> luat, double giaPhu = 0.0) {
        switch (loai) {
            case 1: return std::make_unique<DauGiaTang>(maPhien, ts, std::move(luat));
            case 2: return std::make_unique<DauGiaNiemYet>(maPhien, ts, std::move(luat), giaPhu);
            case 3: return std::make_unique<DauGiaKin>(maPhien, ts, std::move(luat), giaPhu);
            case 4: return std::make_unique<DauGiaHaGia>(maPhien, ts, std::move(luat), giaPhu);
            default: throw std::invalid_argument("Loai phien khong hop le!");
        }
    }
};
