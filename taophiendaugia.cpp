void chucNangTaoPhien(SanDauGia& san) {
    try {
        std::string maP = nhapChuoi("Nhap ma phien (vd: P02): ");
        std::string maTS = nhapChuoi("Nhap ma tai san: ");
        std::string tenTS = nhapChuoi("Nhap ten tai san: ");
        double giaKD = nhapSoThuc("Nhap gia khoi diem (VND): ", 1000);

        std::cout << "Chon loai phien:\n1. Dau gia tang dan\n2. Dau gia niem yet\n3. Dau gia kin\n4. Dau gia ha gia\n";
        int loai = nhapSoNguyen("Lua chon (1-4): ", 1, 4);

        double giaPhu = 0.0;
        if (loai == 2 || loai == 3) giaPhu = nhapSoThuc("Nhap gia mua ngay (VND): ", giaKD);
        if (loai == 4) giaPhu = nhapSoThuc("Nhap gia san toi thieu (VND): ", 1000);

        std::cout << "Chon luat buoc gia:\n1. Buoc gia co dinh\n2. Buoc gia phan tram (5%)\n";
        int chonLuat = nhapSoNguyen("Lua chon (1-2): ", 1, 2);

        std::unique_ptr<LuatGia> luat;
        if (chonLuat == 1) {
            double bg = nhapSoThuc("Nhap buoc gia toi thieu (VND): ", 1000);
            luat = std::make_unique<LuatCoDinh>(bg);
        } else {
            luat = std::make_unique<LuatPhanTram>(0.05);
        }

        san.themPhien(PhienFactory::taoPhien(loai, maP, TaiSan(maTS, tenTS, giaKD), std::move(luat), giaPhu));
        std::cout << "=> Tao phien dau gia thanh cong!\n";
    } catch (const std::exception& e) {
        std::cout << "[NGHIEP VU] " << e.what() << "\n";
    }
}
