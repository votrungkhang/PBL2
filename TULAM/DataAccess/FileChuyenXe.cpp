#include "FileChuyenXe.h"

#include <fstream>
#include <iostream>
#include <set>
#include <stdexcept>
#include <vector>

namespace {
std::vector<std::string> tachDong(const std::string& dong) {
    std::vector<std::string> truong;
    std::size_t batDau = 0;

    while (true) {
        const std::size_t viTri = dong.find('|', batDau);
        truong.push_back(dong.substr(
            batDau,
            viTri == std::string::npos ? std::string::npos : viTri - batDau));
        if (viTri == std::string::npos) {
            break;
        }
        batDau = viTri + 1;
    }

    if (truong.size() != 7 && truong.size() != 8) {
        throw std::runtime_error("Sai so truong du lieu chuyen xe");
    }
    return truong;
}

bool coKyTuPhanCach(const std::string& giaTri) {
    return giaTri.find_first_of("|\r\n") != std::string::npos;
}

bool maBuuKienHopLeTrongFile(const std::string& maBuuKien) {
    return maBuuKien.find_first_of("|,\r\n") == std::string::npos;
}
}

FILECHUYENXE::FILECHUYENXE(const std::string& nameFile)
    : IFILECHUYENXE(nameFile) {}

bool FILECHUYENXE::save(
    ICHUYENXEREPOSITORY& chuyenXeRepository) {
    const std::vector<const CHUYENXE*> danhSach =
        chuyenXeRepository.getAll();
    std::set<std::pair<std::string, std::string>> cacKhoa;

    for (const CHUYENXE* chuyenXe : danhSach) {
        if (chuyenXe == nullptr
            || chuyenXe->GetMaTaiXe().empty()
            || chuyenXe->GetMaPhuongTien().empty()
            || coKyTuPhanCach(chuyenXe->GetNgayVanChuyen())
            || coKyTuPhanCach(chuyenXe->GetDiaChiXuatPhat())
            || coKyTuPhanCach(chuyenXe->GetDiaChiDen())
            || coKyTuPhanCach(chuyenXe->GetMaTaiXe())
            || coKyTuPhanCach(chuyenXe->GetMaPhuongTien())
            || coKyTuPhanCach(chuyenXe->GetTrangThai())
            || coKyTuPhanCach(chuyenXe->GetMaChuyen())
            || !cacKhoa.insert({
                   chuyenXe->GetMaTaiXe(),
                   chuyenXe->GetMaPhuongTien()
               }).second) {
            return false;
        }

        for (const BUUKIEN* buuKien : chuyenXe->GetDsBuuKien()) {
            if (buuKien == nullptr
                || !maBuuKienHopLeTrongFile(buuKien->GetMaBuuKien())) {
                return false;
            }
        }
    }

    std::ofstream file(nameFile);
    if (!file.is_open()) {
        return false;
    }

    for (const CHUYENXE* chuyenXe : danhSach) {
        file << chuyenXe->GetNgayVanChuyen() << '|'
             << chuyenXe->GetDiaChiXuatPhat() << '|'
             << chuyenXe->GetDiaChiDen() << '|'
             << chuyenXe->GetMaTaiXe() << '|'
             << chuyenXe->GetMaPhuongTien() << '|'
             << chuyenXe->GetTrangThai() << '|'
             << chuyenXe->GetMaChuyen() << '|';

        const std::vector<const BUUKIEN*>& danhSachBuuKien =
            chuyenXe->GetDsBuuKien();
        for (std::size_t i = 0; i < danhSachBuuKien.size(); ++i) {
            if (i > 0) {
                file << ',';
            }
            file << danhSachBuuKien[i]->GetMaBuuKien();
        }
        file << '\n';
    }

    file.close();
    return !file.fail();
}

bool FILECHUYENXE::read(
    ICHUYENXEREPOSITORY& chuyenXeRepository,
    IBUUKIENREPOSITORY& buuKienRepository) {
    std::ifstream file(nameFile);
    if (!file.is_open()) {
        return false;
    }

    std::string dong;
    try {
        while (std::getline(file, dong)) {
            if (dong.empty()) {
                continue;
            }

            const std::vector<std::string> truong = tachDong(dong);
            const bool coMaChuyen = truong.size() == 8;
            if (truong[3].empty() || truong[4].empty()) {
                throw std::runtime_error(
                    "Ma tai xe va ma phuong tien khong duoc de trong");
            }
            if (chuyenXeRepository.contains(truong[3], truong[4])) {
                throw std::runtime_error(
                    "Chuyen xe bi trung khoa: " + truong[3] + ", " + truong[4]);
            }

            std::vector<const BUUKIEN*> danhSachBuuKien;
            const std::string& cacMaBuuKien =
                truong[coMaChuyen ? 7 : 6];
            std::size_t batDau = 0;
            while (batDau < cacMaBuuKien.size()) {
                const std::size_t viTri = cacMaBuuKien.find(',', batDau);
                const std::string maBuuKien =
                    cacMaBuuKien.substr(
                        batDau,
                        viTri == std::string::npos
                            ? std::string::npos
                            : viTri - batDau);
                if (maBuuKien.empty()) {
                    throw std::runtime_error(
                        "Ma buu kien trong chuyen xe khong hop le");
                }

                const BUUKIEN* buuKien =
                    buuKienRepository.findByMaBuuKien(maBuuKien);
                if (buuKien == nullptr) {
                    throw std::runtime_error(
                        "Khong tim thay buu kien: " + maBuuKien);
                }
                danhSachBuuKien.push_back(buuKien);

                if (viTri == std::string::npos) {
                    break;
                }
                batDau = viTri + 1;
                if (batDau == cacMaBuuKien.size()) {
                    throw std::runtime_error(
                        "Ma buu kien trong chuyen xe khong hop le");
                }
            }

            std::unique_ptr<CHUYENXE> chuyenXe =
                std::make_unique<CHUYENXE>(
                    truong[0],
                    truong[1],
                    truong[2],
                    truong[3],
                    truong[4],
                    truong[5],
                    coMaChuyen ? truong[6] : "");
            chuyenXe->SetDsBuuKien(danhSachBuuKien);

            if (!chuyenXeRepository.add(std::move(chuyenXe))) {
                return false;
            }
        }

        if (file.bad()) {
            return false;
        }
        return true;
    } catch (const std::exception& loi) {
        std::cerr << "Loi doc file chuyen xe: "
                  << loi.what() << '\n';
        return false;
    }
}
