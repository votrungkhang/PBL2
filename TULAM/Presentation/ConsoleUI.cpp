#include "ConsoleUI.h"

#include <algorithm>
#include <cctype>
#include <iomanip>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>
#ifdef _WIN32
#include <conio.h>
#endif
using namespace std;

namespace {
void hienThiThongTinBuuKien(
    const ThongTinBuuKien& buuKien,
    const string& tieuDe) {
    const string duongKe(76, '=');
    const string phanCach(76, '-');

    cout << '\n' << duongKe << '\n'
         << tieuDe << '\n'
         << phanCach << '\n'
         << left << setw(26) << "Ma buu kien"
         << ": " << buuKien.maBuuKien << '\n'
         << left << setw(26) << "Loai"
         << ": " << buuKien.loaiBuuKien << '\n'
         << left << setw(26) << "Trong luong"
         << ": " << buuKien.trongLuong << '\n'
         << left << setw(26) << "Dia chi gui"
         << ": " << buuKien.diaChiGui << '\n'
         << left << setw(26) << "Dia chi nhan"
         << ": " << buuKien.diaChiNhan << '\n'
         << left << setw(26) << "Ngay gui"
         << ": " << buuKien.ngayGui << '\n'
         << left << setw(26) << "Trang thai"
         << ": " << buuKien.trangThai << '\n'
         << left << setw(26) << "Ma nguoi gui"
         << ": " << buuKien.maNguoiGui << '\n'
         << left << setw(26) << "Ma nguoi nhan"
         << ": " << buuKien.maNguoiNhan << '\n'
         << left << setw(26) << "Ma nhan vien tiep nhan"
         << ": " << buuKien.maNhanVienTiepNhan << '\n'
         << left << setw(26) << "Ma chuyen"
         << ": " << buuKien.maChuyen << '\n'
         << left << setw(26) << "Phi dich vu"
         << ": " << buuKien.phiDichVu << '\n'
         << left << setw(26) << "Thoi gian giao du kien"
         << ": " << buuKien.thoiGianGiaoDuKien << '\n'
         << left << setw(26) << "Tong phi"
         << ": " << buuKien.tongPhi << '\n'
         << duongKe << '\n';
}

void hienThiThongTinKhachHang(
    const ThongTinKhachHang& khachHang,
    const string& tieuDe) {
    const string duongKe(60, '=');
    cout << '\n' << duongKe << '\n'
         << tieuDe << '\n'
         << left << setw(24) << "Ma khach hang"
         << ": " << khachHang.maKhachHang << '\n'
         << left << setw(24) << "Ho ten"
         << ": " << khachHang.hoTen << '\n'
         << left << setw(24) << "So dien thoai"
         << ": " << khachHang.sdt << '\n'
         << left << setw(24) << "Dia chi"
         << ": " << khachHang.diaChi << '\n'
         << duongKe << '\n';
}

void hienThiThongTinNhanVien(
    const ThongTinNhanVien& nhanVien,
    const string& tieuDe) {
    const string duongKe(60, '=');
    cout << '\n' << duongKe << '\n'
         << tieuDe << '\n'
         << left << setw(24) << "Ma nhan vien"
         << ": " << nhanVien.maNhanVien << '\n'
         << left << setw(24) << "Ho ten"
         << ": " << nhanVien.hoTen << '\n'
         << left << setw(24) << "Chuc vu"
         << ": " << nhanVien.chucVu << '\n'
         << left << setw(24) << "So dien thoai"
         << ": " << nhanVien.sdt << '\n'
         << left << setw(24) << "Email dang nhap"
         << ": " << nhanVien.email << '\n'
         << duongKe << '\n';
}

void hienThiThongTinTaiXe(
    const ThongTinTaiXe& taiXe,
    const string& tieuDe) {
    const string duongKe(60, '=');
    cout << '\n' << duongKe << '\n'
         << tieuDe << '\n'
         << left << setw(24) << "Ma tai xe"
         << ": " << taiXe.maTaiXe << '\n'
         << left << setw(24) << "Ho ten"
         << ": " << taiXe.hoTen << '\n'
         << left << setw(24) << "So dien thoai"
         << ": " << taiXe.sdt << '\n'
         << left << setw(24) << "Hang bang lai"
         << ": " << taiXe.bangLai << '\n'
         << duongKe << '\n';
}

void hienThiThongTinPhuongTien(
    const ThongTinPhuongTien& phuongTien,
    const string& tieuDe) {
    const string duongKe(60, '=');
    cout << '\n' << duongKe << '\n'
         << tieuDe << '\n'
         << left << setw(24) << "Ma phuong tien"
         << ": " << phuongTien.maPhuongTien << '\n'
         << left << setw(24) << "Bien so"
         << ": " << phuongTien.bienSo << '\n'
         << left << setw(24) << "Loai xe"
         << ": " << phuongTien.loaiXe << '\n'
         << left << setw(24) << "Tai trong toi da"
         << ": " << phuongTien.taiTrongToiDa << '\n'
         << left << setw(24) << "Trang thai"
         << ": " << phuongTien.trangThai << '\n'
         << duongKe << '\n';
}

void hienThiThongTinChuyenXe(
    const ThongTinChuyenXe& chuyenXe,
    const string& tieuDe) {
    const string duongKe(60, '=');
    cout << '\n' << duongKe << '\n'
         << tieuDe << '\n'
         << left << setw(28) << "Ma chuyen"
         << ": " << chuyenXe.maChuyen << '\n'
         << left << setw(28) << "Ngay van chuyen"
         << ": " << chuyenXe.ngayVanChuyen << '\n'
         << left << setw(28) << "Dia chi xuat phat"
         << ": " << chuyenXe.diaChiXuatPhat << '\n'
         << left << setw(28) << "Dia chi den"
         << ": " << chuyenXe.diaChiDen << '\n'
         << left << setw(28) << "Ma tai xe"
         << ": " << chuyenXe.maTaiXe << '\n'
         << left << setw(28) << "Ma phuong tien"
         << ": " << chuyenXe.maPhuongTien << '\n'
         << left << setw(28) << "Trang thai"
         << ": " << chuyenXe.trangThai << '\n'
         << left << setw(28) << "So buu kien"
         << ": " << chuyenXe.dsBuuKien.size() << '\n'
         << duongKe << '\n';
}

string chuanHoaTieuChi(string giaTri) {
    const size_t viTriDau = giaTri.find_first_not_of(" \t\r\n");
    if (viTriDau == string::npos) {
        return "";
    }

    const size_t viTriCuoi = giaTri.find_last_not_of(" \t\r\n");
    giaTri = giaTri.substr(viTriDau, viTriCuoi - viTriDau + 1);
    transform(giaTri.begin(), giaTri.end(), giaTri.begin(),
        [](unsigned char kyTu) {
            return static_cast<char>(toupper(kyTu));
        });
    return giaTri;
}

void hienThiDanhSachBuuKien(
    const vector<ThongTinBuuKien>& danhSach,
    const string& tieuDe) {
    if (danhSach.empty()) {
        cout << tieuDe << ": khong co buu kien phu hop.\n";
        return;
    }

    cout << '\n' << tieuDe << " (" << danhSach.size()
         << " buu kien)\n";
    for (size_t i = 0; i < danhSach.size(); ++i) {
        hienThiThongTinBuuKien(
            danhSach[i], "BUU KIEN " + to_string(i + 1));
    }
}

void inDanhSachKhachHang(
    const vector<ThongTinKhachHang>& danhSach) {
    if (danhSach.empty()) {
        cout << "Danh sach khach hang dang trong.\n";
        return;
    }

    cout << "\nDANH SACH KHACH HANG (" << danhSach.size()
         << " khach hang)\n";
    for (size_t i = 0; i < danhSach.size(); ++i) {
        hienThiThongTinKhachHang(
            danhSach[i], "KHACH HANG " + to_string(i + 1));
    }
}

void inDanhSachNhanVien(
    const vector<ThongTinNhanVien>& danhSach) {
    if (danhSach.empty()) {
        cout << "Danh sach nhan vien dang trong.\n";
        return;
    }

    cout << "\nDANH SACH NHAN VIEN (" << danhSach.size()
         << " nhan vien)\n";
    for (size_t i = 0; i < danhSach.size(); ++i) {
        hienThiThongTinNhanVien(
            danhSach[i], "NHAN VIEN " + to_string(i + 1));
    }
}

void inDanhSachTaiXe(const vector<ThongTinTaiXe>& danhSach) {
    if (danhSach.empty()) {
        cout << "Danh sach tai xe dang trong.\n";
        return;
    }

    cout << "\nDANH SACH TAI XE (" << danhSach.size()
         << " tai xe)\n";
    for (size_t i = 0; i < danhSach.size(); ++i) {
        hienThiThongTinTaiXe(
            danhSach[i], "TAI XE " + to_string(i + 1));
    }
}

void inDanhSachPhuongTien(
    const vector<ThongTinPhuongTien>& danhSach) {
    if (danhSach.empty()) {
        cout << "Danh sach phuong tien dang trong.\n";
        return;
    }

    cout << "\nDANH SACH PHUONG TIEN (" << danhSach.size()
         << " phuong tien)\n";
    for (size_t i = 0; i < danhSach.size(); ++i) {
        hienThiThongTinPhuongTien(
            danhSach[i], "PHUONG TIEN " + to_string(i + 1));
    }
}

void inDanhSachChuyenXe(const vector<ThongTinChuyenXe>& danhSach) {
    if (danhSach.empty()) {
        cout << "Danh sach chuyen xe dang trong.\n";
        return;
    }

    cout << "\nDANH SACH CHUYEN XE (" << danhSach.size()
         << " chuyen xe)\n";
    for (size_t i = 0; i < danhSach.size(); ++i) {
        hienThiThongTinChuyenXe(
            danhSach[i], "CHUYEN XE " + to_string(i + 1));
    }
}

template <typename Number>
bool nhapSo(const string& loiNhac, Number& giaTri);
bool nhapSoThuc(const string& loiNhac, double& giaTri);

bool nhapThongTinBuuKien(ThongTinBuuKien& thongTin) {
    cout << "Nhap loai buu kien (BINH_THUONG, HOA_TOC, NHANH): ";
    if (!getline(cin, thongTin.loaiBuuKien)) return false;

    if (!nhapSoThuc("Nhap trong luong: ", thongTin.trongLuong)) return false;

    cout << "Nhap dia chi gui: ";
    if (!getline(cin, thongTin.diaChiGui)) return false;
    cout << "Nhap dia chi nhan: ";
    if (!getline(cin, thongTin.diaChiNhan)) return false;
    cout << "Nhap ngay gui: ";
    if (!getline(cin, thongTin.ngayGui)) return false;
    cout << "Nhap trang thai (CHO_XU_LY, DA_TIEP_NHAN, "
            "DANG_VAN_CHUYEN, DA_GIAO, GIAO_THAT_BAI, DA_HUY): ";
    if (!getline(cin, thongTin.trangThai)) return false;
    cout << "Nhap ma nguoi gui: ";
    if (!getline(cin, thongTin.maNguoiGui)) return false;
    cout << "Nhap ma nguoi nhan: ";
    if (!getline(cin, thongTin.maNguoiNhan)) return false;
    cout << "Nhap ma nhan vien tiep nhan: ";
    if (!getline(cin, thongTin.maNhanVienTiepNhan)) return false;
    cout << "Nhap ma chuyen: ";
    if (!getline(cin, thongTin.maChuyen)) return false;
    if (!nhapSoThuc("Nhap phi dich vu: ", thongTin.phiDichVu)) return false;
    cout << "Nhap thoi gian giao du kien: ";
    if (!getline(cin, thongTin.thoiGianGiaoDuKien)) return false;
    if (!nhapSoThuc("Nhap tong phi: ", thongTin.tongPhi)) return false;
    return true;
}

bool nhapThongTinKhachHang(ThongTinKhachHang& thongTin) {
    cout << "Nhap ho ten: ";
    if (!getline(cin, thongTin.hoTen)) return false;
    cout << "Nhap so dien thoai: ";
    if (!getline(cin, thongTin.sdt)) return false;
    cout << "Nhap dia chi: ";
    if (!getline(cin, thongTin.diaChi)) return false;
    return true;
}

bool nhapThongTinNhanVien(ThongTinNhanVien& thongTin) {
    cout << "Nhap ho ten: ";
    if (!getline(cin, thongTin.hoTen)) return false;
    cout << "Nhap chuc vu (Nhan vien/Quan ly): ";
    if (!getline(cin, thongTin.chucVu)) return false;
    cout << "Nhap so dien thoai: ";
    if (!getline(cin, thongTin.sdt)) return false;
    cout << "Nhap email dang nhap: ";
    if (!getline(cin, thongTin.email)) return false;
    return true;
}

bool nhapThongTinTaiXe(ThongTinTaiXe& thongTin) {
    cout << "Nhap ho ten: ";
    if (!getline(cin, thongTin.hoTen)) return false;
    cout << "Nhap so dien thoai: ";
    if (!getline(cin, thongTin.sdt)) return false;
    cout << "Nhap hang bang lai: ";
    if (!getline(cin, thongTin.bangLai)) return false;
    return true;
}

bool nhapThongTinPhuongTien(ThongTinPhuongTien& thongTin) {
    cout << "Nhap bien so xe: ";
    if (!getline(cin, thongTin.bienSo)) return false;
    cout << "Nhap loai phuong tien: ";
    if (!getline(cin, thongTin.loaiXe)) return false;
    if (!nhapSoThuc(
            "Nhap tai trong toi da: ", thongTin.taiTrongToiDa)) {
        return false;
    }
    cout << "Nhap trang thai (SAN_SANG/BAO_TRI): ";
    if (!getline(cin, thongTin.trangThai)) return false;
    return true;
}

bool nhapThongTinChuyenXe(
    ThongTinChuyenXe& thongTin,
    bool nhapKhoa) {
    if (nhapKhoa) {
        cout << "Nhap ma chuyen: ";
        if (!getline(cin, thongTin.maChuyen)) return false;
    }
    cout << "Nhap ngay van chuyen: ";
    if (!getline(cin, thongTin.ngayVanChuyen)) return false;
    cout << "Nhap dia chi xuat phat: ";
    if (!getline(cin, thongTin.diaChiXuatPhat)) return false;
    cout << "Nhap dia chi den: ";
    if (!getline(cin, thongTin.diaChiDen)) return false;
    if (nhapKhoa) {
        cout << "Nhap ma tai xe: ";
        if (!getline(cin, thongTin.maTaiXe)) return false;
        cout << "Nhap ma phuong tien: ";
        if (!getline(cin, thongTin.maPhuongTien)) return false;
    }
    cout << "Nhap trang thai chuyen xe: ";
    if (!getline(cin, thongTin.trangThai)) return false;
    return true;
}

template <typename Number>
bool nhapSo(const string& loiNhac, Number& giaTri) {
    string dong;
    cout << loiNhac;
    if (!getline(cin, dong)) {
        return false;
    }

    istringstream input(dong);
    if (!(input >> giaTri)) {
        cout << "Gia tri khong hop le, vui long nhap lai.\n";
        return false;
    }
    input >> ws;
    if (!input.eof()) {
        cout << "Gia tri khong hop le, vui long nhap lai.\n";
        return false;
    }
    return true;
}

bool nhapSoThuc(const string& loiNhac, double& giaTri) {
    return nhapSo(loiNhac, giaTri);
}

bool nhapMatKhau(const string& loiNhac, string& matKhau) {
    cout << loiNhac;
#ifdef _WIN32
    matKhau.clear();
    while (true) {
        const int kyTu = _getch();
        if (kyTu == '\r' || kyTu == '\n') {
            break;
        }
        if (kyTu == '\b') {
            if (!matKhau.empty()) {
                matKhau.pop_back();
                cout << "\b \b";
            }
            continue;
        }
        if (kyTu == 0 || kyTu == 224) {
            _getch();
            continue;
        }
        if (kyTu >= 32 && kyTu <= 126) {
            matKhau.push_back(static_cast<char>(kyTu));
            cout << '*';
        }
    }
    cout << '\n';
    return true;
#else
    return getline(cin, matKhau);
#endif
}

}

