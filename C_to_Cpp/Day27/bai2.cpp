#include<iostream>

using namespace std;

class HCN{
	private:
		float dai, rong;
	public:
		HCN(float dai = 0, float rong = 0) : dai(dai), rong(rong){}
		
		void nhap(){
			cout << "Nhap chieu dai va chieu rong:";		cin >> dai >> rong;

		}
		
		void xuat(){
			cout << "dai , rong = " << dai << ", " << rong << endl;
		}
		
		float tinhDienTich(){
			return dai * rong;
		}
};

void nhapDanhSach(HCN *ds, int n){
	for(int i=0 ; i<n ; i++){
		cout << "Nhap HCN thu " << i+1 << ":" << endl;
		ds[i].nhap();
	}
}

float DTTB(HCN *ds, int n){
	float tong = 0;
	
	for(int i=0; i<n; i++){
		tong += ds[i].tinhDienTich();
	}
	
	return tong/n;
}

void minDT(HCN *ds, int n){
	float min = ds[0].tinhDienTich();
	
	for(int i=0; i<n; i++){
		if(ds[i].tinhDienTich() < min){
			min = ds[i].tinhDienTich();
		}
	}
	
	cout  << "\nHCN co dien tich nho nhat la:";
	for(int i=0; i<n; i++){
		if(ds[i].tinhDienTich() == min){
			ds[i].xuat();
		}
	}
}


int main(){
//	HCN h1;
//	h1.nhap();
//	cout << "HCN vua nhap la:";
//	h1.xuat();
//	cout << "Dien tich HCN vua nhap la:" << h1.tinhDienTich() << endl;
	
	int n;
	cout << "\nNhap so luong HCN:";		cin >> n;
	HCN *ds = new HCN[n];
	
	nhapDanhSach(ds, n);
	
	cout << "\nDien tich trung binh cua cac  HCN la:" << DTTB(ds, n);
	
	minDT(ds, n);
	
	delete[] ds;
	
	return 0;
}
