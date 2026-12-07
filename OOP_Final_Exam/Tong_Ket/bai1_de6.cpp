#include<iostream>
#include<cmath>
using namespace std;

class DaySo{
	private:
		int n;
		int *a;
	public:
		DaySo(int n = 0, int *a = nullptr) : n(n), a(a){}
		~DaySo(){	delete[] a;}
		
		friend istream& operator>>(istream &is, DaySo &ds){
			cout << "Nhap so luong phan tu:";		is >> ds.n;
			ds.a = new int[ds.n];
			
			for(int i=0; i<ds.n; i++){
				cout << "Nhap phan tu thu " << i+1 << ":";
				is >> ds.a[i];
			}
			
			return is;
		}
		
		bool laSNT(int k){
			if(k < 2)	return false;
			for(int i=2; i*i <= k; i++){
				if(k % i == 0)		return false;
			}
			return true;
		}
		
		bool laSCP(int k){
			if(k < 1)		return false;
			int can = sqrt(k);
			return can * can == k;
		}
		
		float TBC(){
			float tong = 0;
			int dem = 0;
			for(int i=0; i<n; i++){
				if(a[i] > 0){
					dem++;
					tong += a[i];
				}
			}
			if(dem == 0)		return 0;
			return tong/dem;
		}
		
		int demSCP(){
			int dem = 0;
			for(int i=0; i<n; i++){
				if(laSCP(a[i]))		dem++;
			}
			return dem;
		}
};

int main(){
	DaySo ds;
	cin >> ds;
	
	cout << "\nTBC cac phan tu duong:" << ds.TBC();
	cout << "\nSo so chinh phuong:" << ds.demSCP();
	
	return 0;
}
