#include<iostream>
#include<string>
#include<iomanip>
#include <fstream>
#include <sstream>
#include<vector> 
using namespace std;
#define MAX_NHANVIEN 100
class Nguoi {
	private:
	string hoTen, sdt, diaChi;
	public:
	Nguoi(){
		hoTen=sdt=diaChi=" ";
	} 
	Nguoi(string hoTen, string sdt, string diaChi){
		this->hoTen=hoTen;
		this->sdt=sdt;
		this->diaChi=diaChi; 
	} 
	string gethoTen() const {
		return this->hoTen; 
	} 
	string getsdt() const {
		return this->sdt; 
	} 
	string getdiaChi() const {
		return this->diaChi; 
	} 
	virtual void nhap(){
        cout<<"\nNhap ho ten: ";
		getline(cin, hoTen);
        cout<<"\nNhap so dien thoai: ";
        getline(cin, sdt);
        cout<<"\nNhap dia chi: ";
        getline(cin, diaChi);
    }
	virtual void xuat(){
		cout<<"\nHo ten: "<<hoTen ;
		cout<<"\nSo dien thoai: "<<sdt;
		cout<<"\nDia chi: "<<diaChi ;
	} 
	virtual ~Nguoi() {
	}
}; 

class Nhanvien : public Nguoi{
	private:
	string maNV, gioiTinh, chucVu;
	double luongCoBan;
	int soNgayLam;
	public:
	Nhanvien ():Nguoi(){
		maNV=gioiTinh=chucVu=" ";
		luongCoBan=soNgayLam=0; 
	} 
	Nhanvien(string maNV, string hoTen, string sdt, string diaChi, string gioiTinh, string chucVu, double luongCoBan, int soNgayLam)
	:Nguoi(hoTen, sdt, diaChi){
		this->maNV=maNV;
		this->gioiTinh=gioiTinh;
		this->chucVu=chucVu;
		this->luongCoBan=luongCoBan;
		this->soNgayLam=soNgayLam; 
	} 
	bool laNamNhuan(int nam) {
        return (nam % 4 == 0 && nam % 100 != 0) || (nam % 400 == 0);
    }
	 friend istream& operator>>(istream& in, Nhanvien& nv) {
        cout << "\nNhap ma nhan vien: ";
        getline(in, nv.maNV);

        nv.Nguoi::nhap();

        do {
            cout << "\nNhap gioi tinh (Nam/Nu): ";
            getline(in, nv.gioiTinh);
            if (nv.gioiTinh != "Nam" && nv.gioiTinh != "Nu") {
                cout << "\nGioi tinh phai la 'Nam' hoac 'Nu'!";
            }
        } while (nv.gioiTinh != "Nam" && nv.gioiTinh != "Nu");

        do {
            cout << "\nNhap chuc vu (thu ngan/dau bep/quan ly/phuc vu): ";
            getline(in, nv.chucVu);
            if (nv.chucVu != "thu ngan" && nv.chucVu != "dau bep" && nv.chucVu != "quan ly" && nv.chucVu != "phuc vu") {
                cout << "\nChuc vu khong hop le! Vui long nhap lai.";
            }
        } while (nv.chucVu != "thu ngan" && nv.chucVu != "dau bep" && nv.chucVu != "quan ly" && nv.chucVu != "phuc vu");

        int thang, nam;
        do {
            cout << "\nNhap thang lam viec (1-12): ";
            in >> thang;
            if (thang < 1 || thang > 12)
                cout << "\nThang khong hop le! Vui long nhap lai.";
        } while (thang < 1 || thang > 12);

        do {
            cout << "\nNhap nam lam viec: ";
            in >> nam;
            if (nam <= 0)
                cout << "\nNam phai > 0! Vui long nhap lai.";
        } while (nam <= 0);

        do {
            cout << "\nNhap so ngay lam trong thang " << thang << ": ";
            in >> nv.soNgayLam;
            if (nv.soNgayLam < 0) {
                cout << "\nSo ngay lam phai >= 0!";
                continue;
            }

            int maxNgay;
            switch (thang) {
            case 1: case 3: case 5: case 7: case 8: case 10: case 12:
                maxNgay = 31; break;
            case 4: case 6: case 9: case 11:
                maxNgay = 30; break;
            case 2:
                if (nv.laNamNhuan(nam)) maxNgay = 29;
                else maxNgay = 28;
                break;
            }

            if (nv.soNgayLam > maxNgay)
                cout << "\nSo ngay lam khong duoc qua " << maxNgay << " ngay!";
            else
                break;
        } while (true);

        in.ignore();
        return in;
    }

    
    string getmaNV() const{
    	return maNV; 
	}
	string getchucVu() const{
		return chucVu; 
	} 
	double tinhLuong() {
        return luongCoBan * soNgayLam;
    }
    friend ostream& operator<<(ostream& out, const Nhanvien& nv) {
        out << "\n=== Thong tin nhan vien ===";
        out << "\nMa nhan vien: " << nv.maNV;
        out << "\nHo ten: " << nv.gethoTen();
        out << "\nSo dien thoai: " << nv.getsdt();
        out << "\nDia chi: " << nv.getdiaChi();
        out << "\nGioi tinh: " << nv.gioiTinh;
        out << "\nChuc vu: " << nv.chucVu;

        double luong;
        if (nv.chucVu == "phuc vu") luong = 250000;
        else if (nv.chucVu == "thu ngan") luong = 300000;
        else if (nv.chucVu == "dau bep") luong = 450000;
        else luong = 700000;

        out << "\nLuong co ban (1 ngay): " << luong;
        out << "\nSo ngay lam viec: " << nv.soNgayLam;
        out << "\nLuong thuc te: " << fixed << setprecision(2) << luong * nv.soNgayLam;
        return out;
    }
    void nhap() { cin >> *this; }
	void xuat() const { cout << *this; }
}; 

