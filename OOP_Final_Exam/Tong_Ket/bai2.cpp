#include<iostream>
#include<string>
#include<vector>
using namespace std;

class QLH{
	protected:
		string ma;
		string ten;
		string xuatXu;
		int loai;
		int soLuong;
	public:
		QLH(){}
		
		int getLoai(){
			return loai;
		}
		
		int getSL(){
			return soLuong;
		}
		
		void nhap(){
			cout << "\nMa:";		getline(cin >> ws, ma);
			cout << "Ten:";			getline(cin >> ws, ten);
			cout << "Xuat xu:";		getline(cin >> ws, xuatXu);
			cout << "Loai:";		cin >> loai;
			cout << "So luong:";	cin >> soLuong;
		}
		
		void xuat(){
			cout << ma << "|" << ten << "|" << xuatXu << "|" << loai << "|" << soLuong << "|";
		}
};

class DienTu : public QLH{
	private:
		int tgbh;
	public:
		DienTu(){}
		
		int getTGBH(){
			return tgbh;
		}
		
		void nhap(){
			QLH::nhap();
			cout << "TGBH:";		cin >> tgbh;
		}
		
		void xuat(){
			QLH::xuat();
			cout << tgbh << endl;
		}
};

void nhapDanhSach(vector<DienTu> &ds, int n){
	for(int i=0; i<n; i++){
		cout << "Nhap hang thu " << i+1 << ":";
		ds[i].nhap();
	}
}

void thongKe(vector<DienTu> &ds){
	int loai1 = 0, loai2 = 0, loai3 = 0;
	for(int i=0; i<ds.size(); i++){
		if(ds[i].getLoai() == 1)			loai1+= ds[i].getSL();
		else if(ds[i].getLoai() == 2)		loai2+= ds[i].getSL();
		else								loai3+= ds[i].getSL();
	}
	
	cout << "\nThong ke tong so luong theo loai:" << endl;
	cout << "Loai 1:" << loai1 << endl;
	cout << "Loai 2:" << loai2 << endl;
	cout << "Loai 3:" << loai3 << endl;
}

void maxTGBH(vector<DienTu> &ds){
	int max = -1;
	int viTri = -1;
	
	for(int i=0; i<ds.size(); i++){
		if(ds[i].getLoai() == 1 && ds[i].getTGBH() > max){
			max = ds[i].getTGBH();
			viTri = i;
		}
	}
	
	if(max == -1){
		cout << "\nKhong co hang loai 1";
		return;
	}
	
	cout << "\n Max TGBH loai 1 la:" << endl;
	ds[viTri].xuat();
}


int main(){
	int n;
	cout << "Nhap so luong hang:";		cin >> n;
	vector<DienTu> ds(n);
	
	nhapDanhSach(ds, n);
	thongKe(ds);
	maxTGBH(ds);
	
	return 0;
}
