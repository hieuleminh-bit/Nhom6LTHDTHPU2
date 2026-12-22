// [Lê Phú Sự] Tầng 4: Đấu giá kín (kế thừa DauGiaNiemYet, giấu giá cho tới khi đóng phiên)
class DauGiaKin : public DauGiaNiemYet {
public:
    DauGiaKin(std::string ma, TaiSan ts, std::unique_ptr<LuatGia> luat, double muaNgay)
        : DauGiaNiemYet(std::move(ma), std::move(ts), std::move(luat), muaNgay) {}

    std::string loaiPhien() const override { return "Dau gia kin (Bo phieu)"; }

    void datGia(NguoiThamGia* nm, double giaMoi) override {
        if (daDong) throw std::runtime_error("Loi: Phien da dong, khong the bo phieu!");
        if (giaMoi < taiSan.getGiaKhoiDiem())
            throw std::runtime_error("Loi: Gia bo phieu phai >= gia khoi diem!");

        ghiNhanLuot(nm, giaMoi);
        dangKyTheoDoi(nm);

        // Đồng giá: chỉ cập nhật nếu cao hơn hẳn (giaMoi > giaHienTai), ai đặt trước thắng
        if (nguoiDanDau == nullptr || giaMoi > giaHienTai) {
            giaHienTai = giaMoi;
            nguoiDanDau = nm;
        }
        std::cout << "   -> Da ghi nhan phieu dat gia kin cua " << nm->getHoTen() << "\n";
    }
};