CONSOLEUI::CONSOLEUI(
    BUUKIENSERVICE& buuKienService,
    KHACHHANGSERVICE& khachHangService,
    NHANVIENSERVICE& nhanVienService,
    TAIXESERVICE& taiXeService,
    PHUONGTIENSERVICE& phuongTienService,
    CHUYENXESERVICE& chuyenXeService)
    : buuKienService(buuKienService),
      khachHangService(khachHangService),
      nhanVienService(nhanVienService),
      taiXeService(taiXeService),
      phuongTienService(phuongTienService),
      chuyenXeService(chuyenXeService),
      nguoiDungLaQuanLy(false),
      maNhanVienDangNhap() {}

bool CONSOLEUI::taoTaiKhoanNhanVienDauTien() {
    cout << "Chua co nhan vien. Hay tao tai khoan nhan vien dau tien.\n";
    ThongTinNhanVien thongTin = {};
    if (!nhapThongTinNhanVien(thongTin)) {
        return false;
    }

    switch (nhanVienService.themNhanVien(thongTin)) {
    case KetQuaThemNhanVien::THANH_CONG:
        maNhanVienDangNhap = thongTin.maNhanVien;
        nguoiDungLaQuanLy =
            chuanHoaTieuChi(thongTin.chucVu) == "QUAN LY";
        cout << "Tao tai khoan nhan vien thanh cong. Ma nhan vien: "
             << thongTin.maNhanVien
             << "\nMat khau mac dinh: 123456\n";
        return true;
    case KetQuaThemNhanVien::MA_TRONG:
        cout << "Khong tao duoc ma nhan vien.\n";
        break;
    case KetQuaThemNhanVien::EMAIL_KHONG_HOP_LE:
        cout << "Email khong hop le.\n";
        break;
    case KetQuaThemNhanVien::EMAIL_DA_TON_TAI:
        cout << "Email da duoc su dung.\n";
        break;
    case KetQuaThemNhanVien::LOI_LUU_TRU:
        cout << "Khong the tao tai khoan nhan vien.\n";
        break;
    }
    return false;
}

