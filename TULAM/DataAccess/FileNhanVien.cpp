#include "FileNhanVien.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <fstream>
#include <iostream>
#include <set>
#include <stdexcept>
#include <utility>
#include <vector>

namespace {
constexpr int SO_VONG_LAP_TOI_THIEU = 10000;
constexpr int SO_VONG_LAP_TOI_DA = 2000000;

std::vector<std::string> tachDong(const std::string& dong) {
    std::vector<std::string> truong;
    std::size_t batDau = 0;
    while (true) {
        const std::size_t viTri = dong.find('|', batDau);
        if (viTri == std::string::npos) {
            truong.push_back(dong.substr(batDau));
            break;
        }
        truong.push_back(dong.substr(batDau, viTri - batDau));
        batDau = viTri + 1;
    }

    if (truong.size() != 4 && truong.size() != 8) {
        throw std::runtime_error("So truong du lieu nhan vien khong hop le");
    }
    return truong;
}

bool coKyTuPhanCach(const std::string& giaTri) {
    return giaTri.find_first_of("|\r\n") != std::string::npos;
}

std::string chuanHoaEmail(std::string email) {
    std::transform(
        email.begin(), email.end(), email.begin(),
        [](unsigned char kyTu) {
            return static_cast<char>(std::tolower(kyTu));
        });
    return email;
}

bool emailHopLe(const std::string& email) {
    if (email.empty()
        || email.size() > 254
        || email.find_first_of("| \t\r\n") != std::string::npos) {
        return false;
    }

    const std::size_t viTriAt = email.find('@');
    if (viTriAt == std::string::npos
        || viTriAt == 0
        || viTriAt != email.rfind('@')
        || viTriAt + 1 >= email.size()) {
        return false;
    }

    const std::size_t viTriCham = email.find('.', viTriAt + 1);
    return viTriCham != std::string::npos
        && viTriCham > viTriAt + 1
        && viTriCham + 1 < email.size();
}

int docSoVongLap(const std::string& giaTri) {
    std::size_t viTriCuoi = 0;
    const int soVongLap = std::stoi(giaTri, &viTriCuoi);
    if (viTriCuoi != giaTri.size()
        || soVongLap < SO_VONG_LAP_TOI_THIEU
        || soVongLap > SO_VONG_LAP_TOI_DA) {
        throw std::runtime_error("So vong lap hash khong hop le");
    }
    return soVongLap;
}

int giaTriHex(char kyTu) {
    if (kyTu >= '0' && kyTu <= '9') return kyTu - '0';
    if (kyTu >= 'a' && kyTu <= 'f') return kyTu - 'a' + 10;
    if (kyTu >= 'A' && kyTu <= 'F') return kyTu - 'A' + 10;
    return -1;
}

template <std::size_t N>
bool giaiMaHex(
    const std::string& maHex,
    std::array<unsigned char, N>& duLieu) {
    if (maHex.size() != N * 2) {
        return false;
    }

    for (std::size_t i = 0; i < N; ++i) {
        const int nibbleCao = giaTriHex(maHex[i * 2]);
        const int nibbleThap = giaTriHex(maHex[i * 2 + 1]);
        if (nibbleCao < 0 || nibbleThap < 0) {
            return false;
        }
        duLieu[i] = static_cast<unsigned char>(
            (nibbleCao << 4) | nibbleThap);
    }
    return true;
}

std::string maHoaHex(
    const unsigned char* duLieu,
    std::size_t kichThuoc) {
    static const char chuSoHex[] = "0123456789abcdef";
    std::string ketQua;
    ketQua.reserve(kichThuoc * 2);

    for (std::size_t i = 0; i < kichThuoc; ++i) {
        ketQua.push_back(chuSoHex[duLieu[i] >> 4]);
        ketQua.push_back(chuSoHex[duLieu[i] & 0x0f]);
    }
    return ketQua;
}
}

FILENHANVIEN::FILENHANVIEN(const std::string& nameFile)
    : IFILENHANVIEN(nameFile) {}

