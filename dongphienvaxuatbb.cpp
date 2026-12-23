void chucNangDongPhien(SanDauGia& san) {
    san.hienThiDanhSachPhien();
    std::string maP = nhapChuoi("Nhap ma phien muon dong: ");
    PhienDauGia* p = san.timPhien(maP);
    if (!p) {
        std::cout << "[NGHIEP VU] Khong tim thay phien!\n";
        return;
    }
    try {
        p->dongPhien();
        std::cout << "=> Da dong phien thanh cong!\n";
    } catch (const std::exception& e) {
        std::cout << "[NGHIEP VU] " << e.what() << "\n";
    }
}

void chucNangXemDienBien(SanDauGia& san) {
    san.hienThiDanhSachPhien();
    std::string maP = nhapChuoi("Nhap ma phien can xem dien bien: ");
    PhienDauGia* p = san.timPhien(maP);
    if (!p) {
        std::cout << "[NGHIEP VU] Khong tim thay phien!\n";
        return;
    }
    p->xemDienBien();
}

void chucNangBienBan(SanDauGia& san) {
    san.hienThiDanhSachPhien();
    std::string maP = nhapChuoi("Nhap ma phien can xuat bien ban: ");
    PhienDauGia* p = san.timPhien(maP);
    if (!p) {
        std::cout << "[NGHIEP VU] Khong tim thay phien!\n";
        return;
    }
    p->inBienBan();
}
