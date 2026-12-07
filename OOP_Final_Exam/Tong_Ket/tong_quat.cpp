#include <iostream>
#include <cmath>
#include <algorithm>
#include <iomanip>
using namespace std;

// ==================== 1. PHAN SO ====================
class PhanSo {
	private:
		int tu, mau;
		int UCLN(int a, int b) const {
			a = abs(a); b = abs(b);
			while (b != 0) { int r = a % b; a = b; b = r; }
			return a == 0 ? 1 : a;
		}
	public:
		PhanSo(int tu = 0, int mau = 1) : tu(tu), mau(mau) { toiGian(); }

		void toiGian() {
			if (mau == 0) mau = 1;
			int u = UCLN(tu, mau);
			tu /= u; mau /= u;
			if (mau < 0) { tu = -tu; mau = -mau; }
		}

		PhanSo operator+(const PhanSo &o) const { PhanSo kq(tu * o.mau + o.tu * mau, mau * o.mau); kq.toiGian(); return kq; }
		PhanSo operator-(const PhanSo &o) const { PhanSo kq(tu * o.mau - o.tu * mau, mau * o.mau); kq.toiGian(); return kq; }
		PhanSo operator*(const PhanSo &o) const { PhanSo kq(tu * o.tu, mau * o.mau); kq.toiGian(); return kq; }
		PhanSo operator/(const PhanSo &o) const { PhanSo kq(tu * o.mau, mau * o.tu); kq.toiGian(); return kq; }
		bool operator>(const PhanSo &o) const   { return tu * o.mau > o.tu * mau; }
		bool operator==(const PhanSo &o) const  { return tu * o.mau == o.tu * mau; }
		PhanSo& operator++()                    { tu += mau; toiGian(); return *this; }

		friend ostream& operator<<(ostream &os, const PhanSo &ps) {
			if (ps.tu == 0) os << 0;
			else if (ps.mau == 1) os << ps.tu;
			else os << ps.tu << "/" << ps.mau;
			return os;
		}
};

// ==================== 2. DA THUC (CON TRO DONG) ====================
class DaThuc {
	private:
		int bac;
		float *heSo;
	public:
		DaThuc(int bac = 0) : bac(bac) {
			heSo = new float[bac + 1];
			for (int i = 0; i <= bac; i++) heSo[i] = 0.0f;
		}

		// Copy Constructor & operator= (bat buoc khi dung con tro + operator+)
		DaThuc(const DaThuc &o) : bac(o.bac) {
			heSo = new float[bac + 1];
			for (int i = 0; i <= bac; i++) heSo[i] = o.heSo[i];
		}

		DaThuc& operator=(const DaThuc &o) {
			if (this != &o) {
				delete[] heSo;
				bac = o.bac;
				heSo = new float[bac + 1];
				for (int i = 0; i <= bac; i++) heSo[i] = o.heSo[i];
			}
			return *this;
		}

		~DaThuc() { delete[] heSo; }

		// Cong / Tru 2 da thuc KHAC BAC
		DaThuc operator+(const DaThuc &o) const {
			int maxB = (bac > o.bac) ? bac : o.bac;
			DaThuc kq(maxB);
			for (int i = 0; i <= maxB; i++) {
				if (i <= bac)   kq.heSo[i] += heSo[i];
				if (i <= o.bac) kq.heSo[i] += o.heSo[i];
			}
			return kq;
		}

		DaThuc operator-(const DaThuc &o) const {
			int maxB = (bac > o.bac) ? bac : o.bac;
			DaThuc kq(maxB);
			for (int i = 0; i <= maxB; i++) {
				if (i <= bac)   kq.heSo[i] += heSo[i];
				if (i <= o.bac) kq.heSo[i] -= o.heSo[i];
			}
			return kq;
		}

		float tinhGiaTri(float x) const {
			float s = 0;
			for (int i = 0; i <= bac; i++) s += heSo[i] * pow(x, i);
			return s;
		}

		DaThuc daoHam() const {
			if (bac == 0) return DaThuc(0);
			DaThuc kq(bac - 1);
			for (int i = 0; i < bac; i++) kq.heSo[i] = heSo[i + 1] * (i + 1);
			return kq;
		}
};

// ==================== 3. DAY SO NGUYEN (CON TRO DONG) ====================
class DaySo {
	private:
		int n;
		int *a;
	public:
		DaySo(int n = 0) : n(n), a(n > 0 ? new int[n]() : nullptr) {}
		~DaySo() { delete[] a; }

		int& operator[](int i) { return a[i]; }

