int main() {
    SanDauGia san;
    while (true) {
        std::cout << "\n HE THONG DAU GIA TRUC TUYEN \n"
                  << "1. Tao phien dau gia\n"
                  << "2. Dang ky theo doi tai san\n"
                  << "3. Dat gia\n"
                  << "4. Dong phien dau gia\n"
                  << "5. Xem dien bien gia\n"
                  << "6. Bien ban ket qua\n"
                  << "0. Thoat\n"
        int chon = nhapSoNguyen("Nhap lua chon cua ban: ", 0, 6);
        switch (chon) {
            case 0:
                std::cout << "Ket thuc chuong trinh!\n";
                return 0;
            case 1: chucNangTaoPhien(san); break;
            case 2: chucNangDangKyTheoDoi(san); break;
            case 3: chucNangDatGia(san); break;
            case 4: chucNangDongPhien(san); break;
            case 5: chucNangXemDienBien(san); break;
            case 6: chucNangBienBan(san); break;
        }
    }
}
