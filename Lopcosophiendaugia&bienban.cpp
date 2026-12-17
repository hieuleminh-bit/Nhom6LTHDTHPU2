struct LuotDatGia {
    int thuTu;
    std::string maNguoiMua;
    std::string tenNguoiMua;
    double soTien;
};

class PhienDauGia {
protected:
    std::string maPhien;
    TaiSan taiSan;
    std::unique_ptr<LuatGia> luatGia;
    std::vector<NguoiThamGia*> dsTheoDoi;
    std::vector<LuotDatGia> lichSuGia;

    bool daDong;
    double giaHienTai;
    NguoiThamGia* nguoiDanDau;
    int demThuTu;

    void ghiNhanLuot(NguoiThamGia* nm, double gia) {
        demThuTu++;
        lichSuGia.push_back({demThuTu, nm->getMa(), nm->getHoTen(), gia});
    }

public:
    PhienDauGia(std::string ma, TaiSan ts, std::unique_ptr<LuatGia> luat)
        : maPhien(std::move(ma)), taiSan(std::move(ts)), luatGia(std::move(luat)),
          daDong(false), giaHienTai(taiSan.getGiaKhoiDiem()), nguoiDanDau(nullptr), demThuTu(0) {}

    virtual ~PhienDauGia() = default;

    const std::string& getMaPhien() const { return maPhien; }
    const TaiSan& getTaiSan() const { return taiSan; }
    bool isDaDong() const { return daDong; }
    double getGiaHienTai() const { return giaHienTai; }
    NguoiThamGia* getNguoiDanDau() const { return nguoiDanDau; }

    // Đăng ký theo dõi tài sản (Observer)
    void dangKyTheoDoi(NguoiThamGia* nm) {
        if (std::find(dsTheoDoi.begin(), dsTheoDoi.end(), nm) == dsTheoDoi.end()) {
            dsTheoDoi.push_back(nm);
        }
    }

    // Gửi thông báo đồng loạt tới những người đang theo dõi
    void thongBaoTatCa(const std::string& noiDung) {
        for (auto* obs : dsTheoDoi) {
            obs->capNhat(maPhien, noiDung);
        }
    }

    // Các phương thức thuần ảo & ảo cho cây kế thừa ghi đè
    virtual std::string loaiPhien() const = 0;
    virtual void datGia(NguoiThamGia* nm, double giaMoi) = 0;
    virtual bool kiemTraKetThuc() const { return daDong; }

    virtual void dongPhien() {
        if (daDong) throw std::runtime_error("Phien nay da duoc dong truoc do!");
        daDong = true;
        thongBaoTatCa("Phien dau gia da DONG.");
    }

    virtual void xemDienBien() const {
        std::cout << "\n--- DIEN BIEN GIA PHIEN " << maPhien << " (" << loaiPhien() << ") ---\n";
        std::cout << "Tai san: " << taiSan.getTen() << " | Trang thai: "
                  << (daDong ? "DA DONG" : "DANG MO") << "\n";
        if (lichSuGia.empty()) {
            std::cout << "Chua co luot dat gia nao.\n";
            return;
        }
        for (const auto& l : lichSuGia) {
            std::cout << "  #" << l.thuTu << " | " << l.tenNguoiMua << " (" << l.maNguoiMua
                      << ") | Gia: " << std::fixed << std::setprecision(0) << l.soTien << " VND\n";
        }
    }

    virtual void inBienBan() const {
        std::cout << "\n================ BIEN BAN KET QUA DAU GIA ================\n";
        std::cout << "Ma phien   : " << maPhien << " (" << loaiPhien() << ")\n";
        std::cout << "Tai san    : " << taiSan.getTen() << " (Ma: " << taiSan.getMa() << ")\n";
        std::cout << "Trang thai : " << (daDong ? "DA KET THUC" : "DANG DIEN RA (Tam tinh)") << "\n";
        if (nguoiDanDau == nullptr) {
            std::cout << "Ket qua    : Khong co nguoi thang cuoc.\n";
        } else {
            double phiDichVu = giaHienTai * 0.02 * (1.0 - nguoiDanDau->uuDaiPhiSan());
            std::cout << "Nguoi thang: " << nguoiDanDau->getHoTen()
                      << " [" << nguoiDanDau->loaiThanhVien() << "]\n";
            std::cout << "Gia trung  : " << std::fixed << std::setprecision(0) << giaHienTai << " VND\n";
            std::cout << "Phi san    : " << phiDichVu << " VND\n";
            std::cout << "Tong thanh toan: " << (giaHienTai + phiDichVu) << " VND\n";
        }
        std::cout << "==========================================================\n";
    }
};
