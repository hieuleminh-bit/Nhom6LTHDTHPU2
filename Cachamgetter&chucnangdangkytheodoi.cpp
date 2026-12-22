    const std::string& getMaPhien() const {
        return maPhien;
    }

    const TaiSan& getTaiSan() const {
        return taiSan;
    }

    bool isDaDong() const {
        return daDong;
    }

    double getGiaHienTai() const {
        return giaHienTai;
    }

    NguoiThamGia* getNguoiDanDau() const {
        return nguoiDanDau;
    }

    // Đăng ký theo dõi tài sản
    void dangKyTheoDoi(NguoiThamGia* nm) {
        if (std::find(dsTheoDoi.begin(), dsTheoDoi.end(), nm)
            == dsTheoDoi.end()) {
            dsTheoDoi.push_back(nm);
        }
    }

    // Gửi thông báo đồng loạt
    void thongBaoTatCa(const std::string& noiDung) {
        for (auto* obs : dsTheoDoi) {
            obs->capNhat(maPhien, noiDung);
        }
    }
