// ============================================================================
// PHẦN 4: CÂY KẾ THỪA 4 LOẠI PHIÊN ĐẤU GIÁ
// Phụ trách: Lê Phú Sự
// ============================================================================

// [Lê Phú Sự] Nhánh 1 (Tầng 2): Đấu giá tăng dần
class DauGiaTang : public PhienDauGia {
public:
    DauGiaTang(std::string ma, TaiSan ts, std::unique_ptr<LuatGia> luat)
        : PhienDauGia(std::move(ma), std::move(ts), std::move(luat)) {}

    std::string loaiPhien() const override { return "Dau gia tang dan"; }

    void datGia(NguoiThamGia* nm, double giaMoi) override {
        if (daDong) throw std::runtime_error("Loi: Phien da dong, khong the dat gia!");
        if (!luatGia->hopLeGioiHan(giaMoi, taiSan.getGiaKhoiDiem()))
            throw std::runtime_error("Loi: Gia dat vuot ngoai gioi han cho phep cua luat gia!");

        if (nguoiDanDau == nullptr) {
            if (giaMoi < giaHienTai)
                throw std::runtime_error("Loi: Gia dat dau tien phai >= gia khoi diem!");
        } else {
            double toiThieu = giaHienTai + luatGia->buocGiaToiThieu(giaHienTai);
            if (giaMoi < toiThieu)
                throw std::runtime_error("Loi: Gia moi phai >= " + std::to_string(static_cast<long long>(toiThieu)));
        }

        giaHienTai = giaMoi;
        nguoiDanDau = nm;
        ghiNhanLuot(nm, giaMoi);
        dangKyTheoDoi(nm);
        thongBaoTatCa(nm->getHoTen() + " vua tra gia moi: " + std::to_string(static_cast<long long>(giaMoi)) + " VND.");
    }
};
