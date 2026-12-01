#include<iostream>
#include<cmath>
using namespace std;

class Diem{
	private:
		float x, y;
	public:
		Diem(float x = 0, float y = 0) : x(x), y(y){}
		
		void nhap(){
			cout << "Nhap x, y :";		cin >> x >> y;
		}
		
		void xuat(){
			cout << "(" << x << ", " << y << ")" << "   ";
		}
		
		float kcgtd(){
			return sqrt( x*x + y*y);
		}
};

void nhapDanhSach(Diem *a, int n){
	for(int i=0; i<n; i++){
		cout << "Nhap diem thu " << i+1 << ":" << endl;
		a[i].nhap();
	}
}

float tongKC(Diem *ds, int n){
	float tong = 0;
	
	for(int i=0; i<n; i++){
		tong += ds[i].kcgtd();
	}
	
	return tong;
}

void minKCGTD(Diem *ds, int n){
	int viTri = 0;
	float minKC = ds[viTri].kcgtd();
	
	for(int i=1; i<n; i++){
		if(ds[i].kcgtd() < minKC){
			minKC = ds[i].kcgtd();
			viTri = i;
		}
	}
	
	cout << "\nDiem co khoang cach toi goc toa do nho nhat la:";
	ds[viTri].xuat();
}



int main(){
//	Diem d1;
//	d1.nhap();
//	cout << "Diem vua nhap la:";
//	d1.xuat();
//	cout << "\nKhoang cach cua d1 den goc toa do la:" << d1.kcgtd() << endl;
	
	
	int n;
	cout << "\nNhap so luong diem :";		cin >> n;
	Diem *ds = new Diem[n];
	
	nhapDanhSach(ds, n);
	
	cout << "\nTong kc tat ca cac diem den goc toa do la:" << tongKC(ds, n);
	
	minKCGTD(ds, n);
	
	delete[] ds;
	return 0;
}