bool CONSOLEUI::dangNhapNhanVien() {
    if (nhanVienService.layDanhSachNhanVien().empty()) {
        return taoTaiKhoanNhanVienDauTien();
    }

    int luaChon = -1;
    while (true) {
        string dongLuaChon;
        cout << "\n=== NHAN VIEN ===\n"
             << "1. Dang nhap bang email\n"
             << "0. Quay lai chon vai tro\n"
             << "Lua chon: ";

        if (!getline(cin, dongLuaChon)) {
            return false;
        }
        istringstream inputLuaChon(dongLuaChon);
        if (!(inputLuaChon >> luaChon)) {
            cout << "Lua chon khong hop le.\n";
            continue;
        }
        inputLuaChon >> ws;
        if (!inputLuaChon.eof()) {
            cout << "Lua chon khong hop le.\n";
            continue;
        }

        if (luaChon == 0) {
            return false;
        }
        if (luaChon == 1) {
            string email;
            string matKhau;
            cout << "Nhap email: ";
            if (!getline(cin, email)
                || !nhapMatKhau("Nhap mat khau: ", matKhau)) {
                return false;
            }

            ThongTinNhanVien nhanVienDaXacThuc;
            if (nhanVienService.xacThucNhanVien(
                    email, matKhau, nhanVienDaXacThuc)) {
                maNhanVienDangNhap =
                    nhanVienDaXacThuc.maNhanVien;
                nguoiDungLaQuanLy =
                    chuanHoaTieuChi(nhanVienDaXacThuc.chucVu) == "QUAN LY";
                cout << "Dang nhap thanh cong.\n";
                return true;
            }
            cout << "Email hoac mat khau khong dung.\n";
            continue;
        }
        cout << "Lua chon khong hop le.\n";
    }
}

int CONSOLEUI::run() {
    while (true) {
        int luaChonVaiTro = -1;
        string dongLuaChon;
        cout << "\n=== CHON VAI TRO ===\n"
             << "1. Nhan vien\n"
             << "2. Khach hang\n"
             << "0. Thoat\n"
             << "Lua chon: ";

        if (!getline(cin, dongLuaChon)) {
            return 0;
        }
        istringstream inputLuaChon(dongLuaChon);
        if (!(inputLuaChon >> luaChonVaiTro)) {
            cout << "Lua chon khong hop le.\n";
            continue;
        }
        inputLuaChon >> ws;
        if (!inputLuaChon.eof()) {
            cout << "Lua chon khong hop le.\n";
            continue;
        }

        if (luaChonVaiTro == 0) {
            return 0;
        }
        if (luaChonVaiTro == 1) {
            if (dangNhapNhanVien()) {
                break;
            }
            continue;
        }
        if (luaChonVaiTro == 2) {
            string maKhachHang;
            cout << "Nhap ma khach hang: ";
            if (!getline(cin, maKhachHang)) {
                return 0;
            }

            ThongTinKhachHang khachHang = {};
            if (!khachHangService.timKhachHangTheoMa(
                    maKhachHang, khachHang)) {
                cout << "Khong tim thay ma khach hang.\n";
                continue;
            }
            cout << "Xin chao " << khachHang.hoTen << ".\n";
            menuTraCuuBuuKienCuaKhachHang(maKhachHang);
            continue;
        }
        cout << "Lua chon khong hop le.\n";
    }

    int luaChon = -1;
    while (true) {
        string dongLuaChon;
        cout << "\n=== HE THONG QUAN LY ===\n"
                  << "1. Quan ly buu kien\n"
                  << "2. Quan ly khach hang\n";
        if (nguoiDungLaQuanLy) {
            cout << "3. Quan ly nhan vien\n";
        }
        cout << "4. Quan ly tai xe\n"
             << "5. Quan ly phuong tien\n"
             << "6. Quan ly chuyen xe\n"
             << "7. Tai khoan cua toi\n"
             << "0. Thoat\n"
             << "Buu kien, khach hang, nhan vien, tai xe va phuong tien: "
                "tu dong doc khi khoi dong, luu khi thoat.\n"
             << "Chuyen xe chi duoc luu trong phien chay hien tai.\n"
             << "Lua chon: ";

        if (!getline(cin, dongLuaChon)) {
            return 0;
        }
        istringstream inputLuaChon(dongLuaChon);
        if (!(inputLuaChon >> luaChon)) {
            cout << "Lua chon khong hop le.\n";
            continue;
        }
        inputLuaChon >> ws;
        if (!inputLuaChon.eof()) {
            cout << "Lua chon khong hop le.\n";
            continue;
        }

        switch (luaChon) {
        case 1:
            menuQuanLyBuuKien();
            break;
        case 2:
            menuQuanLyKhachHang();
            break;
        case 3:
            if (nguoiDungLaQuanLy) {
                menuQuanLyNhanVien();
            } else {
                cout << "Ban khong co quyen quan ly nhan vien.\n";
            }
            break;
        case 4:
            menuQuanLyTaiXe();
            break;
        case 5:
            menuQuanLyPhuongTien();
            break;
        case 6:
            menuQuanLyChuyenXe();
            break;
        case 7:
            menuTaiKhoanCuaToi();
            break;
        case 0:
            return 0;
        default:
            cout << "Lua chon khong hop le.\n";
        }
    }
}

void CONSOLEUI::menuTraCuuBuuKienCuaKhachHang(
    const string& maKhachHang) const {
    const vector<ThongTinBuuKien> danhSachBuuKien =
        buuKienService.layDanhSachBuuKien();
    size_t soBuuKienCuaKhach = 0;
    for (const ThongTinBuuKien& buuKien : danhSachBuuKien) {
        if (buuKien.maNguoiGui == maKhachHang
            || buuKien.maNguoiNhan == maKhachHang) {
            ++soBuuKienCuaKhach;
            hienThiThongTinBuuKien(
                buuKien,
                "BUU KIEN CUA BAN " + to_string(soBuuKienCuaKhach));
        }
    }
    if (soBuuKienCuaKhach == 0) {
        cout << "\nHien chua co buu kien nao gan voi ma khach hang nay.\n";
    }

    while (true) {
        string maBuuKien;
        cout << "\n=== TRA CUU BUU KIEN ===\n"
             << "Nhap ma buu kien can xem lai (0 de dang xuat): ";
        if (!getline(cin, maBuuKien) || maBuuKien == "0") {
            return;
        }
        if (maBuuKien.empty()) {
            cout << "Ma buu kien khong duoc de trong.\n";
            continue;
        }
        timKiemBuuKienCuaKhachHang(maKhachHang, maBuuKien);
    }
}

void CONSOLEUI::timKiemBuuKienCuaKhachHang(
    const string& maKhachHang,
    const string& maBuuKien) const {
    ThongTinBuuKien buuKien = {};
    if (!buuKienService.timBuuKienTheoMa(maBuuKien, buuKien)
        || (buuKien.maNguoiGui != maKhachHang
            && buuKien.maNguoiNhan != maKhachHang)) {
        cout << "Khong tim thay buu kien cua khach hang nay.\n";
        return;
    }

    hienThiThongTinBuuKien(buuKien, "THONG TIN BUU KIEN");

    ThongTinKhachHang khachGui = {};
    if (khachHangService.timKhachHangTheoMa(
            buuKien.maNguoiGui, khachGui)) {
        hienThiThongTinKhachHang(khachGui, "THONG TIN KHACH HANG GUI");
    } else {
        cout << "Khong tim thay thong tin khach hang gui.\n";
    }

    ThongTinKhachHang khachNhan = {};
    if (khachHangService.timKhachHangTheoMa(
            buuKien.maNguoiNhan, khachNhan)) {
        hienThiThongTinKhachHang(khachNhan, "THONG TIN KHACH HANG NHAN");
    } else {
        cout << "Khong tim thay thong tin khach hang nhan.\n";
    }
}

void CONSOLEUI::menuQuanLyBuuKien() {
    int luaChon = -1;
    while (true) {
        string dongLuaChon;
        cout << "\n=== QUAN LY BUU KIEN ===\n"
             << "1. Them buu kien\n"
             << "2. Cap nhat thong tin\n"
             << "3. Huy buu kien (giu lich su)\n"
             << "4. Xoa vinh vien\n"
             << "5. Tim kiem va thong ke\n"
             << "0. Quay lai\n"
             << "Lua chon: ";

        if (!getline(cin, dongLuaChon)) {
            return;
        }
        istringstream inputLuaChon(dongLuaChon);
        if (!(inputLuaChon >> luaChon)) {
            cout << "Lua chon khong hop le.\n";
            continue;
        }
        inputLuaChon >> ws;
        if (!inputLuaChon.eof()) {
            cout << "Lua chon khong hop le.\n";
            continue;
        }

        switch (luaChon) {
        case 1:
            themBuuKien();
            break;
        case 2:
            capNhatBuuKien();
            break;
        case 3:
            huyBuuKien();
            break;
        case 4:
            xoaBuuKien();
            break;
        case 5:
            menuTimKiemVaThongKe();
            break;
        case 0:
            return;
        default:
            cout << "Lua chon khong hop le.\n";
        }
    }
}

