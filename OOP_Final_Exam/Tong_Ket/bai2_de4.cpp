#include<iostream>
#include<cmath>

using namespace std;

class ToaDo{
	private:
		float x, y;
	public:
		ToaDo(float x = 0, float y = 0) : x(x), y(y){}
		
		void nhap(){
			cout << "Nhap x, y:";		cin >> x >> y;
		}
		
		void xuat(){
			cout << "(" << x << ", " << y << ")";
		}
		
		float kc(){
			return sqrt(x*x + y*y);
		}
};

class DiemMau : public ToaDo{
	private:
		int mau;
	public:
		DiemMau(){}
		
		int getMau(){
			return mau;
		}
		
		void nhap(){
			ToaDo::nhap();
			cout << "Nhap mau:";		cin >> mau;
		}
		
		void xuat(){
			ToaDo::xuat();
			cout << " | " << mau ;
		}
};

void nhapDanhSach(DiemMau *ds, int n){
	for(int i=0; i<n; i++){
		cout << "Nhap diem thu " << i+1 << ":" << endl;
		ds[i].nhap();
	}
}

void thongKe(DiemMau *ds, int n){
	int Do = 0, Vang = 0, Xanh = 0;
	
	for(int i=0; i<n; i++){
		if(ds[i].getMau() == 1)				Do++;
		else if(ds[i].getMau() == 2)		Vang++;
		else								Xanh++;
	}
	
	cout << "\nThong ke so diem moi mau:";
	cout << "\nDo:" << Do;
	cout << "\nVang:" << Vang;
	cout << "\nXanh:" << Xanh;
}

void maxKC(DiemMau *ds, int n){
	float max = ds[0].kc();
	
	for(int i=0; i<n; i++){
		if(ds[i].kc() > max){
			max = ds[i].kc();
		}
	}
	
	cout << "\nCac diem nam xa goc toa do nhat la:";
	for(int i=0; i<n; i++){
		if(ds[i].kc() == max){
			ds[i].xuat();
		}
	}
	
}


int main(){
	int n;
	cout << "Nhap so luong diem mau:";		cin >> n;
	DiemMau *ds = new DiemMau[n];
	
	nhapDanhSach(ds, n);
	thongKe(ds, n);
	maxKC(ds, n);
	
	delete[] ds;
	
	return 0;
}
