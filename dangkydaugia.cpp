void chucNangDangKyTheoDoi(SanDauGia& san) {
    san.hienThiDanhSachPhien();
    san.hienThiNguoiMua();
    std::string maP = nhapChuoi("Nhap ma phien muon theo doi: ");
    PhienDauGia* p = san.timPhien(maP);
    if (!p) {
        std::cout << "[NGHIEP VU] Khong tim thay ma phien!\n";
        return;
    }
    std::string maNM = nhapChuoi("Nhap ma nguoi mua (hoac 'NEW' de tao moi): ");
    NguoiThamGia* nm = nullptr;
    if (maNM == "NEW") {
        std::string maMoi = nhapChuoi("Nhap ma nguoi mua moi: ");
        std::string tenMoi = nhapChuoi("Nhap ho ten: ");
        int loai = nhapSoNguyen("Loai tai khoan (1. Thuong, 2. VIP): ", 1, 2);
        try {
            if (loai == 1) san.themNguoiMua(std::make_unique<NguoiMua>(maMoi, tenMoi));
            else san.themNguoiMua(std::make_unique<NguoiMuaVIP>(maMoi, tenMoi, 1));
            nm = san.timNguoiMua(maMoi);
        } catch (const std::exception& e) {
            std::cout << "[NGHIEP VU] " << e.what() << "\n";
            return;
        }
    } else {
        nm = san.timNguoiMua(maNM);
    }

    if (!nm) {
        std::cout << "[NGHIEP VU] Khong tim thay nguoi mua!\n";
        return;
    }
    p->dangKyTheoDoi(nm);
    std::cout << "=> Da dang ky " << nm->getHoTen() << " theo doi phien " << p->getMaPhien() << ".\n";
}
void chucNangDatGia(SanDauGia& san) {
    san.hienThiDanhSachPhien();
    san.hienThiNguoiMua();
    std::string maP = nhapChuoi("Nhap ma phien: ");
    PhienDauGia* p = san.timPhien(maP);
    if (!p) {
        std::cout << "[NGHIEP VU] Khong tim thay phien!\n";
        return;
    }
    std::string maNM = nhapChuoi("Nhap ma nguoi mua: ");
    NguoiThamGia* nm = san.timNguoiMua(maNM);
    if (!nm) {
        std::cout << "[NGHIEP VU] Khong tim thay nguoi mua!\n";
        return;
    }
    double gia = nhapSoThuc("Nhap so tien dat gia (VND): ", 1000);
    try {
        p->datGia(nm, gia);
        std::cout << "=> Dat gia thanh cong!\n";
    } catch (const std::exception& e) {
        std::cout << "[NGHIEP VU] " << e.what() << "\n";
    }
}
