class LuatGia {
public:
    virtual ~LuatGia() = default;
    virtual double buocGiaToiThieu(double giaHienTai) const = 0;
    virtual bool hopLeGioiHan(double giaMoi, double giaKhoiDiem) const = 0;
    virtual std::string tenLuat() const = 0;
};

class LuatCoDinh : public LuatGia {
private:
    double buocGia;

public:
    explicit LuatCoDinh(double buoc) : buocGia(buoc) {}

    double buocGiaToiThieu(double) const override { return buocGia; }
    bool hopLeGioiHan(double giaMoi, double giaKhoiDiem) const override {
        return giaMoi >= giaKhoiDiem;
    }
    std::string tenLuat() const override { return "Luat co dinh"; }
};