void CONSOLEUI::menuQuanLyKhachHang() {
    int luaChon = -1;
    while (true) {
        string dongLuaChon;
        cout << "\n=== QUAN LY KHACH HANG ===\n"
             << "1. Them khach hang\n"
             << "2. Cap nhat thong tin\n"
             << "3. Tim khach hang theo ma\n"
             << "4. Hien thi danh sach\n"
             << "5. Xoa khach hang\n"
             << "0. Quay lai\n"
             << "Lua chon: ";

        if (!getline(cin, dongLuaChon)) {
            return;
        }
        istringstream inputLuaChon(dongLuaChon);
        if (!(inputLuaChon >> luaChon)) {
            cout << "Lua chon khong hop le.\n";
            continue;
        }
        inputLuaChon >> ws;
        if (!inputLuaChon.eof()) {
            cout << "Lua chon khong hop le.\n";
            continue;
        }

        switch (luaChon) {
        case 1:
            themKhachHang();
            break;
        case 2:
            capNhatKhachHang();
            break;
        case 3:
            timKiemKhachHang();
            break;
        case 4:
            hienThiDanhSachKhachHang();
            break;
        case 5:
            xoaKhachHang();
            break;
        case 0:
            return;
        default:
            cout << "Lua chon khong hop le.\n";
        }
    }
}

void CONSOLEUI::menuQuanLyNhanVien() {
    int luaChon = -1;
    while (true) {
        string dongLuaChon;
        cout << "\n=== QUAN LY NHAN VIEN ===\n"
             << "1. Them nhan vien\n"
             << "2. Cap nhat thong tin\n"
             << "3. Tim nhan vien theo ma\n"
             << "4. Hien thi danh sach\n"
             << "5. Xoa nhan vien\n"
             << "0. Quay lai\n"
             << "Lua chon: ";

        if (!getline(cin, dongLuaChon)) {
            return;
        }
        istringstream inputLuaChon(dongLuaChon);
        if (!(inputLuaChon >> luaChon)) {
            cout << "Lua chon khong hop le.\n";
            continue;
        }
        inputLuaChon >> ws;
        if (!inputLuaChon.eof()) {
            cout << "Lua chon khong hop le.\n";
            continue;
        }

        switch (luaChon) {
        case 1:
            themNhanVien();
            break;
        case 2:
            capNhatNhanVien();
            break;
        case 3:
            timKiemNhanVien();
            break;
        case 4:
            hienThiDanhSachNhanVien();
            break;
        case 5:
            xoaNhanVien();
            break;
        case 0:
            return;
        default:
            cout << "Lua chon khong hop le.\n";
        }
    }
}

void CONSOLEUI::menuTaiKhoanCuaToi() {
    int luaChon = -1;
    while (true) {
        string dongLuaChon;
        cout << "\n=== TAI KHOAN CUA TOI ===\n"
             << "1. Xem thong tin tai khoan\n"
             << "2. Doi email va/hoac mat khau\n"
             << "0. Quay lai\n"
             << "Lua chon: ";

        if (!getline(cin, dongLuaChon)) {
            return;
        }
        istringstream inputLuaChon(dongLuaChon);
        if (!(inputLuaChon >> luaChon)) {
            cout << "Lua chon khong hop le.\n";
            continue;
        }
        inputLuaChon >> ws;
        if (!inputLuaChon.eof()) {
            cout << "Lua chon khong hop le.\n";
            continue;
        }

        if (luaChon == 0) {
            return;
        }
        if (luaChon == 1) {
            ThongTinNhanVien taiKhoan;
            if (!nhanVienService.timNhanVienTheoMa(
                    maNhanVienDangNhap, taiKhoan)) {
                cout << "Khong tim thay thong tin tai khoan.\n";
                continue;
            }
            cout << "Email: " << taiKhoan.email << '\n'
                 << "Mat khau: ******** "
                    "(chi luu dang hash, khong the xem mat khau goc).\n";
            continue;
        }
        if (luaChon == 2) {
            string matKhauHienTai;
            string emailMoi;
            string matKhauMoi;
            if (!nhapMatKhau(
                    "Nhap mat khau hien tai: ", matKhauHienTai)) {
                return;
            }
            cout << "Nhap email moi (Enter de giu nguyen): ";
            if (!getline(cin, emailMoi)
                || !nhapMatKhau(
                    "Nhap mat khau moi (Enter de giu nguyen): ",
                    matKhauMoi)) {
                return;
            }

            if (!matKhauMoi.empty()) {
                string xacNhanMatKhauMoi;
                if (!nhapMatKhau(
                        "Nhap lai mat khau moi: ",
                        xacNhanMatKhauMoi)) {
                    return;
                }
                if (matKhauMoi != xacNhanMatKhauMoi) {
                    cout << "Mat khau moi nhap lai khong khop.\n";
                    continue;
                }
            }

            switch (nhanVienService.capNhatTaiKhoanNhanVien(
                maNhanVienDangNhap,
                matKhauHienTai,
                emailMoi,
                matKhauMoi)) {
            case KetQuaCapNhatTaiKhoanNhanVien::THANH_CONG:
                cout << "Cap nhat tai khoan thanh cong.\n";
                break;
            case KetQuaCapNhatTaiKhoanNhanVien::
                NHAN_VIEN_KHONG_TIM_THAY:
                cout << "Khong tim thay tai khoan nhan vien.\n";
                break;
            case KetQuaCapNhatTaiKhoanNhanVien::
                MAT_KHAU_HIEN_TAI_KHONG_DUNG:
                cout << "Mat khau hien tai khong dung.\n";
                break;
            case KetQuaCapNhatTaiKhoanNhanVien::KHONG_CO_THAY_DOI:
                cout << "Ban chua nhap email hoac mat khau moi.\n";
                break;
            case KetQuaCapNhatTaiKhoanNhanVien::EMAIL_KHONG_HOP_LE:
                cout << "Email moi khong hop le.\n";
                break;
            case KetQuaCapNhatTaiKhoanNhanVien::EMAIL_DA_TON_TAI:
                cout << "Email moi da duoc su dung.\n";
                break;
            case KetQuaCapNhatTaiKhoanNhanVien::
                MAT_KHAU_MOI_KHONG_HOP_LE:
                cout << "Mat khau moi phai co tu 8 den 1024 ky tu.\n";
                break;
            case KetQuaCapNhatTaiKhoanNhanVien::LOI_LUU_TRU:
                cout << "Khong the cap nhat tai khoan.\n";
                break;
            }
            continue;
        }
        cout << "Lua chon khong hop le.\n";
    }
}

void CONSOLEUI::menuQuanLyTaiXe() {
    int luaChon = -1;
    while (true) {
        string dongLuaChon;
        cout << "\n=== QUAN LY TAI XE ===\n"
             << "1. Them tai xe\n"
             << "2. Cap nhat thong tin\n"
             << "3. Tim tai xe theo ma\n"
             << "4. Hien thi danh sach\n"
             << "5. Xoa tai xe\n"
             << "0. Quay lai\n"
             << "Lua chon: ";

        if (!getline(cin, dongLuaChon)) {
            return;
        }
        istringstream inputLuaChon(dongLuaChon);
        if (!(inputLuaChon >> luaChon)) {
            cout << "Lua chon khong hop le.\n";
            continue;
        }
        inputLuaChon >> ws;
        if (!inputLuaChon.eof()) {
            cout << "Lua chon khong hop le.\n";
            continue;
        }

        switch (luaChon) {
        case 1:
            themTaiXe();
            break;
        case 2:
            capNhatTaiXe();
            break;
        case 3:
            timKiemTaiXe();
            break;
        case 4:
            hienThiDanhSachTaiXe();
            break;
        case 5:
            xoaTaiXe();
            break;
        case 0:
            return;
        default:
            cout << "Lua chon khong hop le.\n";
        }
    }
}

void CONSOLEUI::menuQuanLyPhuongTien() {
    int luaChon = -1;
    while (true) {
        string dongLuaChon;
        cout << "\n=== QUAN LY PHUONG TIEN ===\n"
             << "1. Them phuong tien\n"
             << "2. Cap nhat thong tin\n"
             << "3. Tim phuong tien theo ma\n"
             << "4. Hien thi danh sach\n"
             << "5. Xoa phuong tien\n"
             << "0. Quay lai\n"
             << "Lua chon: ";

        if (!getline(cin, dongLuaChon)) {
            return;
        }
        istringstream inputLuaChon(dongLuaChon);
        if (!(inputLuaChon >> luaChon)) {
            cout << "Lua chon khong hop le.\n";
            continue;
        }
        inputLuaChon >> ws;
        if (!inputLuaChon.eof()) {
            cout << "Lua chon khong hop le.\n";
            continue;
        }

        switch (luaChon) {
        case 1:
            themPhuongTien();
            break;
        case 2:
            capNhatPhuongTien();
            break;
        case 3:
            timKiemPhuongTien();
            break;
        case 4:
            hienThiDanhSachPhuongTien();
            break;
        case 5:
            xoaPhuongTien();
            break;
        case 0:
            return;
        default:
            cout << "Lua chon khong hop le.\n";
        }
    }
}

