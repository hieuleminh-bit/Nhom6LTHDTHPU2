class SanDauGia {
private:
    std::vector<std::unique_ptr<PhienDauGia>> dsPhien;
    std::vector<std::unique_ptr<NguoiThamGia>> dsNguoiMua;

public:
    SanDauGia() {
        dsNguoiMua.push_back(std::make_unique<NguoiMua>("NM01", "Nguyen Van An"));
        dsNguoiMua.push_back(std::make_unique<NguoiMuaVIP>("VIP01", "Tran Thi Binh", 2));
        dsNguoiMua.push_back(std::make_unique<NguoiMua>("NM02", "Le Hoang Cuong"));

        TaiSan ts1("TS01", "Dong ho co Thuy Sy", 5000000);
        dsPhien.push_back(PhienFactory::taoPhien(1, "P01", ts1, std::make_unique<LuatCoDinh>(200000)));
    }

    void themPhien(std::unique_ptr<PhienDauGia> p) {
        if (!p) throw std::invalid_argument("Phien dau gia null!");
        if (timPhien(p->getMaPhien()) != nullptr)
            throw std::runtime_error("Ma phien da ton tai!");
        dsPhien.push_back(std::move(p));
    }

    PhienDauGia* timPhien(const std::string& ma) const {
        for (const auto& p : dsPhien)
            if (p->getMaPhien() == ma) return p.get();
        return nullptr;
    }

    NguoiThamGia* timNguoiMua(const std::string& ma) const {
        for (const auto& nm : dsNguoiMua)
            if (nm->getMa() == ma) return nm.get();
        return nullptr;
    }

    void themNguoiMua(std::unique_ptr<NguoiThamGia> nm) {
        if (!nm) throw std::invalid_argument("Nguoi mua null!");
        if (timNguoiMua(nm->getMa()) != nullptr)
            throw std::runtime_error("Ma nguoi mua da ton tai!");
        dsNguoiMua.push_back(std::move(nm));
    }

    void hienThiDanhSachPhien() const {
        std::cout << "\n--- DANH SACH PHIEN DAU GIA ---\n";
        for (const auto& p : dsPhien) {
            std::cout << "- [" << p->getMaPhien() << "] " << p->getTaiSan().getTen()
                      << " | " << p->loaiPhien()
                      << " | Gia hien tai: " << std::fixed << std::setprecision(0) << p->getGiaHienTai()
                      << " | Trang thai: " << (p->isDaDong() ? "DA DONG" : "DANG MO") << "\n";
        }
    }

    void hienThiNguoiMua() const {
        std::cout << "\n--- DANH SACH NGUOI THAM GIA ---\n";
        for (const auto& nm : dsNguoiMua) {
            std::cout << "- [" << nm->getMa() << "] " << nm->getHoTen()
                      << " (" << nm->loaiThanhVien() << ")\n";
        }
    }
};