		bool laSNT(int k) const {
			if (k < 2) return false;
			for (int i = 2; i * i <= k; i++)
				if (k % i == 0) return false;
			return true;
		}

		bool laSCP(int k) const {
			if (k < 0) return false;
			int c = (int)sqrt(k);
			return c * c == k;
		}

		bool laDayDanDau() const {
			for (int i = 0; i < n - 1; i++)
				if (a[i] * a[i + 1] >= 0) return false;
			return true;
		}

		bool laDayToanAm() const {
			for (int i = 0; i < n; i++)
				if (a[i] >= 0) return false;
			return true;
		}

		float TBCDuong() const {
			float tong = 0; int dem = 0;
			for (int i = 0; i < n; i++)
				if (a[i] > 0) { tong += a[i]; dem++; }
			return dem == 0 ? 0 : tong / dem; // tranh chia 0
		}

		int maxChan() const {
			bool co = false; int mx = 0;
			for (int i = 0; i < n; i++)
				if (a[i] % 2 == 0 && (!co || a[i] > mx)) { mx = a[i]; co = true; }
			return co ? mx : -1;
		}

		void sapXepTang() {
			for (int i = 0; i < n - 1; i++)
				for (int j = i + 1; j < n; j++)
					if (a[i] > a[j]) swap(a[i], a[j]); // doi < thanh giam dan
		}
};

// ==================== 4. SO PHUC ====================
class SoPhuc {
	private:
		double thuc, ao;
	public:
		SoPhuc(double thuc = 0, double ao = 0) : thuc(thuc), ao(ao) {}

		double module() const { return sqrt(thuc * thuc + ao * ao); }
		bool laThuanAo() const { return thuc == 0; }

		SoPhuc operator+(const SoPhuc &o) const { return SoPhuc(thuc + o.thuc, ao + o.ao); }
		SoPhuc operator-(const SoPhuc &o) const { return SoPhuc(thuc - o.thuc, ao - o.ao); }
		SoPhuc operator*(const SoPhuc &o) const { return SoPhuc(thuc * o.thuc - ao * o.ao, thuc * o.ao + ao * o.thuc); }
		SoPhuc operator/(const SoPhuc &o) const {
			double m = o.thuc * o.thuc + o.ao * o.ao;
			return SoPhuc((thuc * o.thuc + ao * o.ao) / m, (ao * o.thuc - thuc * o.ao) / m);
		}
		bool operator>(const SoPhuc &o) const { return this->module() > o.module(); }
};

// ==================== 5. VECTOR 2D / 3D ====================
class Vector3D {
	private:
		double x, y, z; // 2D thi bo z (hoac cho z = 0)
	public:
		Vector3D(double x = 0, double y = 0, double z = 0) : x(x), y(y), z(z) {}

		double doDai() const { return sqrt(x * x + y * y + z * z); }
		Vector3D operator+(const Vector3D &o) const { return Vector3D(x + o.x, y + o.y, z + o.z); }
		Vector3D operator-(const Vector3D &o) const { return Vector3D(x - o.x, y - o.y, z - o.z); }
		double operator*(const Vector3D &o) const   { return x * o.x + y * o.y + z * o.z; } // tich vo huong
		Vector3D operator*(double k) const          { return Vector3D(x * k, y * k, z * k); }
		bool vuongGoc(const Vector3D &o) const      { return (*this * o) == 0; }
		bool operator>(const Vector3D &o) const     { return this->doDai() > o.doDai(); }
};

// ==================== 6. MA TRAN ====================
class MaTran {
	private:
		int m, n;
		int a[20][20];
	public:
		MaTran(int m = 0, int n = 0) : m(m), n(n) {
			for (int i = 0; i < 20; i++)
				for (int j = 0; j < 20; j++) a[i][j] = 0;
		}

		MaTran operator+(const MaTran &o) const {
			if (m != o.m || n != o.n) return MaTran();
			MaTran kq(m, n);
			for (int i = 0; i < m; i++)
				for (int j = 0; j < n; j++) kq.a[i][j] = a[i][j] + o.a[i][j];
			return kq;
		}

		int tongCheoChinh() const { int s = 0; for (int i = 0; i < n; i++) s += a[i][i]; return s; }
		int tongCheoPhu() const   { int s = 0; for (int i = 0; i < n; i++) s += a[i][n - 1 - i]; return s; }

		bool laDoiXung() const {
			for (int i = 0; i < n; i++)
				for (int j = i + 1; j < n; j++)
					if (a[i][j] != a[j][i]) return false;
			return true;
		}

		MaTran chuyenVi() const {
			MaTran kq(n, m);
			for (int i = 0; i < m; i++)
				for (int j = 0; j < n; j++) kq.a[j][i] = a[i][j];
			return kq;
		}
};