void CONSOLEUI::menuQuanLyChuyenXe() {
    int luaChon = -1;
    while (true) {
        string dongLuaChon;
        cout << "\n=== QUAN LY CHUYEN XE ===\n"
             << "1. Them chuyen xe\n"
             << "2. Cap nhat thong tin\n"
             << "3. Tim chuyen xe theo ma tai xe va ma phuong tien\n"
             << "4. Hien thi danh sach\n"
             << "5. Xoa chuyen xe\n"
             << "0. Quay lai\n"
             << "Lua chon: ";

        if (!getline(cin, dongLuaChon)) {
            return;
        }
        istringstream inputLuaChon(dongLuaChon);
        if (!(inputLuaChon >> luaChon)) {
            cout << "Lua chon khong hop le.\n";
            continue;
        }
        inputLuaChon >> ws;
        if (!inputLuaChon.eof()) {
            cout << "Lua chon khong hop le.\n";
            continue;
        }

        switch (luaChon) {
        case 1:
            themChuyenXe();
            break;
        case 2:
            capNhatChuyenXe();
            break;
        case 3:
            timKiemChuyenXe();
            break;
        case 4:
            hienThiDanhSachChuyenXe();
            break;
        case 5:
            xoaChuyenXe();
            break;
        case 0:
            return;
        default:
            cout << "Lua chon khong hop le.\n";
        }
    }
}

void CONSOLEUI::menuTimKiemVaThongKe() {
    int luaChon = -1;
    while (true) {
        string dongLuaChon;
        cout << "\n=== TIM KIEM VA THONG KE ===\n"
             << "1. Tim buu kien theo ma\n"
             << "2. Hien thi tat ca buu kien\n"
             << "3. Loc theo trang thai\n"
             << "4. Loc theo loai\n"
             << "5. Thong ke theo trang thai va loai\n"
             << "0. Quay lai\n"
             << "Lua chon: ";

        if (!getline(cin, dongLuaChon)) {
            return;
        }
        istringstream inputLuaChon(dongLuaChon);
        if (!(inputLuaChon >> luaChon)) {
            cout << "Lua chon khong hop le.\n";
            continue;
        }
        inputLuaChon >> ws;
        if (!inputLuaChon.eof()) {
            cout << "Lua chon khong hop le.\n";
            continue;
        }

        switch (luaChon) {
        case 1:
            timKiemBuuKien();
            break;
        case 2:
            hienThiDanhSach();
            break;
        case 3:
            locTheoTrangThai();
            break;
        case 4:
            locTheoLoai();
            break;
        case 5:
            thongKe();
            break;
        case 0:
            return;
        default:
            cout << "Lua chon khong hop le.\n";
        }
    }
}

void CONSOLEUI::themBuuKien() {
    ThongTinBuuKien thongTin;

    if (!nhapThongTinBuuKien(thongTin)) return;

    switch (buuKienService.themBuuKien(thongTin)) {
    case KetQuaThemBuuKien::THANH_CONG:
        cout << "Them buu kien thanh cong. Ma buu kien: "
             << thongTin.maBuuKien << '\n';
        break;
    case KetQuaThemBuuKien::MA_TRONG:
        cout << "Ma buu kien khong duoc de trong.\n";
        break;
    case KetQuaThemBuuKien::MA_DA_TON_TAI:
        cout << "Ma buu kien da ton tai.\n";
        break;
    case KetQuaThemBuuKien::LOAI_KHONG_HOP_LE:
        cout << "Loai buu kien khong hop le.\n";
        break;
    case KetQuaThemBuuKien::TRANG_THAI_KHONG_HOP_LE:
        cout << "Trang thai buu kien khong hop le.\n";
        break;
    case KetQuaThemBuuKien::LOI_LUU_TRU:
        cout << "Khong the luu buu kien.\n";
        break;
    }
}

void CONSOLEUI::timKiemBuuKien() const {
    string maBuuKien;
    cout << "Nhap ma buu kien can tim: ";
    if (!getline(cin, maBuuKien)) {
        return;
    }
    if (maBuuKien.empty()) {
        cout << "Ma buu kien khong duoc de trong.\n";
        return;
    }

    ThongTinBuuKien ketQua;
    if (!buuKienService.timBuuKienTheoMa(maBuuKien, ketQua)) {
        cout << "Khong tim thay buu kien co ma " << maBuuKien << ".\n";
        return;
    }

    hienThiThongTinBuuKien(ketQua, "KET QUA TIM KIEM");
}

void CONSOLEUI::capNhatBuuKien() {
    string maBuuKien;
    cout << "Nhap ma buu kien can cap nhat: ";
    if (!getline(cin, maBuuKien)) {
        return;
    }
    if (maBuuKien.empty()) {
        cout << "Ma buu kien khong duoc de trong.\n";
        return;
    }

    ThongTinBuuKien thongTin;
    if (!buuKienService.timBuuKienTheoMa(maBuuKien, thongTin)) {
        cout << "Khong tim thay buu kien co ma " << maBuuKien << ".\n";
        return;
    }

    hienThiThongTinBuuKien(thongTin, "THONG TIN HIEN TAI");
    cout << "Nhap thong tin moi (ma buu kien se duoc giu nguyen):\n";
    if (!nhapThongTinBuuKien(thongTin)) {
        return;
    }

    switch (buuKienService.capNhatBuuKien(maBuuKien, thongTin)) {
    case KetQuaCapNhatBuuKien::THANH_CONG:
        cout << "Cap nhat buu kien thanh cong.\n";
        break;
    case KetQuaCapNhatBuuKien::KHONG_TIM_THAY:
        cout << "Khong tim thay buu kien de cap nhat.\n";
        break;
    case KetQuaCapNhatBuuKien::LOAI_KHONG_HOP_LE:
        cout << "Loai buu kien khong hop le.\n";
        break;
    case KetQuaCapNhatBuuKien::TRANG_THAI_KHONG_HOP_LE:
        cout << "Trang thai buu kien khong hop le.\n";
        break;
    case KetQuaCapNhatBuuKien::LOI_LUU_TRU:
        cout << "Khong the cap nhat buu kien.\n";
        break;
    }
}

void CONSOLEUI::huyBuuKien() {
    string maBuuKien;
    cout << "Nhap ma buu kien can huy: ";
    if (!getline(cin, maBuuKien)) {
        return;
    }
    if (maBuuKien.empty()) {
        cout << "Ma buu kien khong duoc de trong.\n";
        return;
    }

    switch (buuKienService.huyBuuKien(maBuuKien)) {
    case KetQuaXuLyBuuKien::THANH_CONG:
        cout << "Da huy buu kien; thong tin va lich su duoc giu lai.\n";
        break;
    case KetQuaXuLyBuuKien::KHONG_TIM_THAY:
        cout << "Khong tim thay buu kien co ma " << maBuuKien << ".\n";
        break;
    case KetQuaXuLyBuuKien::DA_HUY:
        cout << "Buu kien nay da duoc huy truoc do.\n";
        break;
    case KetQuaXuLyBuuKien::LOI_LUU_TRU:
        cout << "Khong the cap nhat trang thai buu kien.\n";
        break;
    }
}

void CONSOLEUI::xoaBuuKien() {
    string maBuuKien;
    cout << "Nhap ma buu kien can xoa vinh vien: ";
    if (!getline(cin, maBuuKien)) {
        return;
    }
    if (maBuuKien.empty()) {
        cout << "Ma buu kien khong duoc de trong.\n";
        return;
    }

    ThongTinBuuKien thongTin;
    if (!buuKienService.timBuuKienTheoMa(maBuuKien, thongTin)) {
        cout << "Khong tim thay buu kien co ma " << maBuuKien << ".\n";
        return;
    }
    hienThiThongTinBuuKien(thongTin, "BUU KIEN SE BI XOA VINH VIEN");

    string xacNhan;
    cout << "Nhap XOA de xac nhan xoa vinh vien: ";
    if (!getline(cin, xacNhan) || xacNhan != "XOA") {
        cout << "Da huy thao tac xoa.\n";
        return;
    }

    switch (buuKienService.xoaBuuKien(maBuuKien)) {
    case KetQuaXuLyBuuKien::THANH_CONG:
        cout << "Da xoa vinh vien buu kien.\n";
        break;
    case KetQuaXuLyBuuKien::KHONG_TIM_THAY:
        cout << "Khong tim thay buu kien co ma " << maBuuKien << ".\n";
        break;
    case KetQuaXuLyBuuKien::DA_HUY:
        break;
    case KetQuaXuLyBuuKien::LOI_LUU_TRU:
        cout << "Khong the xoa buu kien.\n";
        break;
    }
}

void CONSOLEUI::hienThiDanhSach() const {
    const vector<ThongTinBuuKien> danhSach =
        buuKienService.layDanhSachBuuKien();
    hienThiDanhSachBuuKien(danhSach, "DANH SACH BUU KIEN");
}

