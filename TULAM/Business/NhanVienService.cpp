#include "NhanVienService.h"

#include <algorithm>
#include <array>
#include <climits>
#include <cctype>
#include <iomanip>
#include <iostream>
#include <memory>
#include <sstream>
#include <utility>

#include <openssl/crypto.h>
#include <openssl/evp.h>
#include <openssl/rand.h>

#include "INhanVienRepository.h"

namespace {
constexpr int SO_VONG_LAP_PBKDF2 = 600000;
constexpr int SO_VONG_LAP_TOI_THIEU = 10000;
constexpr int SO_VONG_LAP_TOI_DA = 2000000;
const std::string MAT_KHAU_MAC_DINH = "123456";

using SaltMatKhau = std::array<unsigned char, 16>;
using HashMatKhau = std::array<unsigned char, 32>;

std::string taoMaNhanVienMoi(std::size_t soThuTu) {
    std::ostringstream maNhanVien;
    maNhanVien << "NV"
               << std::setw(4) << std::setfill('0') << soThuTu;
    return maNhanVien.str();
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

bool emailDaDuocSuDung(
    const INHANVIENREPOSITORY& repository,
    const std::string& email,
    const std::string& maNhanVienBoQua = "") {
    const std::string emailChuanHoa = chuanHoaEmail(email);
    for (const NHANVIEN* nhanVien : repository.getAll()) {
        if (nhanVien != nullptr
            && nhanVien->GetMaNhanVien() != maNhanVienBoQua
            && chuanHoaEmail(nhanVien->GetEmail()) == emailChuanHoa) {
            return true;
        }
    }
    return false;
}

const NHANVIEN* timNhanVienTheoEmail(
    const INHANVIENREPOSITORY& repository,
    const std::string& email) {
    const std::string emailChuanHoa = chuanHoaEmail(email);
    for (const NHANVIEN* nhanVien : repository.getAll()) {
        if (nhanVien != nullptr
            && chuanHoaEmail(nhanVien->GetEmail()) == emailChuanHoa) {
            return nhanVien;
        }
    }
    return nullptr;
}

bool tinhHashMatKhau(
    const std::string& matKhau,
    const SaltMatKhau& salt,
    int soVongLap,
    HashMatKhau& hash) {
    if (matKhau.size() > static_cast<std::size_t>(INT_MAX)) {
        return false;
    }

    return PKCS5_PBKDF2_HMAC(
        matKhau.data(),
        static_cast<int>(matKhau.size()),
        salt.data(),
        static_cast<int>(salt.size()),
        soVongLap,
        EVP_sha256(),
        static_cast<int>(hash.size()),
        hash.data()) == 1;
}

bool taoThongTinMatKhau(
    NHANVIEN& nhanVien,
    const std::string& matKhau) {
    SaltMatKhau salt{};
    HashMatKhau hash{};
    if (RAND_bytes(
            salt.data(),
            static_cast<int>(salt.size())) != 1
        || !tinhHashMatKhau(
            matKhau, salt, SO_VONG_LAP_PBKDF2, hash)) {
        return false;
    }

    nhanVien.SetThongTinMatKhau(
        SO_VONG_LAP_PBKDF2, salt, hash);
    return true;
}

bool xacThucMatKhau(
    const NHANVIEN& nhanVien,
    const std::string& matKhau) {
    const int soVongLap = nhanVien.GetSoVongLapMatKhau();
    if (soVongLap < SO_VONG_LAP_TOI_THIEU
        || soVongLap > SO_VONG_LAP_TOI_DA
        || matKhau.size() > 1024) {
        return false;
    }

    HashMatKhau hashNhap{};
    if (!tinhHashMatKhau(
            matKhau,
            nhanVien.GetSaltMatKhau(),
            soVongLap,
            hashNhap)) {
        return false;
    }

    return CRYPTO_memcmp(
        hashNhap.data(),
        nhanVien.GetHashMatKhau().data(),
        hashNhap.size()) == 0;
}

void ganThongTin(
    NHANVIEN& nhanVien,
    const ThongTinNhanVien& thongTin) {
    nhanVien.SetMaNhanVien(thongTin.maNhanVien);
    nhanVien.SetHoTen(thongTin.hoTen);
    nhanVien.SetChucVu(thongTin.chucVu);
    nhanVien.SetSdt(thongTin.sdt);
    nhanVien.SetEmail(thongTin.email);
}

ThongTinNhanVien chuyenSangThongTin(const NHANVIEN& nhanVien) {
    ThongTinNhanVien thongTin;
    thongTin.maNhanVien = nhanVien.GetMaNhanVien();
    thongTin.hoTen = nhanVien.GetHoTen();
    thongTin.chucVu = nhanVien.GetChucVu();
    thongTin.sdt = nhanVien.GetSdt();
    thongTin.email = nhanVien.GetEmail();
    return thongTin;
}
}

NHANVIENSERVICE::NHANVIENSERVICE(
    INHANVIENREPOSITORY& repository)
    : repository(repository),
      soThuTuNhanVienDaTao(0) {}

KetQuaThemNhanVien NHANVIENSERVICE::themNhanVien(
    ThongTinNhanVien& thongTin) {
    if (!emailHopLe(thongTin.email)) {
        return KetQuaThemNhanVien::EMAIL_KHONG_HOP_LE;
    }

    thongTin.email = chuanHoaEmail(thongTin.email);
    if (emailDaDuocSuDung(repository, thongTin.email)) {
        return KetQuaThemNhanVien::EMAIL_DA_TON_TAI;
    }

    std::size_t soThuTu = soThuTuNhanVienDaTao + 1;
    std::string maMoi = taoMaNhanVienMoi(soThuTu);
    if (maMoi.empty()) {
        return KetQuaThemNhanVien::MA_TRONG;
    }

    while (repository.contains(maMoi)) {
        maMoi = taoMaNhanVienMoi(++soThuTu);
    }

    std::unique_ptr<NHANVIEN> nhanVien = std::make_unique<NHANVIEN>();
    ThongTinNhanVien thongTinMoi = thongTin;
    thongTinMoi.maNhanVien = maMoi;
    ganThongTin(*nhanVien, thongTinMoi);
    if (!taoThongTinMatKhau(*nhanVien, MAT_KHAU_MAC_DINH)
        || !repository.add(std::move(nhanVien))) {
        return KetQuaThemNhanVien::LOI_LUU_TRU;
    }

    thongTin.maNhanVien = maMoi;
    soThuTuNhanVienDaTao = soThuTu;
    return KetQuaThemNhanVien::THANH_CONG;
}

bool NHANVIENSERVICE::xacThucNhanVien(
    const std::string& email,
    const std::string& matKhau) const {
    ThongTinNhanVien thongTin;
    return xacThucNhanVien(email, matKhau, thongTin);
}

bool NHANVIENSERVICE::xacThucNhanVien(
    const std::string& email,
    const std::string& matKhau,
    ThongTinNhanVien& nhanVienDaXacThuc) const {
    if (email.empty() || matKhau.empty()) {
        return false;
    }

    const NHANVIEN* nhanVien = timNhanVienTheoEmail(repository, email);
    if (nhanVien == nullptr || !xacThucMatKhau(*nhanVien, matKhau)) {
        return false;
    }

    nhanVienDaXacThuc = chuyenSangThongTin(*nhanVien);
    return true;
}

bool NHANVIENSERVICE::timNhanVienTheoMa(
    const std::string& maNhanVien,
    ThongTinNhanVien& ketQua) const {
    if (maNhanVien.empty()) {
        return false;
    }

    const NHANVIEN* nhanVien = repository.findByMaNhanVien(maNhanVien);
    if (nhanVien == nullptr) {
        return false;
    }

    ketQua = chuyenSangThongTin(*nhanVien);
    return true;
}

KetQuaCapNhatNhanVien NHANVIENSERVICE::capNhatNhanVien(
    const std::string& maNhanVien,
    const ThongTinNhanVien& thongTin,
    const std::string& matKhauMoi) {
    const NHANVIEN* nhanVienHienTai =
        repository.findByMaNhanVien(maNhanVien);
    if (nhanVienHienTai == nullptr) {
        return KetQuaCapNhatNhanVien::KHONG_TIM_THAY;
    }
    if (matKhauMoi.size() > 1024
        || (!matKhauMoi.empty() && matKhauMoi.size() < 8)) {
        return KetQuaCapNhatNhanVien::MAT_KHAU_MOI_KHONG_HOP_LE;
    }
    if (!emailHopLe(thongTin.email)) {
        return KetQuaCapNhatNhanVien::EMAIL_KHONG_HOP_LE;
    }
    if (emailDaDuocSuDung(
            repository, thongTin.email, maNhanVien)) {
        return KetQuaCapNhatNhanVien::EMAIL_DA_TON_TAI;
    }

    ThongTinNhanVien thongTinCapNhat = thongTin;
    thongTinCapNhat.maNhanVien = maNhanVien;
    thongTinCapNhat.email = chuanHoaEmail(thongTinCapNhat.email);
    std::unique_ptr<NHANVIEN> nhanVienMoi =
        std::make_unique<NHANVIEN>();
    ganThongTin(*nhanVienMoi, thongTinCapNhat);
    nhanVienMoi->SetThongTinMatKhau(
        nhanVienHienTai->GetSoVongLapMatKhau(),
        nhanVienHienTai->GetSaltMatKhau(),
        nhanVienHienTai->GetHashMatKhau());
    if (!matKhauMoi.empty()
        && !taoThongTinMatKhau(*nhanVienMoi, matKhauMoi)) {
        return KetQuaCapNhatNhanVien::LOI_LUU_TRU;
    }

    return repository.update(maNhanVien, std::move(nhanVienMoi))
        ? KetQuaCapNhatNhanVien::THANH_CONG
        : KetQuaCapNhatNhanVien::LOI_LUU_TRU;
}

KetQuaCapNhatTaiKhoanNhanVien
NHANVIENSERVICE::capNhatTaiKhoanNhanVien(
    const std::string& maNhanVien,
    const std::string& matKhauHienTai,
    const std::string& emailMoi,
    const std::string& matKhauMoi) {
    const NHANVIEN* nhanVienHienTai =
        repository.findByMaNhanVien(maNhanVien);
    if (nhanVienHienTai == nullptr) {
        return KetQuaCapNhatTaiKhoanNhanVien::NHAN_VIEN_KHONG_TIM_THAY;
    }
    if (!xacThucMatKhau(*nhanVienHienTai, matKhauHienTai)) {
        return KetQuaCapNhatTaiKhoanNhanVien::
            MAT_KHAU_HIEN_TAI_KHONG_DUNG;
    }
    if (matKhauMoi.size() > 1024
        || (!matKhauMoi.empty() && matKhauMoi.size() < 8)) {
        return KetQuaCapNhatTaiKhoanNhanVien::
            MAT_KHAU_MOI_KHONG_HOP_LE;
    }

    ThongTinNhanVien thongTinMoi =
        chuyenSangThongTin(*nhanVienHienTai);
    bool doiEmail = false;
    if (!emailMoi.empty()) {
        if (!emailHopLe(emailMoi)) {
            return KetQuaCapNhatTaiKhoanNhanVien::EMAIL_KHONG_HOP_LE;
        }

        const std::string emailChuanHoa = chuanHoaEmail(emailMoi);
        doiEmail = emailChuanHoa
            != chuanHoaEmail(nhanVienHienTai->GetEmail());
        if (doiEmail
            && emailDaDuocSuDung(
                repository, emailChuanHoa, maNhanVien)) {
            return KetQuaCapNhatTaiKhoanNhanVien::EMAIL_DA_TON_TAI;
        }
        thongTinMoi.email = emailChuanHoa;
    }

    const bool doiMatKhau = !matKhauMoi.empty();
    if (!doiEmail && !doiMatKhau) {
        return KetQuaCapNhatTaiKhoanNhanVien::KHONG_CO_THAY_DOI;
    }

    std::unique_ptr<NHANVIEN> nhanVienCapNhat =
        std::make_unique<NHANVIEN>();
    ganThongTin(*nhanVienCapNhat, thongTinMoi);
    nhanVienCapNhat->SetThongTinMatKhau(
        nhanVienHienTai->GetSoVongLapMatKhau(),
        nhanVienHienTai->GetSaltMatKhau(),
        nhanVienHienTai->GetHashMatKhau());
    if (doiMatKhau
        && !taoThongTinMatKhau(*nhanVienCapNhat, matKhauMoi)) {
        return KetQuaCapNhatTaiKhoanNhanVien::LOI_LUU_TRU;
    }

    return repository.update(maNhanVien, std::move(nhanVienCapNhat))
        ? KetQuaCapNhatTaiKhoanNhanVien::THANH_CONG
        : KetQuaCapNhatTaiKhoanNhanVien::LOI_LUU_TRU;
}

KetQuaXuLyNhanVien NHANVIENSERVICE::xoaNhanVien(
    const std::string& maNhanVien) {
    if (repository.findByMaNhanVien(maNhanVien) == nullptr) {
        return KetQuaXuLyNhanVien::KHONG_TIM_THAY;
    }

    return repository.remove(maNhanVien)
        ? KetQuaXuLyNhanVien::THANH_CONG
        : KetQuaXuLyNhanVien::LOI_LUU_TRU;
}

std::vector<ThongTinNhanVien>
NHANVIENSERVICE::layDanhSachNhanVien() const {
    const std::vector<const NHANVIEN*> nhanVienTrongKho =
        repository.getAll();
    std::vector<ThongTinNhanVien> danhSach;
    danhSach.reserve(nhanVienTrongKho.size());

    for (const NHANVIEN* nhanVien : nhanVienTrongKho) {
        danhSach.push_back(chuyenSangThongTin(*nhanVien));
    }

    return danhSach;
}
