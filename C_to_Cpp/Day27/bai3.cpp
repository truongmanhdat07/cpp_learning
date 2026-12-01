#include<iostream>
#include<cmath>
using namespace std;

class DaThuc{
	private:
		int n = 0;
		float *a = nullptr;
	public:
		DaThuc(){}
		
		~DaThuc(){ delete[] a;}
		
		void nhap(){
			cout << "\nNhap bac cua da thuc:";		cin >> n;
			this->a = new float[n+1];
			
			for(int i=0; i<=n; i++){
				cout << "Nhap he so bac " << i << ":";
				cin >> a[i];
			}
		}
		
//		void xuat(){
//			int soDaIn = 0;
//			
//			for(int i=0; i<=n; i++){
//				if(a[i] == 0)	continue;
//				
//				if(soDaIn == 0){
//					if(a[i] < 0)	cout << "-";
//				}
//				else{
//					if(a[i] < 0)	cout << " - ";
//					else			cout << " + ";		// -5x^2 - 6x + 8
//				}
//				
//				float value = (a[i] > 0) ? a[i] : -a[i];
//				
//				if(value != 1 || i == 0)			cout << value;
//				
//				if(i > 1)						cout << "x^" << i;
//				else if(i==1)					cout << "x";
//				
//				soDaIn++;
//			}
//			
//			if(soDaIn == 0)		cout << 0;
//		}
		
		void xuat() {
		    cout << a[0];
		    for (int i = 1; i <= n; i++) {
		        cout << " + " << a[i] << "x^" << i;
		    }
		}
		
		float tinhGTDH(float x){
			if(n <= 0)	return 0;
			
			float *dh = new float[n];
			for(int i=0; i<n; i++){
				dh[i] = (i+1) * a[i+1];
			}
			
			float kq = 0;
			for(int i=0; i<n ;i++){
				kq += dh[i] * pow(x, i);
			}
			
			delete[] dh;
			return kq;
		}
};


int main(){
	DaThuc dt1;
	dt1.nhap();
	cout << "\nDa thuc vua nhap la:" ;		dt1.xuat();
	
	float x;
	cout << "\nNhap so thuc x:" ; 		cin >> x;
	
	cout << "\nGia tri dao ham da thuc tai x la " << dt1.tinhGTDH(x);
	
	return 0;
}