void CONSOLEUI::locTheoTrangThai() const {
    string trangThai;
    cout << "Nhap trang thai can loc: ";
    if (!getline(cin, trangThai)) {
        return;
    }

    const string tieuChi = chuanHoaTieuChi(trangThai);
    if (tieuChi.empty()) {
        cout << "Trang thai khong duoc de trong.\n";
        return;
    }

    vector<ThongTinBuuKien> ketQua;
    for (const ThongTinBuuKien& buuKien :
         buuKienService.layDanhSachBuuKien()) {
        if (chuanHoaTieuChi(buuKien.trangThai) == tieuChi) {
            ketQua.push_back(buuKien);
        }
    }
    hienThiDanhSachBuuKien(
        ketQua, "KET QUA LOC TRANG THAI " + trangThai);
}

void CONSOLEUI::locTheoLoai() const {
    string loai;
    cout << "Nhap loai can loc (BINH_THUONG, HOA_TOC, NHANH): ";
    if (!getline(cin, loai)) {
        return;
    }

    const string tieuChi = chuanHoaTieuChi(loai);
    if (tieuChi != "BINH_THUONG"
        && tieuChi != "HOA_TOC"
        && tieuChi != "NHANH") {
        cout << "Loai buu kien khong hop le.\n";
        return;
    }

    vector<ThongTinBuuKien> ketQua;
    for (const ThongTinBuuKien& buuKien :
         buuKienService.layDanhSachBuuKien()) {
        if (chuanHoaTieuChi(buuKien.loaiBuuKien) == tieuChi) {
            ketQua.push_back(buuKien);
        }
    }
    hienThiDanhSachBuuKien(ketQua, "KET QUA LOC LOAI " + tieuChi);
}

void CONSOLEUI::thongKe() const {
    const vector<ThongTinBuuKien> danhSach =
        buuKienService.layDanhSachBuuKien();
    map<string, size_t> theoTrangThai;
    map<string, size_t> theoLoai;

    for (const ThongTinBuuKien& buuKien : danhSach) {
        const string trangThai = chuanHoaTieuChi(buuKien.trangThai);
        const string loai = chuanHoaTieuChi(buuKien.loaiBuuKien);
        ++theoTrangThai[trangThai.empty() ? "CHUA_CAP_NHAT" : trangThai];
        ++theoLoai[loai.empty() ? "CHUA_PHAN_LOAI" : loai];
    }

    cout << "\n=== THONG KE BUU KIEN ===\n"
         << "Tong so buu kien: " << danhSach.size() << '\n'
         << "Theo trang thai:\n";
    for (const auto& thongKeTrangThai : theoTrangThai) {
        cout << "  " << thongKeTrangThai.first << ": "
             << thongKeTrangThai.second << '\n';
    }

    cout << "Theo loai:\n";
    for (const auto& thongKeLoai : theoLoai) {
        cout << "  " << thongKeLoai.first << ": "
             << thongKeLoai.second << '\n';
    }
}

void CONSOLEUI::themKhachHang() {
    ThongTinKhachHang thongTin;
    if (!nhapThongTinKhachHang(thongTin)) {
        return;
    }

    switch (khachHangService.themKhachHang(thongTin)) {
    case KetQuaThemKhachHang::THANH_CONG:
        cout << "Them khach hang thanh cong. Ma khach hang: "
             << thongTin.maKhachHang << '\n';
        break;
    case KetQuaThemKhachHang::MA_TRONG:
        cout << "Khong tao duoc ma khach hang.\n";
        break;
    case KetQuaThemKhachHang::LOI_LUU_TRU:
        cout << "Khong the luu khach hang.\n";
        break;
    }
}

void CONSOLEUI::timKiemKhachHang() const {
    string maKhachHang;
    cout << "Nhap ma khach hang can tim: ";
    if (!getline(cin, maKhachHang)) {
        return;
    }
    if (maKhachHang.empty()) {
        cout << "Ma khach hang khong duoc de trong.\n";
        return;
    }

    ThongTinKhachHang ketQua;
    if (!khachHangService.timKhachHangTheoMa(maKhachHang, ketQua)) {
        cout << "Khong tim thay khach hang co ma "
             << maKhachHang << ".\n";
        return;
    }

    hienThiThongTinKhachHang(ketQua, "KET QUA TIM KIEM");
}

void CONSOLEUI::capNhatKhachHang() {
    string maKhachHang;
    cout << "Nhap ma khach hang can cap nhat: ";
    if (!getline(cin, maKhachHang)) {
        return;
    }
    if (maKhachHang.empty()) {
        cout << "Ma khach hang khong duoc de trong.\n";
        return;
    }

    ThongTinKhachHang thongTin;
    if (!khachHangService.timKhachHangTheoMa(maKhachHang, thongTin)) {
        cout << "Khong tim thay khach hang co ma "
             << maKhachHang << ".\n";
        return;
    }

    hienThiThongTinKhachHang(thongTin, "THONG TIN HIEN TAI");
    cout << "Nhap thong tin moi (ma khach hang se duoc giu nguyen):\n";
    if (!nhapThongTinKhachHang(thongTin)) {
        return;
    }

    switch (khachHangService.capNhatKhachHang(maKhachHang, thongTin)) {
    case KetQuaCapNhatKhachHang::THANH_CONG:
        cout << "Cap nhat khach hang thanh cong.\n";
        break;
    case KetQuaCapNhatKhachHang::KHONG_TIM_THAY:
        cout << "Khong tim thay khach hang de cap nhat.\n";
        break;
    case KetQuaCapNhatKhachHang::LOI_LUU_TRU:
        cout << "Khong the cap nhat khach hang.\n";
        break;
    }
}

void CONSOLEUI::xoaKhachHang() {
    string maKhachHang;
    cout << "Nhap ma khach hang can xoa: ";
    if (!getline(cin, maKhachHang)) {
        return;
    }
    if (maKhachHang.empty()) {
        cout << "Ma khach hang khong duoc de trong.\n";
        return;
    }

    ThongTinKhachHang thongTin;
    if (!khachHangService.timKhachHangTheoMa(maKhachHang, thongTin)) {
        cout << "Khong tim thay khach hang co ma "
             << maKhachHang << ".\n";
        return;
    }
    hienThiThongTinKhachHang(thongTin, "KHACH HANG SE BI XOA");

    string xacNhan;
    cout << "Nhap XOA de xac nhan xoa khach hang: ";
    if (!getline(cin, xacNhan) || xacNhan != "XOA") {
        cout << "Da huy thao tac xoa.\n";
        return;
    }

    switch (khachHangService.xoaKhachHang(maKhachHang)) {
    case KetQuaXuLyKhachHang::THANH_CONG:
        cout << "Da xoa khach hang.\n";
        break;
    case KetQuaXuLyKhachHang::KHONG_TIM_THAY:
        cout << "Khong tim thay khach hang de xoa.\n";
        break;
    case KetQuaXuLyKhachHang::LOI_LUU_TRU:
        cout << "Khong the xoa khach hang.\n";
        break;
    }
}

void CONSOLEUI::hienThiDanhSachKhachHang() const {
    inDanhSachKhachHang(khachHangService.layDanhSachKhachHang());
}

void CONSOLEUI::themNhanVien() {
    ThongTinNhanVien thongTin;
    if (!nhapThongTinNhanVien(thongTin)) {
        return;
    }

    switch (nhanVienService.themNhanVien(thongTin)) {
    case KetQuaThemNhanVien::THANH_CONG:
        cout << "Them nhan vien thanh cong. Ma nhan vien: "
             << thongTin.maNhanVien
             << "\nMat khau mac dinh: 123456\n";
        break;
    case KetQuaThemNhanVien::MA_TRONG:
        cout << "Khong tao duoc ma nhan vien.\n";
        break;
    case KetQuaThemNhanVien::EMAIL_KHONG_HOP_LE:
        cout << "Email khong hop le.\n";
        break;
    case KetQuaThemNhanVien::EMAIL_DA_TON_TAI:
        cout << "Email da duoc su dung.\n";
        break;
    case KetQuaThemNhanVien::LOI_LUU_TRU:
        cout << "Khong the luu nhan vien.\n";
        break;
    }
}

void CONSOLEUI::timKiemNhanVien() const {
    string maNhanVien;
    cout << "Nhap ma nhan vien can tim: ";
    if (!getline(cin, maNhanVien)) {
        return;
    }
    if (maNhanVien.empty()) {
        cout << "Ma nhan vien khong duoc de trong.\n";
        return;
    }

    ThongTinNhanVien ketQua;
    if (!nhanVienService.timNhanVienTheoMa(maNhanVien, ketQua)) {
        cout << "Khong tim thay nhan vien co ma "
             << maNhanVien << ".\n";
        return;
    }

    hienThiThongTinNhanVien(ketQua, "KET QUA TIM KIEM");
}

