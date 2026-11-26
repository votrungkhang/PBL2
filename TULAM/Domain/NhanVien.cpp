#include "NhanVien.h"

NHANVIEN::NHANVIEN(
    const string& ma_nhan_vien,
    const string& ho_ten,
    const string& chuc_vu,
    const string& sdt,
    const string& email)
    : ma_nhan_vien(ma_nhan_vien),
      ho_ten(ho_ten),
      chuc_vu(chuc_vu),
      sdt(sdt),
      email(email) {}

const string& NHANVIEN::GetMaNhanVien() const {
    return ma_nhan_vien;
}

void NHANVIEN::SetMaNhanVien(const string& maNhanVienMoi) {
    ma_nhan_vien = maNhanVienMoi;
}

const string& NHANVIEN::GetHoTen() const {
    return ho_ten;
}

void NHANVIEN::SetHoTen(const string& hoTenMoi) {
    ho_ten = hoTenMoi;
}

const string& NHANVIEN::GetChucVu() const {
    return chuc_vu;
}

void NHANVIEN::SetChucVu(const string& chucVuMoi) {
    chuc_vu = chucVuMoi;
}

const string& NHANVIEN::GetSdt() const {
    return sdt;
}

void NHANVIEN::SetSdt(const string& sdtMoi) {
    sdt = sdtMoi;
}

const string& NHANVIEN::GetEmail() const {
    return email;
}

void NHANVIEN::SetEmail(const string& emailMoi) {
    email = emailMoi;
}

int NHANVIEN::GetSoVongLapMatKhau() const {
    return so_vong_lap_mat_khau;
}

const array<unsigned char, 16>& NHANVIEN::GetSaltMatKhau() const {
    return salt_mat_khau;
}

const array<unsigned char, 32>& NHANVIEN::GetHashMatKhau() const {
    return hash_mat_khau;
}

void NHANVIEN::SetThongTinMatKhau(
    int soVongLap,
    const array<unsigned char, 16>& salt,
    const array<unsigned char, 32>& hash) {
    so_vong_lap_mat_khau = soVongLap;
    salt_mat_khau = salt;
    hash_mat_khau = hash;
}
