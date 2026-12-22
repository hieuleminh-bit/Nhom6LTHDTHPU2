class TaiSan {
private:
    std::string maTS;
    std::string tenTS;
    double giaKhoiDiem;

public:
    TaiSan(std::string ma, std::string ten, double gia)
        : maTS(std::move(ma)), tenTS(std::move(ten)), giaKhoiDiem(gia) {}

    const std::string& getMa() const { return maTS; }
    const std::string& getTen() const { return tenTS; }
    double getGiaKhoiDiem() const { return giaKhoiDiem; }
};
