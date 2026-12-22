// [Lê Phú Sự] Nhánh 2 (Tầng 2): Đấu giá hạ giá (người đầu tiên chấp nhận mức giá sẽ thắng)
class DauGiaHaGia : public PhienDauGia {
private:
    double giaSan;
public:
    DauGiaHaGia(std::string ma, TaiSan ts, std::unique_ptr<LuatGia> luat, double san)
        : PhienDauGia(std::move(ma), std::move(ts), std::move(luat)), giaSan(san) {}

    std::string loaiPhien() const override { return "Dau gia ha gia (Nguoc)"; }

    void datGia(NguoiThamGia* nm, double giaMoi) override {
        if (daDong) throw std::runtime_error("Loi: Phien da dong!");
        if (giaMoi < giaHienTai)
            throw std::runtime_error("Loi: Trong dau gia ha gia, ban phai chap nhan muc gia >= "
                                     + std::to_string(static_cast<long long>(giaHienTai)));

        nguoiDanDau = nm;
        ghiNhanLuot(nm, giaHienTai);
        dangKyTheoDoi(nm);
        thongBaoTatCa(nm->getHoTen() + " da chot mua o muc " + std::to_string(static_cast<long long>(giaHienTai)) + " VND!");
        daDong = true;
    }
};
