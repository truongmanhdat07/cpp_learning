#include<iostream>
#include<cmath>

using namespace std;

class DaThuc{
	private:
		int n;
		float *a;
	public:
		DaThuc(int n = 0, float *a = nullptr) : n(n), a(a){}
		~DaThuc(){	delete[] a;}
		
		void nhap(){
			cout << "Nhap bac cua da thuc:";		cin >> n;
			a = new float[n+1];
			
			for(int i=0; i<=n; i++){
				cout << "Nhap he so bac " << i << ":";
				cin >> a[i];
			}
		}
		
		void xuat(){
			int soDaIn = 0;
			
			for(int i=0; i<=n; i++){
				if(a[i] == 0)			continue;
				
				if(soDaIn == 0){
					if(a[i] < 0)		cout << "-";
				}
				else{
					if(a[i] < 0)		cout << " - ";
					else				cout << " + ";
				}
				
				float heSo = (a[i] > 0) ? a[i] : -a[i];
				
				if(heSo != 1 || i==0)		cout << heSo;
				
				if(i > 1)					cout << "x^" << i;
				else if(i == 1)				cout << "x";
				
				soDaIn++;
			}
			
			if(soDaIn == 0)		cout << 0;
		}
		
		float tinhGiaTri(float x){
			float kq = 0;
			
			for(int i=0; i<=n; i++){
				kq += a[i] * pow(x, i);
			}
			
			return kq;
		}
};


int main(){
	DaThuc dt1;
	dt1.nhap();
	float x;
	cout << "\nNhap x:";		cin >> x;
	
	cout << "\nDa thuc vua nhap :";		dt1.xuat();
	cout << "\nGia tri da thuc vua nhap tai x la:" << dt1.tinhGiaTri(x);
	
	return 0;
}
