#include<iostream>
#include<string>
#include<vector>
using namespace std;

class MatHang{
	private:
		string ma;
		string ten;
		string nsx;
		int sl;
		double dg;
	public:
		MatHang(string ma = "", string ten = "", string nsx = "", int sl = 0, double dg = 0.0f) 
		: ma(ma), ten(ten), nsx(nsx), sl(sl), dg(dg){}
		
		int getSL(){
			return sl;
		}
		
		double getDG(){
			return dg;
		}
		
		void nhap(){
			cout << "Ma:";		getline(cin >> ws, ma);
			cout << "Ten:";		getline(cin >> ws, ten);
			cout << "NSX:";		getline(cin >> ws, nsx);
			cout << "SL:";		cin >> sl;
			cout << "DG:";		cin >> dg;
		}
		
		void xuat(){
			cout << ma << "|" << ten << "|" << nsx << "|" << sl << "|" << dg << "|";
		}
};

class MayTinh : public MatHang{
	private:
		string cpu;
		string hdh;
		float tl;
	public:
		MayTinh(){}
		
		string getHDH(){
			return hdh;
		}
		
		void nhap(){
			MatHang::nhap();
			cout << "CPU:";			getline(cin >> ws, cpu);
			cout << "HDH:";			getline(cin >> ws, hdh);
			cout << "Trong luong:";		cin >> tl;
		}
		
		void xuat(){
			MatHang::xuat();
			cout << cpu << "|" << hdh << "|" << tl;
		}
};


void nhapDanhSach(vector<MayTinh> &ds, int n){
	for(int i=0; i<n; i++){
		cout << "Nhap may tinh thu " << i+1 << ":";
		ds[i].nhap();
	}
}

void xuatDSHetHang(vector<MayTinh> &ds){
	int dem = 0;
	for(int i=0; i<ds.size(); i++){
		if(ds[i].getSL() == 0){
			if(dem == 0)	cout << "\nDs may tinh dang het hang la:" << endl;
			dem++;
			ds[i].xuat();
		}
	}
	if(dem == 0)		cout << "\nKhong co may tinh het hang";
}

void maxDonGia(vector<MayTinh> &ds){
	double max;
	
	bool co = false;
	for(int i=0; i<ds.size(); i++){
		if(ds[i].getHDH() == "WINDOW"){
			max = ds[i].getDG();
			co = true;
			break;
		}
	}
	
	if(!co){
		cout << "\nKhong co may tinh nao thuoc he dieu hanh window";
		return;
	}
	
	for(int i=0; i<ds.size(); i++){
		if(ds[i].getHDH() == "WINDOW" && ds[i].getDG() > max){
			max = ds[i].getDG();
		}
	}
	
	cout << "\nDanh sach may tinh thuoc he dieu hanh window co don gia cao nhat la:" << endl;
	for(int i=0; i<ds.size(); i++){
		if(ds[i].getHDH() == "WINDOW" && ds[i].getDG() == max){
			ds[i].xuat();
		}
	}
}


int main(){
	int n;
	cout << "Nhap so luong may tinh:";		cin >> n;
	vector<MayTinh> ds(n);
	
	nhapDanhSach(ds, n);
	xuatDSHetHang(ds);
	maxDonGia(ds);
	
	return 0;
}
