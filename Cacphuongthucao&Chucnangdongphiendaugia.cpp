    // Các phương thức thuần ảo và ảo
    virtual std::string loaiPhien() const = 0;

    virtual void datGia(
        NguoiThamGia* nm,
        double giaMoi
    ) = 0;

    virtual bool kiemTraKetThuc() const {
        return daDong;
    }

    virtual void dongPhien() {
        if (daDong)
            throw std::runtime_error(
                "Phien nay da duoc dong truoc do!"
            );

        daDong = true;
        thongBaoTatCa("Phien dau gia da DONG.");
    }
