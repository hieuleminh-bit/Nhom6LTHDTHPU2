// [Nguyễn Ngọc Quang] Chiến lược 1: Bước giá cố định, không giới hạn trần
class LuatCoDinh : public LuatGia {
private:
    double buocGia;
public:
    explicit LuatCoDinh(double bg = 100000) : buocGia(bg) {}
    double buocGiaToiThieu(double) const override { return buocGia; }
    bool hopLeGioiHan(double giaMoi, double giaKhoiDiem) const override {
        return giaMoi >= giaKhoiDiem;
    }
    std::string tenLuat() const override {
        return "Buoc gia co dinh (" + std::to_string(static_cast<long long>(buocGia)) + " VND)";
    }
};

// [Nguyễn Ngọc Quang] Chiến lược 2: Bước giá theo phần trăm giá hiện tại, trần tối đa 10 lần giá khởi điểm
class LuatPhanTram : public LuatGia {
private:
    double tyLe;
public:
    explicit LuatPhanTram(double tl = 0.05) : tyLe(tl) {}
    double buocGiaToiThieu(double giaHienTai) const override {
        return giaHienTai * tyLe;
    }
    bool hopLeGioiHan(double giaMoi, double giaKhoiDiem) const override {
        return giaMoi >= giaKhoiDiem && giaMoi <= giaKhoiDiem * 10.0;
    }
    std::string tenLuat() const override {
        return "Buoc gia phan tram (" + std::to_string(static_cast<int>(tyLe * 100)) + "%, tran 10x)";
    }
};
