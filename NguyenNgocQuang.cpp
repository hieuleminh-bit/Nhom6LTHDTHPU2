[Nguyễn Ngọc Quang] Strategy (Trừu tượng): Quy tắc bước giá tối thiểu và giới hạn giá
class LuatGia {
public:
    virtual ~LuatGia() = default;
    virtual double buocGiaToiThieu(double giaHienTai) const = 0;
    virtual bool hopLeGioiHan(double giaMoi, double giaKhoiDiem) const = 0;
    virtual std::string tenLuat() const = 0;
};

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

PHẦN 2: NGƯỜI THAM GIA ĐẤU GIÁ (OBSERVER PATTERN)
// Phụ trách: Nguyễn Ngọc Quang
// ============================================================================

// [Nguyễn Ngọc Quang] Observer (Trừu tượng): Người tham gia theo dõi và đặt giá
class NguoiThamGia {
protected:
    std::string maND;
    std::string hoTen;
    std::vector<std::string> hopThuThongBao;

public:
    NguoiThamGia(std::string ma, std::string ten)
        : maND(std::move(ma)), hoTen(std::move(ten)) {}
    virtual ~NguoiThamGia() = default;

    const std::string& getMa() const { return maND; }
    const std::string& getHoTen() const { return hoTen; }

    // Phương thức nhận thông báo tự động từ PhienDauGia (Subject)
    virtual void capNhat(const std::string& maPhien, const std::string& thongDiep) {
        std::string tb = "[Phien " + maPhien + "] " + thongDiep;
        hopThuThongBao.push_back(tb);
        std::cout << "   -> Thong bao toi " << loaiThanhVien() << " " << hoTen
                  << " (" << maND << "): " << thongDiep << "\n";
    }

    virtual double uuDaiPhiSan() const = 0; // Tỷ lệ giảm phí dịch vụ sàn khi thắng cuộc
    virtual std::string loaiThanhVien() const = 0;
};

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

[Nguyễn Ngọc Quang] Factory Pattern: Khởi tạo phiên đấu giá động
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
