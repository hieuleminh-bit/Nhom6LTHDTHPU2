void xemDienBien() const override {
        if (!daDong) {
            std::cout << "\n[BAO MAT] Phien dau gia kin dang mo (" << lichSuGia.size()
                      << " phieu da nop). Chi tiet gia se cong bo sau khi dong phien!\n";
            return;
        }
        PhienDauGia::xemDienBien();
    }
