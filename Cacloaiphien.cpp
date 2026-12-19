#ifndef CACLOAIPHIEN_H
#define CACLOAIPHIEN_H

#include "PhienDauGia.h"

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
            if (giaMoi == giaHienTai) {
                ghiNhanLuot(nm, giaMoi);
                throw std::runtime_error("Dong gia! Nguoi dat truoc van giu quyen dan dau.");
            }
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

        if (nguoiDanDau == nullptr || giaMoi > giaHienTai) {
            giaHienTai = giaMoi;
            nguoiDanDau = nm;
        }
        std::cout << "   -> Da ghi nhan phieu dat gia kin cua " << nm->getHoTen() << ".\n";
    }

    void xemDienBien() const override {
        if (!daDong) {
            std::cout << "\n[BAO MAT] Phien dau gia kin dang mo (" << lichSuGia.size()
                      << " phieu da nop). Chi tiet gia se cong bo sau khi dong phien!\n";
            return;
        }
        PhienDauGia::xemDienBien();
    }
};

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

#endif
