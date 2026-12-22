// [Lê Phú Sự] Tầng 3: Đấu giá niêm yết (kế thừa DauGiaTang, có giá mua ngay)
class DauGiaNiemYet : public DauGiaTang {
protected:
    double giaMuaNgay;
public:
    DauGiaNiemYet(std::string ma, TaiSan ts, std::unique_ptr<LuatGia> luat, double muaNgay)
        : DauGiaTang(std::move(ma), std::move(ts), std::move(luat)), giaMuaNgay(muaNgay) {}

    std::string loaiPhien() const override {
        return "Dau gia niem yet (Mua ngay: " + std::to_string(static_cast<long long>(giaMuaNgay)) + ")";
    }

    void datGia(NguoiThamGia* nm, double giaMoi) override {
        if (daDong) throw std::runtime_error("Loi: Phien da dong, khong the dat gia!");
        if (giaMoi >= giaMuaNgay) {
            giaHienTai = giaMuaNgay;
            nguoiDanDau = nm;
            ghiNhanLuot(nm, giaMuaNgay);
            dangKyTheoDoi(nm);
            thongBaoTatCa(nm->getHoTen() + " da chot GIA MUA NGAY (" + std::to_string(static_cast<long long>(giaMuaNgay)) + " VND)!");
            daDong = true;
            return;
        }
        DauGiaTang::datGia(nm, giaMoi);
    }
};
