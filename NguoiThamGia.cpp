// [Nguyễn Ngọc Quang] Observer (Trừu tượng): Người tham gia theo dõi và đặt giá
class NguoiThamGia {
protected:
    std::string maND;
    std::string hoTen;
    std::vector<std::string> hopThuThongBao;

public:
    NguoiThamGia(std::string ma, std::string ten)
        : maND(std::move(ma)), hoTen(std::move(ten)) {}
    virtual ~NguoiThamGia() = default;

    const std::string& getMa() const { return maND; }
    const std::string& getHoTen() const { return hoTen; }

    // Phương thức nhận thông báo tự động từ PhienDauGia (Subject)
    virtual void capNhat(const std::string& maPhien, const std::string& thongDiep) {
        std::string tb = "[Phien " + maPhien + "] " + thongDiep;
        hopThuThongBao.push_back(tb);
        std::cout << "   -> Thong bao toi " << loaiThanhVien() << " " << hoTen
                  << " (" << maND << "): " << thongDiep << "\n";
    }

    virtual double uuDaiPhiSan() const = 0;
    virtual std::string loaiThanhVien() const = 0;
};