class QLNV{
    private:
    vector<Nhanvien> ds;

public:
    QLNV() {}

    void nhap() {
        int n;
        do {
            cout << "\nNhap so luong nhan vien: ";
            cin >> n;
            cin.ignore();
            if (n <= 0)
                cout << "\nSo luong phai lon hon 0!";
        } while (n <= 0);

        for (int i = 0; i < n; i++) {
            cout << "\nNhap thong tin nhan vien thu " << i + 1 << ": ";
            Nhanvien nv;
            nv.nhap();
            ds.push_back(nv);
        }
    }
    void themnv(Nhanvien nv) {
        ds.push_back(nv);
        cout << "\nDa them nhan vien vao danh sach!";
    }
    void suanv(string maso) {
        bool found = false;
        for (int i = 0; i < ds.size(); i++) {
            if (ds[i].getmaNV() == maso) {
                cout << "\nThong tin hien tai: ";
                ds[i].xuat();
                cout << "\nNhap lai thong tin cua nhan vien co ma " << maso << ":";
                ds[i].nhap();
                found = true;
                break;
            }
        }
        if (!found)
            cout << "\nNhan vien khong co trong danh sach!";
    }

	void xoanv(string maso) {
        bool found = false;
        for (int i = 0; i < ds.size(); i++) {
            if (ds[i].getmaNV() == maso) {
                for (int j = i; j < ds.size() - 1; j++) {
                    ds[j] = ds[j + 1];
                }
                ds.pop_back(); //xoa phan tu cuoi 
                cout << "\nDa xoa nhan vien co ma so " << maso;
                found = true;
                break;
            }
        }
        if (!found)
            cout << "\nNhan vien khong co trong danh sach!";
    }
	void timnv(string maso) {
        bool found = false;
        for (int i = 0; i < ds.size(); i++) {
            if (ds[i].getmaNV() == maso) {
                cout << "\nThong tin cua nhan vien co ma la " << maso << ": ";
                ds[i].xuat();
                found = true;
                break;
            }
        }
        if (!found)
            cout << "\nKhong tim thay thong tin cua nhan vien co ma la " << maso;
    }

