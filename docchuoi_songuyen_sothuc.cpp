std::string nhapChuoi(const std::string& prompt) {
    std::string s;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, s);
        if (!s.empty()) return s;
        std::cout << "Loi: Khong duoc de trong. Vui long nhap lai!\n";
    }
}
int nhapSoNguyen(const std::string& prompt, int minVal, int maxVal) {
    std::string line;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, line);
        if (line.empty()) {
            std::cout << "Loi: Du lieu rong. Nhap so tu " << minVal << " den " << maxVal << ".\n";
            continue;
        }
        try {
            size_t pos = 0;
            int val = std::stoi(line, &pos);
            if (pos != line.size() || val < minVal || val > maxVal) {
                std::cout << "Loi: Vui long nhap so nguyen hop le [" << minVal << ".." << maxVal << "].\n";
                continue;
            }
            return val;
        } catch (...) {
            std::cout << "Loi: Dinh dang khong phai so. Vui long nhap lai!\n";
        }
    }
}
double nhapSoThuc(const std::string& prompt, double minVal = 1.0) {
    std::string line;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, line);
        if (line.empty()) {
            std::cout << "Loi: Khong duoc de trong!\n";
            continue;
        }
        try {
            size_t pos = 0;
            double val = std::stod(line, &pos);
            if (pos != line.size() || val < minVal) {
                std::cout << "Loi: Gia tri phai >= " << minVal << ".\n";
                continue;
            }
            return val;
        } catch (...) {
            std::cout << "Loi: Vui long nhap so hop le!\n";
        }
    }
}
