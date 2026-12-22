class NguoiThamGia {
protected:
    std::string ma;
    std::string hoTen;

public:
    NguoiThamGia(std::string ma, std::string hoTen)
        : ma(std::move(ma)), hoTen(std::move(hoTen)) {}
    virtual ~NguoiThamGia() = default;

    const std::string& getMa() const { return ma; }
    const std::string& getHoTen() const { return hoTen; }
    virtual std::string loaiThanhVien() const = 0;
};

class NguoiMua : public NguoiThamGia {
public:
    using NguoiThamGia::NguoiThamGia;
    std::string loaiThanhVien() const override { return "Nguoi mua"; }
};

class NguoiMuaVIP : public NguoiThamGia {
private:
    int capVIP;

public:
    NguoiMuaVIP(std::string ma, std::string hoTen, int cap)
        : NguoiThamGia(std::move(ma), std::move(hoTen)), capVIP(cap) {}

    int getCapVIP() const { return capVIP; }
    std::string loaiThanhVien() const override {
        return "VIP cap " + std::to_string(capVIP);
    }
};t