	void xuat() {
        if (ds.empty()) {
            cout << "\nKhong co nhan vien nao!";
            return;
        }
        for (int i = 0; i < ds.size(); i++) {
            cout << "\nNhan vien thu " << i + 1 << ": ";
            ds[i].xuat();
        }
    }

void ghiFile(const string &tenFile) {
        ofstream file(tenFile.c_str());
        if (!file) {
            cout << "\nKhong mo duoc file de ghi!\n";
            return;
        }
        for (int i = 0; i < ds.size(); i++) {
            file << ds[i].getmaNV() << ","
                 << ds[i].gethoTen() << ","
                 << ds[i].getsdt() << ","
                 << ds[i].getdiaChi() << ","
                 << ds[i].getchucVu() << endl;
        }
        file.close();
        cout << "\nDa ghi file thanh cong!\n";
    }

    void docFile(const string &tenFile) {
        ifstream file(tenFile.c_str());
        if (!file) {
            cout << "\nKhong mo duoc file de doc!\n";
            return;
        }

        ds.clear(); 
        string ma, hoTen, sdt, diaChi, chucVu;
        while (getline(file, ma, ',')) {
            getline(file, hoTen, ',');
            getline(file, sdt, ',');
            getline(file, diaChi, ',');
            getline(file, chucVu);
            Nhanvien nv(ma, hoTen, sdt, diaChi, "Khong ro", chucVu, 0, 0);
            ds.push_back(nv);
        }
        file.close();
        cout << "\nDoc file thanh cong!\n";
    }
};
    

int main(){
	QLNV ql;
    ql.nhap(); 
    int chon;
    do {
        cout<<"\n===== MENU QUAN LY NHAN VIEN =====";
        cout<<"\n1. Them nhan vien";
        cout<<"\n2. Sua thong tin nhan vien (theo ma)";
        cout<<"\n3. Xoa nhan vien (theo ma)";
        cout<<"\n4. Tim nhan vien (theo ma)";
        cout<<"\n5. Hien thi tat ca nhan vien";
        cout<<"\n6. Ghi danh sach nhan vien vao file";
        cout<<"\n7. Doc danh sach nhan vien tu file";
        cout<<"\n8. Thoat";
        cout<<"\nLua chon: ";
        cin>>chon;
        cin.ignore();
        switch (chon){
        	case 1: {
        		Nhanvien nv;
				nv.nhap();
				ql.themnv(nv); 
				break;
			} 
			case 2:{
				string maso;
				cout<<"\nNhap ma nhan vien can sua: ";
				getline(cin, maso);
				ql.suanv(maso); 
				break;
			} 
			case 3: {
				string maso;
				cout<<"\nNhap ma nhan vien ban muon xoa: ";
				getline(cin,maso);
				ql.xoanv(maso); 
				break;
			} 
			case 4: {
				string maso;
				cout << "\nNhap ma nhan vien can tim: ";
				getline(cin, maso);
				ql.timnv(maso);
				break;
			} 
			case 5: {
				cout<<"\nThong tin cua cac nhan vien la: ";
				ql.xuat(); 
				break;
			} 
			case 6: {
			    string tenFile = "nhanvien.txt";
                ql.ghiFile(tenFile);
                break;
            }
            case 7: {
            	string tenFile = "nhanvien.txt";
				ql.docFile(tenFile);
				break;
			} 
			case 8:{
				cout<<"\nDa thoat chuong trinh!"; 
				break;
			} 
			default:{
				cout<<"\nLua chon khong hop le! Vui long nhap lai: " ;
				break;
			} 
        	
		} 
    } while (chon!=8); 
    return 0; 
} 
