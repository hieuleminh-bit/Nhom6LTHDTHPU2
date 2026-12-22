} else {
            // Xử lý đồng giá: Người đặt trước giữ quyền dẫn đầu
            if (giaMoi == giaHienTai) {
                ghiNhanLuot(nm, giaMoi);
                throw std::runtime_error("Dong gia! Nguoi dat truoc van giu quyen dan dau.");
            }
            double toiThieu = giaHienTai + luatGia->buocGiaToiThieu(giaHienTai);
            if (giaMoi < toiThieu)
                throw std::runtime_error("Loi: Gia moi phai >= " + std::to_string(static_cast<long long>(toiThieu)));
        }
