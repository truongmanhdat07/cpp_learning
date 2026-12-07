#include<iostream>
#include<cmath>

using namespace std;

class Diem{
	private:
		float x, y;
	public:
		Diem(float x = 0, float y = 0) : x(x), y(y){}
		
		friend istream& operator>>(istream &is, Diem &d){
			cout << "Nhap x, y:";		is >> d.x >> d.y;
			return is;
		}
		
		friend ostream& operator<<(ostream &os, Diem &d){
			return os << "(" << d.x << ", " << d.y << ")";
		}
		
		float kc(){
			return sqrt(x*x + y*y);
		}
};

void nhapDanhSach(Diem *ds, int n){
	for(int i=0; i<n; i++){
		cout << "\nNhap diem thu " << i+1 << ":" << endl;
		cin >> ds[i];
	}
}

void tongKC(Diem *ds, int n){
	float tong = 0;
	for(int i=0; i<n; i++){
		tong += ds[i].kc();
	}
	
	cout << "\nTong kc tu tat ca cac diem den goc toa do la:" << tong;
}

void minKC(Diem *ds, int n){
	int viTri = 0;
	float min = ds[viTri].kc();
	
	for(int i=0; i<n; i++){
		if(ds[i].kc() < min){
			min = ds[i].kc();
			viTri = i;
		}
	}
	
	cout << "\nDiem gan goc toa do nhat la:" << ds[viTri];
}


int main(){
	int n;
	cout << "Nhap so luong diem:";		cin >> n;
	Diem *ds = new Diem[n];
	
	nhapDanhSach(ds, n);
	tongKC(ds, n);
	minKC(ds, n);
	
	delete[] ds;
	
	return 0;
}
