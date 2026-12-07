#include<iostream>
#include<string>
#include<vector>

using namespace std;

class MonHoc{
	private:
		string ma;
		string ten;
		int stc;
	public:
		MonHoc(){}
		
		string getMa(){
			return ma;
		}
		
		int getSTC(){
			return stc;
		}
		
		void nhap(){
			cout << "Ma:";		getline(cin >> ws, ma);
			cout << "Ten:";		getline(cin >> ws, ten);
			cout << "STC:";		cin >> stc;
		}
		
		void xuat(){
			cout << ma << "|" << ten << "|" << stc << "|";
		}
};

class DKHP{
	private:
		string maSV;
		string tenSV;
		vector<MonHoc> dsDK;
	public:
		DKHP(){}
		
		void nhapSV(vector<MonHoc> &dsmh){
			cout << "Ma SV:";		getline(cin >> ws, maSV);
			cout << "Ten SV:";		getline(cin >> ws, tenSV);
			int k;
			cout << "Nhap so mon muon dang ky:";		cin >> k;
			
			for(int i=0; i<k; i++){
				string maCanDK;
				cout << "Nhap ma mon thu " << i+1 << ":";
				getline(cin >> ws, maCanDK);
				
				bool timThay = false;
				for(int j=0; j<dsmh.size(); j++){
					if(maCanDK == dsmh[j].getMa()){
						dsDK.push_back(dsmh[j]);
						timThay = true;
						break;
					}
				}
				
				if(!timThay)		cout << "\nKhong tim thay ma mon hoc" << endl;
			}
		}
		
		void xuat(){
			cout << maSV << "|" << tenSV << "|" << tongTC() << endl;
		}
		
		int tongTC(){
			int tong = 0;
			for(int i=0; i<dsDK.size(); i++){
				tong += dsDK[i].getSTC();
			}
			return tong;
		}
		
		bool daDK(string maCanTim){
			for(int i=0; i<dsDK.size(); i++){
				if(dsDK[i].getMa() == maCanTim)	return true;
			}
			return false;
		}
};

void nhapDSMH(vector<MonHoc> &dsmh, int n){
	for(int i=0; i<n; i++){
		cout << "Nhap mon hoc thu " << i+1 << ":" << endl;
		dsmh[i].nhap();
	}
}

void nhapDSSV(vector<DKHP> &dssv, int m, vector<MonHoc> &dsmh){
	for(int i=0; i<m; i++){
		cout << "Nhap sinh vien thu " << i+1 << ":" << endl;
		dssv[i].nhapSV(dsmh);
	}
}

void thongKeTC(vector<DKHP> &dssv){
	for(int i=0; i<dssv.size(); i++){
		dssv[i].xuat();
	}
}

void thongKeTheoMa(vector<DKHP> &dssv){
	string maCanTim;
	cout << "\nNhap ma mon hoc can thong ke:";
	getline(cin >> ws, maCanTim);
	
	int dem = 0;
	for(int i=0; i<dssv.size(); i++){
		if(dssv[i].daDK(maCanTim))	dem++;
	}
	
	cout << "\nSo sinh vien da dang ky mon " << maCanTim << " la:" << dem;
}


int main(){
	int n;
	cout << "Nhap so luong mon hoc:";		cin >> n;
	vector<MonHoc> dsmh(n);
	
	nhapDSMH(dsmh, n);
	
	int m;
	cout << "\nNhap so luong sinh vien:";	cin >> m;
	vector<DKHP> dssv(m);
	
	nhapDSSV(dssv, m, dsmh);
	thongKeTC(dssv);
	thongKeTheoMa(dssv);
	
	return 0;
}
