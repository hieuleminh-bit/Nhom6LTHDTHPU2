    void ghiNhanLuot(NguoiThamGia* nm, double gia) {
        demThuTu++;
        lichSuGia.push_back({
            demThuTu,
            nm->getMa(),
            nm->getHoTen(),
            gia
        });
    }

public:
    PhienDauGia(std::string ma, TaiSan ts, std::unique_ptr<LuatGia> luat)
        : maPhien(std::move(ma)),
          taiSan(std::move(ts)),
          luatGia(std::move(luat)),
          daDong(false),
          giaHienTai(taiSan.getGiaKhoiDiem()),
          nguoiDanDau(nullptr),
          demThuTu(0) {}

    virtual ~PhienDauGia() = default;
