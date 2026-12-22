class PhienDauGia {
protected:
    std::string maPhien;
    TaiSan taiSan;
    std::unique_ptr<LuatGia> luatGia;
    double giaHienTai;
    bool daDong = false;

public:
    PhienDauGia(std::string ma, TaiSan ts, std::unique_ptr<LuatGia> luat)
        : maPhien(std::move(ma)),
          taiSan(std::move(ts)),
          luatGia(std::move(luat)),
          giaHienTai(taiSan.getGiaKhoiDiem()) {}

    virtual ~PhienDauGia() = default;

    const std::string& getMaPhien() const { return maPhien; }
    const TaiSan& getTaiSan() const { return taiSan; }
    double getGiaHienTai() const { return giaHienTai; }
    bool isDaDong() const { return daDong; }

    void dongPhien() { daDong = true; }
    virtual std::string loaiPhien() const = 0;

    virtual bool datGia(const NguoiThamGia& nguoiMua, double giaMoi) {
        if (daDong) return false;
        double toiThieu = giaHienTai + luatGia->buocGiaToiThieu(giaHienTai);
        if (giaMoi < toiThieu || !luatGia->hopLeGioiHan(giaMoi, taiSan.getGiaKhoiDiem())) {
            return false;
        }
        (void)nguoiMua;
        giaHienTai = giaMoi;
        return true;
    }
};

class PhienDauGiaThuong : public PhienDauGia {
public:
    using PhienDauGia::PhienDauGia;
    std::string loaiPhien() const override { return "Phien thuong"; }
};

class PhienFactory {
public:
    static std::unique_ptr<PhienDauGia> taoPhien(
        int loai,
        const std::string& maPhien,
        const TaiSan& ts,
        std::unique_ptr<LuatGia> luat
    ) {
        switch (loai) {
            case 1:
                return std::make_unique<PhienDauGiaThuong>(maPhien, ts, std::move(luat));
            default:
                throw std::invalid_argument("Loai phien khong hop le!");
        }
    }
};
