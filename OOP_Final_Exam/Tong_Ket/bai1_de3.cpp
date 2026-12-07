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
			cout << "Nhap bac da thuc:";		cin >> n;
			a = new float[n+1];
			
			for(int i=n; i>=0; i--){
				cout << "Nhap he so bac " << i << ":";
				cin >> a[i];
			}
		}
		
		void xuat(){
			int soDaIn = 0;
			
			for(int i=n; i>=0; i--){
				if(a[i] == 0)		continue;
				
				if(soDaIn == 0){
					if(a[i] < 0)		cout << "-";
				}
				else{
					if(a[i] < 0)		cout << " - ";
					else				cout << " + ";
				}
				
				float value = (a[i] > 0) ? a[i] : -a[i];
				
				if(value != 1 || i== 0)		cout << value;
				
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
	DaThuc dt;
	dt.nhap();
	cout << "\nDa thuc vua nhap la:";		dt.xuat();
	
	float d;
	cout << "\nNhap d:";		cin >> d;
	cout << "\nGia tri da thuc tai d la:" << dt.tinhGiaTri(d);
	
	return 0;
}