// ==================== 7. HINH HOC (DIEM, TAM GIAC, HCN, HINH TRON) ====================
class Diem {
	private:
		float x, y;
	public:
		Diem(float x = 0, float y = 0) : x(x), y(y) {}
		float kcGocO() const { return sqrt(x * x + y * y); }
		float kc(const Diem &o) const { return sqrt(pow(x - o.x, 2) + pow(y - o.y, 2)); }
		Diem trungDiem(const Diem &o) const { return Diem((x + o.x) / 2, (y + o.y) / 2); }
};

class TamGiac {
	private:
		Diem d1, d2, d3;
	public:
		TamGiac(Diem d1 = Diem(), Diem d2 = Diem(), Diem d3 = Diem()) : d1(d1), d2(d2), d3(d3) {}
		float canhA() const { return d2.kc(d3); }
		float canhB() const { return d1.kc(d3); }
		float canhC() const { return d1.kc(d2); }
		float chuVi() const { return canhA() + canhB() + canhC(); }
		float dienTich() const {
			float a = canhA(), b = canhB(), c = canhC();
			float p = (a + b + c) / 2.0f;
			return sqrt(p * (p - a) * (p - b) * (p - c));
		}
		bool laTamGiacVuong() const {
			float a = canhA(), b = canhB(), c = canhC();
			return fabs(a*a + b*b - c*c) < 1e-3 || fabs(a*a + c*c - b*b) < 1e-3 || fabs(b*b + c*c - a*a) < 1e-3;
		}
		bool operator>(const TamGiac &o) const { return this->dienTich() > o.dienTich(); }
};

class HCN {
	private:
		float dai, rong;
	public:
		HCN(float dai = 0, float rong = 0) : dai(dai), rong(rong) {}
		float chuVi() const { return 2 * (dai + rong); }
		float dienTich() const { return dai * rong; }
		bool laHinhVuong() const { return dai == rong; }
		HCN operator+(float k) const { return HCN(dai + k, rong + k); }
		bool operator>(const HCN &o) const { return this->dienTich() > o.dienTich(); }
};

class HinhTron {
	private:
		float x, y, R;
	public:
		HinhTron(float x = 0, float y = 0, float R = 0) : x(x), y(y), R(R) {}
		float chuVi() const { return 2 * 3.14f * R; }
		float dienTich() const { return 3.14f * R * R; }
		HinhTron operator+(float k) const { return HinhTron(x, y, R + k); }
		// -1: goc O nam trong, 0: nam tren, 1: nam ngoai
		int viTriGocO() const {
			float d = sqrt(x * x + y * y);
			if (fabs(d - R) < 1e-3) return 0;
			return (d < R) ? -1 : 1;
		}
};

// ==================== 8. THOI GIAN & NGAY THANG ====================
class ThoiGian {
	private:
		int gio, phut, giay;
	public:
		ThoiGian(int g = 0, int p = 0, int s = 0) : gio(g), phut(p), giay(s) { chuanHoa(); }
		int tongGiay() const { return gio * 3600 + phut * 60 + giay; }
		void chuanHoa() {
			int t = tongGiay();
			gio = (t / 3600) % 24; phut = (t % 3600) / 60; giay = t % 60;
		}
		ThoiGian operator+(int k) const { ThoiGian kq = *this; kq.giay += k; kq.chuanHoa(); return kq; }
		bool operator>(const ThoiGian &o) const { return tongGiay() > o.tongGiay(); }
};

class NgayThang {
	private:
		int ngay, thang, nam;
	public:
		NgayThang(int d = 1, int m = 1, int y = 2000) : ngay(d), thang(m), nam(y) {}
		bool laNamNhuan(int y) const { return (y % 400 == 0) || (y % 4 == 0 && y % 100 != 0); }
		int soNgay(int m, int y) const {
			int d[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
			if (m == 2 && laNamNhuan(y)) return 29;
			return d[m];
		}
		NgayThang operator+(int k) const {
			NgayThang kq = *this; kq.ngay += k;
			while (kq.ngay > soNgay(kq.thang, kq.nam)) {
				kq.ngay -= soNgay(kq.thang, kq.nam);
				kq.thang++;
				if (kq.thang > 12) { kq.thang = 1; kq.nam++; }
			}
			return kq;
		}
		bool operator>(const NgayThang &o) const {
			if (nam != o.nam) return nam > o.nam;
			if (thang != o.thang) return thang > o.thang;
			return ngay > o.ngay;
		}
};

int main() {
	return 0;
}
