    virtual void xemDienBien() const {
        std::cout << "\n--- DIEN BIEN GIA PHIEN "
                  << maPhien << " (" << loaiPhien() << ") ---\n";

        std::cout << "Tai san: " << taiSan.getTen()
                  << " | Trang thai: "
                  << (daDong ? "DA DONG" : "DANG MO") << "\n";

        if (lichSuGia.empty()) {
            std::cout << "Chua co luot dat gia nao.\n";
            return;
        }

        for (const auto& l : lichSuGia) {
            std::cout << "  #" << l.thuTu
                      << " | " << l.tenNguoiMua
                      << " (" << l.maNguoiMua << ")"
                      << " | Gia: "
                      << std::fixed << std::setprecision(0)
                      << l.soTien << " VND\n";
        }
    }

    virtual void inBienBan() const {
        std::cout << "\n================ BIEN BAN KET QUA DAU GIA ================\n";

        std::cout << "Ma phien   : " << maPhien
                  << " (" << loaiPhien() << ")\n";

        std::cout << "Tai san    : " << taiSan.getTen()
                  << " (Ma: " << taiSan.getMa() << ")\n";

        std::cout << "Trang thai : "
                  << (daDong ? "DA KET THUC" : "DANG DIEN RA (Tam tinh)")
                  << "\n";

        if (nguoiDanDau == nullptr) {
            std::cout << "Ket qua    : Khong co nguoi thang cuoc.\n";
        } else {
            double phiDichVu = giaHienTai * 0.02
                * (1.0 - nguoiDanDau->uuDaiPhiSan());

            std::cout << "Nguoi thang: "
                      << nguoiDanDau->getHoTen()
                      << " [" << nguoiDanDau->loaiThanhVien() << "]\n";

            std::cout << "Gia trung  : "
                      << std::fixed << std::setprecision(0)
                      << giaHienTai << " VND\n";

            std::cout << "Phi san    : " << phiDichVu << " VND\n";

            std::cout << "Tong thanh toan: "
                      << (giaHienTai + phiDichVu) << " VND\n";
        }

        std::cout << "==========================================================\n";
    }
};