void CONSOLEUI::capNhatNhanVien() {
    string maNhanVien;
    cout << "Nhap ma nhan vien can cap nhat: ";
    if (!getline(cin, maNhanVien)) {
        return;
    }
    if (maNhanVien.empty()) {
        cout << "Ma nhan vien khong duoc de trong.\n";
        return;
    }

    ThongTinNhanVien thongTin;
    if (!nhanVienService.timNhanVienTheoMa(maNhanVien, thongTin)) {
        cout << "Khong tim thay nhan vien co ma "
             << maNhanVien << ".\n";
        return;
    }

    hienThiThongTinNhanVien(thongTin, "THONG TIN HIEN TAI");
    cout << "Nhap thong tin moi (ma nhan vien se duoc giu nguyen):\n";
    if (!nhapThongTinNhanVien(thongTin)) {
        return;
    }

    string matKhauMoi;
    if (!nhapMatKhau(
            "Mat khau moi (Enter de giu mat khau hien tai): ",
            matKhauMoi)) {
        return;
    }
    if (!matKhauMoi.empty()) {
        string xacNhanMatKhauMoi;
        if (!nhapMatKhau(
                "Nhap lai mat khau moi: ",
                xacNhanMatKhauMoi)) {
            return;
        }
        if (matKhauMoi != xacNhanMatKhauMoi) {
            cout << "Mat khau moi nhap lai khong khop.\n";
            return;
        }
    }

    switch (nhanVienService.capNhatNhanVien(
        maNhanVien, thongTin, matKhauMoi)) {
    case KetQuaCapNhatNhanVien::THANH_CONG:
        cout << "Cap nhat nhan vien thanh cong.\n";
        break;
    case KetQuaCapNhatNhanVien::KHONG_TIM_THAY:
        cout << "Khong tim thay nhan vien de cap nhat.\n";
        break;
    case KetQuaCapNhatNhanVien::EMAIL_KHONG_HOP_LE:
        cout << "Email khong hop le.\n";
        break;
    case KetQuaCapNhatNhanVien::EMAIL_DA_TON_TAI:
        cout << "Email da duoc su dung.\n";
        break;
    case KetQuaCapNhatNhanVien::MAT_KHAU_MOI_KHONG_HOP_LE:
        cout << "Mat khau moi phai co tu 8 den 1024 ky tu.\n";
        break;
    case KetQuaCapNhatNhanVien::LOI_LUU_TRU:
        cout << "Khong the cap nhat nhan vien.\n";
        break;
    }
}

void CONSOLEUI::xoaNhanVien() {
    string maNhanVien;
    cout << "Nhap ma nhan vien can xoa: ";
    if (!getline(cin, maNhanVien)) {
        return;
    }
    if (maNhanVien.empty()) {
        cout << "Ma nhan vien khong duoc de trong.\n";
        return;
    }

    ThongTinNhanVien thongTin;
    if (!nhanVienService.timNhanVienTheoMa(maNhanVien, thongTin)) {
        cout << "Khong tim thay nhan vien co ma "
             << maNhanVien << ".\n";
        return;
    }
    hienThiThongTinNhanVien(thongTin, "NHAN VIEN SE BI XOA");

    string xacNhan;
    cout << "Nhap XOA de xac nhan xoa nhan vien: ";
    if (!getline(cin, xacNhan) || xacNhan != "XOA") {
        cout << "Da huy thao tac xoa.\n";
        return;
    }

    switch (nhanVienService.xoaNhanVien(maNhanVien)) {
    case KetQuaXuLyNhanVien::THANH_CONG:
        cout << "Da xoa nhan vien.\n";
        break;
    case KetQuaXuLyNhanVien::KHONG_TIM_THAY:
        cout << "Khong tim thay nhan vien de xoa.\n";
        break;
    case KetQuaXuLyNhanVien::LOI_LUU_TRU:
        cout << "Khong the xoa nhan vien.\n";
        break;
    }
}

void CONSOLEUI::hienThiDanhSachNhanVien() const {
    inDanhSachNhanVien(nhanVienService.layDanhSachNhanVien());
}

void CONSOLEUI::themTaiXe() {
    ThongTinTaiXe thongTin;
    if (!nhapThongTinTaiXe(thongTin)) {
        return;
    }

    switch (taiXeService.themTaiXe(thongTin)) {
    case KetQuaThemTaiXe::THANH_CONG:
        cout << "Them tai xe thanh cong. Ma tai xe: "
             << thongTin.maTaiXe << '\n';
        break;
    case KetQuaThemTaiXe::MA_TRONG:
        cout << "Khong tao duoc ma tai xe.\n";
        break;
    case KetQuaThemTaiXe::LOI_LUU_TRU:
        cout << "Khong the luu tai xe.\n";
        break;
    }
}

void CONSOLEUI::timKiemTaiXe() const {
    string maTaiXe;
    cout << "Nhap ma tai xe can tim: ";
    if (!getline(cin, maTaiXe)) {
        return;
    }
    if (maTaiXe.empty()) {
        cout << "Ma tai xe khong duoc de trong.\n";
        return;
    }

    ThongTinTaiXe ketQua;
    if (!taiXeService.timTaiXeTheoMa(maTaiXe, ketQua)) {
        cout << "Khong tim thay tai xe co ma "
             << maTaiXe << ".\n";
        return;
    }

    hienThiThongTinTaiXe(ketQua, "KET QUA TIM KIEM");
}

void CONSOLEUI::capNhatTaiXe() {
    string maTaiXe;
    cout << "Nhap ma tai xe can cap nhat: ";
    if (!getline(cin, maTaiXe)) {
        return;
    }
    if (maTaiXe.empty()) {
        cout << "Ma tai xe khong duoc de trong.\n";
        return;
    }

    ThongTinTaiXe thongTin;
    if (!taiXeService.timTaiXeTheoMa(maTaiXe, thongTin)) {
        cout << "Khong tim thay tai xe co ma "
             << maTaiXe << ".\n";
        return;
    }

    hienThiThongTinTaiXe(thongTin, "THONG TIN HIEN TAI");
    cout << "Nhap thong tin moi (ma tai xe se duoc giu nguyen):\n";
    if (!nhapThongTinTaiXe(thongTin)) {
        return;
    }

    switch (taiXeService.capNhatTaiXe(maTaiXe, thongTin)) {
    case KetQuaCapNhatTaiXe::THANH_CONG:
        cout << "Cap nhat tai xe thanh cong.\n";
        break;
    case KetQuaCapNhatTaiXe::KHONG_TIM_THAY:
        cout << "Khong tim thay tai xe de cap nhat.\n";
        break;
    case KetQuaCapNhatTaiXe::LOI_LUU_TRU:
        cout << "Khong the cap nhat tai xe.\n";
        break;
    }
}

void CONSOLEUI::xoaTaiXe() {
    string maTaiXe;
    cout << "Nhap ma tai xe can xoa: ";
    if (!getline(cin, maTaiXe)) {
        return;
    }
    if (maTaiXe.empty()) {
        cout << "Ma tai xe khong duoc de trong.\n";
        return;
    }

    ThongTinTaiXe thongTin;
    if (!taiXeService.timTaiXeTheoMa(maTaiXe, thongTin)) {
        cout << "Khong tim thay tai xe co ma "
             << maTaiXe << ".\n";
        return;
    }
    hienThiThongTinTaiXe(thongTin, "TAI XE SE BI XOA");

    string xacNhan;
    cout << "Nhap XOA de xac nhan xoa tai xe: ";
    if (!getline(cin, xacNhan) || xacNhan != "XOA") {
        cout << "Da huy thao tac xoa.\n";
        return;
    }

    switch (taiXeService.xoaTaiXe(maTaiXe)) {
    case KetQuaXuLyTaiXe::THANH_CONG:
        cout << "Da xoa tai xe.\n";
        break;
    case KetQuaXuLyTaiXe::KHONG_TIM_THAY:
        cout << "Khong tim thay tai xe de xoa.\n";
        break;
    case KetQuaXuLyTaiXe::LOI_LUU_TRU:
        cout << "Khong the xoa tai xe.\n";
        break;
    }
}

void CONSOLEUI::hienThiDanhSachTaiXe() const {
    inDanhSachTaiXe(taiXeService.layDanhSachTaiXe());
}

void CONSOLEUI::themPhuongTien() {
    ThongTinPhuongTien thongTin = {};
    if (!nhapThongTinPhuongTien(thongTin)) {
        return;
    }

    switch (phuongTienService.themPhuongTien(thongTin)) {
    case KetQuaThemPhuongTien::THANH_CONG:
        cout << "Them phuong tien thanh cong. Ma phuong tien: "
             << thongTin.maPhuongTien << '\n';
        break;
    case KetQuaThemPhuongTien::MA_TRONG:
        cout << "Khong tao duoc ma phuong tien.\n";
        break;
    case KetQuaThemPhuongTien::LOI_LUU_TRU:
        cout << "Khong the luu phuong tien.\n";
        break;
    }
}

void CONSOLEUI::timKiemPhuongTien() const {
    string maPhuongTien;
    cout << "Nhap ma phuong tien can tim: ";
    if (!getline(cin, maPhuongTien)) {
        return;
    }
    if (maPhuongTien.empty()) {
        cout << "Ma phuong tien khong duoc de trong.\n";
        return;
    }

    ThongTinPhuongTien ketQua = {};
    if (!phuongTienService.timPhuongTienTheoMa(maPhuongTien, ketQua)) {
        cout << "Khong tim thay phuong tien co ma "
             << maPhuongTien << ".\n";
        return;
    }

    hienThiThongTinPhuongTien(ketQua, "KET QUA TIM KIEM");
}

