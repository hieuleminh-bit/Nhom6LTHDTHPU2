struct LuotDatGia {
    int thuTu;
    std::string maNguoiMua;
    std::string tenNguoiMua;
    double soTien;
};

class PhienDauGia {
protected:
    std::string maPhien;
    TaiSan taiSan;
    std::unique_ptr<LuatGia> luatGia;
    std::vector<NguoiThamGia*> dsTheoDoi;
    std::vector<LuotDatGia> lichSuGia;

    bool daDong;
    double giaHienTai;
    NguoiThamGia* nguoiDanDau;
    int demThuTu;