bool FILENHANVIEN::save(INHANVIENREPOSITORY& repository) {
    const std::vector<const NHANVIEN*> danhSach = repository.getAll();
    std::set<std::string> emailDaLuu;
    for (const NHANVIEN* nhanVien : danhSach) {
        if (nhanVien == nullptr
            || coKyTuPhanCach(nhanVien->GetMaNhanVien())
            || coKyTuPhanCach(nhanVien->GetHoTen())
            || coKyTuPhanCach(nhanVien->GetChucVu())
            || coKyTuPhanCach(nhanVien->GetSdt())
            || coKyTuPhanCach(nhanVien->GetEmail())) {
            return false;
        }
        if (nhanVien->GetSoVongLapMatKhau() != 0
            && (nhanVien->GetSoVongLapMatKhau()
                    < SO_VONG_LAP_TOI_THIEU
                || nhanVien->GetSoVongLapMatKhau()
                    > SO_VONG_LAP_TOI_DA)) {
            return false;
        }
        if (!nhanVien->GetEmail().empty()
            && (!emailHopLe(nhanVien->GetEmail())
                || !emailDaLuu.insert(
                    chuanHoaEmail(nhanVien->GetEmail())).second)) {
            return false;
        }
    }

    std::ofstream file(nameFile);
    if (!file.is_open()) {
        return false;
    }

    for (const NHANVIEN* nhanVien : danhSach) {
        file << nhanVien->GetMaNhanVien() << '|'
             << nhanVien->GetHoTen() << '|'
             << nhanVien->GetChucVu() << '|'
             << nhanVien->GetSdt() << '|'
             << nhanVien->GetEmail() << '|';
        if (nhanVien->GetSoVongLapMatKhau() > 0) {
            file << nhanVien->GetSoVongLapMatKhau() << '|'
                 << maHoaHex(
                        nhanVien->GetSaltMatKhau().data(),
                        nhanVien->GetSaltMatKhau().size()) << '|'
                 << maHoaHex(
                        nhanVien->GetHashMatKhau().data(),
                        nhanVien->GetHashMatKhau().size());
        } else {
            file << "||";
        }
        file << '\n';
    }

    file.close();
    return !file.fail();
}

bool FILENHANVIEN::read(INHANVIENREPOSITORY& repository) {
    std::ifstream file(nameFile);
    if (!file.is_open()) {
        return false;
    }

    std::string dong;
    std::set<std::string> emailDaDoc;
    try {
        while (std::getline(file, dong)) {
            if (dong.empty()) {
                continue;
            }

            const std::vector<std::string> truong = tachDong(dong);
            if (truong[0].empty()) {
                throw std::runtime_error("Ma nhan vien khong duoc de trong");
            }
            if (repository.contains(truong[0])) {
                throw std::runtime_error(
                    "Ma nhan vien bi trung: " + truong[0]);
            }

            std::unique_ptr<NHANVIEN> nhanVien;
            if (truong.size() == 4) {
                nhanVien = std::make_unique<NHANVIEN>(
                    truong[0], truong[1], truong[2], truong[3]);
            } else {
                nhanVien = std::make_unique<NHANVIEN>(
                    truong[0], truong[1], truong[2], truong[3], truong[4]);
                if (!truong[4].empty()
                    && (!emailHopLe(truong[4])
                        || !emailDaDoc.insert(
                            chuanHoaEmail(truong[4])).second)) {
                    throw std::runtime_error(
                        "Email nhan vien khong hop le hoac bi trung");
                }
                if (!truong[5].empty()
                    || !truong[6].empty()
                    || !truong[7].empty()) {
                    if (truong[5].empty()
                        || truong[6].empty()
                        || truong[7].empty()) {
                        throw std::runtime_error(
                            "Thong tin hash mat khau khong day du");
                    }

                    const int soVongLap = docSoVongLap(truong[5]);
                    std::array<unsigned char, 16> salt{};
                    std::array<unsigned char, 32> hash{};
                    if (!giaiMaHex(truong[6], salt)
                        || !giaiMaHex(truong[7], hash)) {
                        throw std::runtime_error(
                            "Salt hoac hash mat khau khong hop le");
                    }
                    nhanVien->SetThongTinMatKhau(
                        soVongLap, salt, hash);
                }
            }
            if (!repository.add(std::move(nhanVien))) {
                return false;
            }
        }

        if (file.bad()) {
            return false;
        }
        return true;
    } catch (const std::exception& loi) {
        std::cerr << "Loi doc file nhan vien: "
                  << loi.what() << '\n';
        return false;
    }
}
