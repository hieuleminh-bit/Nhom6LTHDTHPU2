// [Nguyễn Ngọc Quang] Lớp con tầng 2: Người mua thông thường
class NguoiMua : public NguoiThamGia {
public:
    NguoiMua(std::string ma, std::string ten)
        : NguoiThamGia(std::move(ma), std::move(ten)) {}

    double uuDaiPhiSan() const override { return 0.0; }
    std::string loaiThanhVien() const override { return "Nguoi mua thuong"; }
};

// [Nguyễn Ngọc Quang] Lớp cháu tầng 3: Người mua VIP (được giảm 30% - 50% phí sàn)
class NguoiMuaVIP : public NguoiMua {
private:
    int hangVIP; // 1 hoặc 2
public:
    NguoiMuaVIP(std::string ma, std::string ten, int hang = 1)
        : NguoiMua(std::move(ma), std::move(ten)), hangVIP(hang) {}

    double uuDaiPhiSan() const override { return hangVIP == 2 ? 0.5 : 0.3; }
    std::string loaiThanhVien() const override {
        return "Nguoi mua VIP (Hang " + std::to_string(hangVIP) + ")";
    }
};