void CONSOLEUI::capNhatPhuongTien() {
    string maPhuongTien;
    cout << "Nhap ma phuong tien can cap nhat: ";
    if (!getline(cin, maPhuongTien)) {
        return;
    }
    if (maPhuongTien.empty()) {
        cout << "Ma phuong tien khong duoc de trong.\n";
        return;
    }

    ThongTinPhuongTien thongTin = {};
    if (!phuongTienService.timPhuongTienTheoMa(
            maPhuongTien, thongTin)) {
        cout << "Khong tim thay phuong tien co ma "
             << maPhuongTien << ".\n";
        return;
    }

    hienThiThongTinPhuongTien(thongTin, "THONG TIN HIEN TAI");
    cout << "Nhap thong tin moi (ma phuong tien se duoc giu nguyen):\n";
    if (!nhapThongTinPhuongTien(thongTin)) {
        return;
    }

    switch (phuongTienService.capNhatPhuongTien(
        maPhuongTien, thongTin)) {
    case KetQuaCapNhatPhuongTien::THANH_CONG:
        cout << "Cap nhat phuong tien thanh cong.\n";
        break;
    case KetQuaCapNhatPhuongTien::KHONG_TIM_THAY:
        cout << "Khong tim thay phuong tien de cap nhat.\n";
        break;
    case KetQuaCapNhatPhuongTien::LOI_LUU_TRU:
        cout << "Khong the cap nhat phuong tien.\n";
        break;
    }
}

void CONSOLEUI::xoaPhuongTien() {
    string maPhuongTien;
    cout << "Nhap ma phuong tien can xoa: ";
    if (!getline(cin, maPhuongTien)) {
        return;
    }
    if (maPhuongTien.empty()) {
        cout << "Ma phuong tien khong duoc de trong.\n";
        return;
    }

    ThongTinPhuongTien thongTin = {};
    if (!phuongTienService.timPhuongTienTheoMa(
            maPhuongTien, thongTin)) {
        cout << "Khong tim thay phuong tien co ma "
             << maPhuongTien << ".\n";
        return;
    }
    hienThiThongTinPhuongTien(thongTin, "PHUONG TIEN SE BI XOA");

    string xacNhan;
    cout << "Nhap XOA de xac nhan xoa phuong tien: ";
    if (!getline(cin, xacNhan) || xacNhan != "XOA") {
        cout << "Da huy thao tac xoa.\n";
        return;
    }

    switch (phuongTienService.xoaPhuongTien(maPhuongTien)) {
    case KetQuaXuLyPhuongTien::THANH_CONG:
        cout << "Da xoa phuong tien.\n";
        break;
    case KetQuaXuLyPhuongTien::KHONG_TIM_THAY:
        cout << "Khong tim thay phuong tien de xoa.\n";
        break;
    case KetQuaXuLyPhuongTien::LOI_LUU_TRU:
        cout << "Khong the xoa phuong tien.\n";
        break;
    }
}

void CONSOLEUI::hienThiDanhSachPhuongTien() const {
    inDanhSachPhuongTien(
        phuongTienService.layDanhSachPhuongTien());
}

void CONSOLEUI::themChuyenXe() {
    ThongTinChuyenXe thongTin = {};
    if (!nhapThongTinChuyenXe(thongTin, true)) {
        return;
    }

    switch (chuyenXeService.themChuyenXe(thongTin)) {
    case KetQuaThemChuyenXe::THANH_CONG:
        cout << "Them chuyen xe thanh cong.\n";
        break;
    case KetQuaThemChuyenXe::MA_CHUYEN_TRONG:
        cout << "Ma chuyen khong duoc de trong.\n";
        break;
    case KetQuaThemChuyenXe::MA_TAI_XE_TRONG:
        cout << "Ma tai xe khong duoc de trong.\n";
        break;
    case KetQuaThemChuyenXe::MA_PHUONG_TIEN_TRONG:
        cout << "Ma phuong tien khong duoc de trong.\n";
        break;
    case KetQuaThemChuyenXe::DA_TON_TAI:
        cout << "Da ton tai chuyen xe voi ma tai xe va ma phuong tien nay.\n";
        break;
    case KetQuaThemChuyenXe::LOI_LUU_TRU:
        cout << "Khong the luu chuyen xe.\n";
        break;
    }
}

void CONSOLEUI::timKiemChuyenXe() const {
    string maTaiXe;
    string maPhuongTien;
    cout << "Nhap ma tai xe: ";
    if (!getline(cin, maTaiXe)) {
        return;
    }
    cout << "Nhap ma phuong tien: ";
    if (!getline(cin, maPhuongTien)) {
        return;
    }
    if (maTaiXe.empty() || maPhuongTien.empty()) {
        cout << "Ma tai xe va ma phuong tien khong duoc de trong.\n";
        return;
    }

    ThongTinChuyenXe ketQua = {};
    if (!chuyenXeService.timChuyenXe(
            maTaiXe, maPhuongTien, ketQua)) {
        cout << "Khong tim thay chuyen xe voi ma tai xe "
             << maTaiXe << " va ma phuong tien "
             << maPhuongTien << ".\n";
        return;
    }

    hienThiThongTinChuyenXe(ketQua, "KET QUA TIM KIEM");
}

void CONSOLEUI::capNhatChuyenXe() {
    string maTaiXe;
    string maPhuongTien;
    cout << "Nhap ma tai xe cua chuyen xe can cap nhat: ";
    if (!getline(cin, maTaiXe)) {
        return;
    }
    cout << "Nhap ma phuong tien cua chuyen xe can cap nhat: ";
    if (!getline(cin, maPhuongTien)) {
        return;
    }
    if (maTaiXe.empty() || maPhuongTien.empty()) {
        cout << "Ma tai xe va ma phuong tien khong duoc de trong.\n";
        return;
    }

    ThongTinChuyenXe thongTin = {};
    if (!chuyenXeService.timChuyenXe(
            maTaiXe, maPhuongTien, thongTin)) {
        cout << "Khong tim thay chuyen xe can cap nhat.\n";
        return;
    }

    hienThiThongTinChuyenXe(thongTin, "THONG TIN HIEN TAI");
    cout << "Nhap thong tin moi (ma tai xe va ma phuong tien "
            "se duoc giu nguyen):\n";
    if (!nhapThongTinChuyenXe(thongTin, false)) {
        return;
    }

    switch (chuyenXeService.capNhatChuyenXe(
        maTaiXe, maPhuongTien, thongTin)) {
    case KetQuaCapNhatChuyenXe::THANH_CONG:
        cout << "Cap nhat chuyen xe thanh cong.\n";
        break;
    case KetQuaCapNhatChuyenXe::KHONG_TIM_THAY:
        cout << "Khong tim thay chuyen xe de cap nhat.\n";
        break;
    case KetQuaCapNhatChuyenXe::LOI_LUU_TRU:
        cout << "Khong the cap nhat chuyen xe.\n";
        break;
    }
}

void CONSOLEUI::xoaChuyenXe() {
    string maTaiXe;
    string maPhuongTien;
    cout << "Nhap ma tai xe cua chuyen xe can xoa: ";
    if (!getline(cin, maTaiXe)) {
        return;
    }
    cout << "Nhap ma phuong tien cua chuyen xe can xoa: ";
    if (!getline(cin, maPhuongTien)) {
        return;
    }
    if (maTaiXe.empty() || maPhuongTien.empty()) {
        cout << "Ma tai xe va ma phuong tien khong duoc de trong.\n";
        return;
    }

    ThongTinChuyenXe thongTin = {};
    if (!chuyenXeService.timChuyenXe(
            maTaiXe, maPhuongTien, thongTin)) {
        cout << "Khong tim thay chuyen xe can xoa.\n";
        return;
    }
    hienThiThongTinChuyenXe(thongTin, "CHUYEN XE SE BI XOA");

    string xacNhan;
    cout << "Nhap XOA de xac nhan xoa chuyen xe: ";
    if (!getline(cin, xacNhan) || xacNhan != "XOA") {
        cout << "Da huy thao tac xoa.\n";
        return;
    }

    switch (chuyenXeService.xoaChuyenXe(maTaiXe, maPhuongTien)) {
    case KetQuaXuLyChuyenXe::THANH_CONG:
        cout << "Da xoa chuyen xe.\n";
        break;
    case KetQuaXuLyChuyenXe::KHONG_TIM_THAY:
        cout << "Khong tim thay chuyen xe de xoa.\n";
        break;
    case KetQuaXuLyChuyenXe::LOI_LUU_TRU:
        cout << "Khong the xoa chuyen xe.\n";
        break;
    }
}

void CONSOLEUI::hienThiDanhSachChuyenXe() const {
    inDanhSachChuyenXe(chuyenXeService.layDanhSachChuyenXe());
}
