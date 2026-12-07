#include<iostream>
#include<string>
#include<vector>

using namespace std;

class Hang{
	private:
		string ma;
		string ten;
		int sl;
		double dg;
	public:
		Hang(){}
		
		string getMa(){
			return ma;
		}
		
		double getDG(){
			return dg;
		}
		
		void nhap(){
			cout << "Ma:";			getline(cin >> ws, ma);
			cout << "Ten:";			getline(cin >> ws, ten);
			cout << "SL:";			cin >> sl;
			cout << "DG:";			cin >> dg;
		}
		
		void xuat(){
			cout << ma << "|" << ten << "|" << sl << "|" << dg << "|";
		}
};

class MayGiat : public Hang{
	private:
		float sc;
	public:
		MayGiat(){}
		
		float getSC(){
			return sc;
		}
		
		void nhap(){
			Hang::nhap();
			cout << "SC:";		cin >> sc;
		}
		
		void xuat(){
			Hang::xuat();
			cout << sc << "|" << endl;
		}
};

void nhapDanhSach(vector<MayGiat> &ds, int n){
	for(int i=0; i<n; i++){
		cout << "Nhap may giat thu " << i+1 << ":";
		ds[i].nhap();
	}
}

void timKiem(vector<MayGiat> &ds){
	string m;
	cout << "\nNhap ma may giat can tim:";		getline(cin >> ws, m);
	
	for(int i=0; i<ds.size(); i++){
		if(ds[i].getMa() == m){
			cout << "\nDa tim thay may giat co ma " << m << ":" << endl;
			ds[i].xuat();
			return;
		}
	}
	cout << "\nKhong tim thay may giat co ma " << m;
}

void minDG(vector<MayGiat> &ds){
	int viTri = -1;
	float min = -1;
	
	for(int i=0; i<ds.size(); i++){
		if(ds[i].getSC() >= 6){
			if(viTri == -1 || ds[i].getDG() < min){
				min = ds[i].getDG();
				viTri = i;
			}
		}
	}
	
	if(viTri == -1){
		cout << "\nKhong co may giat nao tren 6kg";
		return;
	}
	
	cout << "\nDanh sach may giat thoa man la:" << endl;
	for(int i=0; i<ds.size(); i++){
		if(ds[i].getSC() >= 6 && ds[i].getDG() == min){
			ds[i].xuat();
		}
	}
}


int main(){
	int n;
	cout << "Nhap so luong may giat:";		cin >> n;
	vector<MayGiat> ds(n);
	
	nhapDanhSach(ds, n);
	timKiem(ds);
	minDG(ds);
	
	return 0;
}
