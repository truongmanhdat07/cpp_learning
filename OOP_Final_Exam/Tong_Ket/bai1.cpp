#include<iostream>
#include<cmath>

using namespace std;

class PhanSo{
	private:
		int tu, mau;
		int UCLN(int a, int b){
			while(b != 0){
				int r = a % b;
				a = b;
				b = r;
			}
			return a;
		}
	public:
		PhanSo(int tu = 0, int mau = 1)	: tu(tu), mau(mau){}
		
		void toiGian(){
			int ucln = UCLN(tu, mau);
			
			tu /= ucln;
			mau /= ucln;
			if(mau < 0){
				tu = -tu;
				mau = -mau;
			}
		}
		
		void nhap(){
			cout << "\nTu:";		cin >> tu;
			cout << "Mau:";			cin >> mau;
		}
		
		void xuat(){
			if(tu == 0)				cout << 0;
			else if(mau == 1)		cout << tu;
			else					cout << tu << "/" << mau;
		}
		
		PhanSo operator+(PhanSo &other){
			PhanSo kq;
			kq.tu = tu * other.mau + mau * other.tu;
			kq.mau = mau * other.mau;
			kq.toiGian();
			return kq;
		}
};

int main(){
	PhanSo p1, p2;
	
	p1.nhap();
	p2.nhap();
	
	PhanSo tong = p1 + p2;
	
	cout << "\nTong 2 phan so tren la ";		tong.xuat();
	return 0;
}
