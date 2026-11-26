#ifndef NHANVIEN_H
#define NHANVIEN_H

#include <array>
#include <string>
using namespace std;

class NHANVIEN {
private:
    string ma_nhan_vien;
    string ho_ten;
    string chuc_vu;
    string sdt;
    string email;
    int so_vong_lap_mat_khau = 0;
    array<unsigned char, 16> salt_mat_khau{};
    array<unsigned char, 32> hash_mat_khau{};

public:
    NHANVIEN(
        const string& ma_nhan_vien = "",
        const string& ho_ten = "",
        const string& chuc_vu = "",
        const string& sdt = "",
        const string& email = "");

    const string& GetMaNhanVien() const;
    void SetMaNhanVien(const string& maNhanVienMoi);

    const string& GetHoTen() const;
    void SetHoTen(const string& hoTenMoi);

    const string& GetChucVu() const;
    void SetChucVu(const string& chucVuMoi);

    const string& GetSdt() const;
    void SetSdt(const string& sdtMoi);

    const string& GetEmail() const;
    void SetEmail(const string& emailMoi);

    int GetSoVongLapMatKhau() const;
    const array<unsigned char, 16>& GetSaltMatKhau() const;
    const array<unsigned char, 32>& GetHashMatKhau() const;
    void SetThongTinMatKhau(
        int soVongLap,
        const array<unsigned char, 16>& salt,
        const array<unsigned char, 32>& hash);
};

#endif
