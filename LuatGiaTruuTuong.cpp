// [Nguyễn Ngọc Quang] Strategy (Trừu tượng): Quy tắc bước giá tối thiểu và giới hạn giá
class LuatGia {
public:
    virtual ~LuatGia() = default;
    virtual double buocGiaToiThieu(double giaHienTai) const = 0;
    virtual bool hopLeGioiHan(double giaMoi, double giaKhoiDiem) const = 0;
    virtual std::string tenLuat() const = 0;
};
