#include<iostream>
#include<cmath>
#include<iomanip>
using namespace std;

class DaThuc{
	private:
		int bac = 0;
		float *heSo = nullptr;
	public:
		DaThuc(int bac = 0){
			this->bac = bac;
			this->heSo = new float[bac + 1];
			for(int i = 0; i <= bac; i++)	this->heSo[i] = 0.0f;
		}
		
		// Copy Constructor (bat buoc khi dung con tro + operator+)
		DaThuc(const DaThuc &other){
			this->bac = other.bac;
			this->heSo = new float[bac + 1];
			for(int i = 0; i <= bac; i++)	this->heSo[i] = other.heSo[i];
		}
		
		// Toan tu gan (tranh loi khi viet R = P + Q)
		DaThuc& operator=(const DaThuc &other){
			if(this != &other){
				delete[] heSo;
				this->bac = other.bac;
				this->heSo = new float[bac + 1];
				for(int i = 0; i <= bac; i++)	this->heSo[i] = other.heSo[i];
			}
			return *this;
		}
		
		~DaThuc(){ delete[] heSo; }
		
		friend istream& operator>>(istream &is, DaThuc &dt){
			delete[] dt.heSo;
			cout << "\nNhap bac cua da thuc: ";	is >> dt.bac;
			dt.heSo = new float[dt.bac + 1];
			for(int i = 0; i <= dt.bac; i++){
				cout << "Nhap he so bac " << i << ": ";
				is >> dt.heSo[i];
			}
			return is;
		}
		
		friend ostream& operator<<(ostream &os, const DaThuc &dt){
			int soDaIn = 0;
			for(int i = dt.bac; i >= 0; i--){
				if(dt.heSo[i] == 0)	continue;
				if(soDaIn == 0){
					if(dt.heSo[i] < 0)	os << "-";
				}else{
					if(dt.heSo[i] < 0)	os << " - ";
					else				os << " + ";
				}
				float val = abs(dt.heSo[i]);
				if(val != 1 || i == 0)	os << val;
				if(i > 1)				os << "x^" << i;
				else if(i == 1)			os << "x";
				soDaIn++;
			}
			if(soDaIn == 0)	os << "0";
			return os;
		}
		
		// Cong 2 da thuc KHAC BAC
		DaThuc operator+(const DaThuc &other) const{
			int maxBac = (this->bac > other.bac) ? this->bac : other.bac;
			DaThuc kq(maxBac);
			for(int i = 0; i <= maxBac; i++){
				if(i <= this->bac)		kq.heSo[i] += this->heSo[i];
				if(i <= other.bac)		kq.heSo[i] += other.heSo[i];
			}
			return kq;
		}
		
		float tinhGiaTri(float x){
			float kq = 0;
			for(int i = 0; i <= bac; i++){
				kq += heSo[i] * pow(x, i);
			}
			return kq;
		}
};

int main(){
	DaThuc P, Q;
	cout << "Nhap da thuc P:";	cin >> P;
	cout << "Nhap da thuc Q:";	cin >> Q;
	
	DaThuc R = P + Q;
	cout << "\nP(x) = " << P;
	cout << "\nQ(x) = " << Q;
	cout << "\nR(x) = P(x) + Q(x) = " << R;
	
	float d;
	cout << "\nNhap so thuc d: ";	cin >> d;
	cout << "Gia tri R(" << d << ") = " << R.tinhGiaTri(d) << endl;
	return 0;
}
