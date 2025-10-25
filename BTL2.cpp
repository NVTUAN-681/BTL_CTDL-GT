#include <iostream>
#include <vector>

using namespace std;

// trich xuat ten
void reverse(string &a){
	int size = a.size();
	for(int i= 0; i< size/2; i++){
		char tmp = a[i];
		a[i] = a[size - i -1];
		a[size - i - 1] = tmp;
	}
}

string Sub(string a){
	int size = a.size();
	string tmp;
	for(int i=size-1; i>=0; i--){
		if(a[i] != ' '){
			tmp.push_back(a[i]);
		}
		else{
			break;
		}
	}
	reverse(tmp);
	return tmp;
}


class Sv{
	private:
		string ma_sv, name, lop, ngay_sinh, gioi_tinh; 
		
	public:
		Sv(string ma_sv = " ", string name = " ", string lop = " ", string ngay_sinh = " " , string gioi_tinh = " "){
			this->ma_sv = ma_sv;
			this->name = name;
			this->lop = lop;
			this->ngay_sinh =  ngay_sinh;
			this->gioi_tinh = gioi_tinh;			
		}
		
		~Sv(){
		 	
		}

		void nhap(){
			cout << " nhap ma sinh vien: ";
			getline(cin, ma_sv);
			cout << " nhap ten sinh vien: ";
			getline(cin, name);
			cout << " nhap lop sinh vien: ";
			getline(cin, lop);
			cout << " nhap ngay sinh cua sinh vien(ngay/thang/nam): ";
			getline(cin, ngay_sinh);
			char tmp;
			do{
				cout << " nhap gioi tinh(M:nam	| F: nu): ";
				cin >> tmp;
				cin.ignore(1000, '\n');
				if(tmp != 'M' && tmp != 'F'){
					cout << "nhap lai gioi tinh -.-\n";
				}
				else{
					if(tmp == 'M'){
						this->gioi_tinh = "Nam";
					}
					else if(tmp == 'F'){
						this->gioi_tinh = "Nu";
					}
				}
			}
			while(tmp != 'M' && tmp != 'F');
		}

		void xuat(){
			cout << " ma sinh vien: " << ma_sv << "\n"
				 << " ten sinh vien: " << name << "\n"
				 << " lop: "			 << lop  << "\n"
				 << " ngay sinh: "	 << ngay_sinh << "\n"
				 << " gioi tinh: "	 << gioi_tinh << endl;
		}
		
//getter:
		string get_ma_sv(){
			return ma_sv;
		}
		string get_name(){
			return name;
		}
		string get_lop(){
			return lop;
		}
		string get_ngay_sinh(){
			return ngay_sinh;
		}
		string get_gioi_tinh(){
			return gioi_tinh;
		}

//setter:
		
};

void Swap(Sv &a, Sv &b){
	Sv tmp = b;
	b = a;
	a = tmp;
}

class Vector_Qly{
	private:
		int num, cap; // num of element(size), capacity(dung lượng đã cấp phát)
		Sv *data;
		int pratition(int low, int hight);// phân chia
		void Quick_sort(int low, int hight);
		
	public:
		Vector_Qly(int num = 0, int cap = 1, Sv *data = nullptr){
			this->num = num;
			this->cap = cap;
			if(cap == 0){
				this->data = nullptr;
			}
			else if(cap > 0){
				this->data = new Sv[cap];
			}
		}
		
		~Vector_Qly(){
			delete[] data;
		}

//khởi tạo toán tử sao chép
		Vector_Qly(const Vector_Qly &orther){
			if(orther.data != nullptr){
				this->num = orther.num;
				this->cap = orther.cap;
				if(num > 0){
					data = new Sv[cap];
					for(int i=0; i<num; i++){
						this->data[i] = orther.data[i];
					}
				}
			}
			else
				data = nullptr;
		}

//nạp chồng toán tử sao chép;
		Vector_Qly &operator = (const Vector_Qly &orther){
			if(this == &orther){
				return *this;
			}
			
			delete[] data;
			this->num = orther.num;
			this->cap = orther.cap;
			if(num > 0){
				this->data = new Sv[cap];
				for(int i=0; i<num; i++){
					this->data[i] = orther.data[i];
				}
			}
			else{
				this->data = nullptr;
			}
			return *this;
		}
		
// getter		
		Sv &operator[](int key) const{
			return data[key];
		}
		
		int size() const{
			return num;
		}
		
		int maxinum() const{
			return cap;
		}
		
		bool empty() const{
			return (num == 0);
		}
		Sv get_data(int index) const{
			return data[index];
		}
		
//seter
		
		void nhap();
		void xuat();
		
		void reload(int new_cap);
		void push_back(Sv value);
		void erese_by_index(int index);
		void update_by_index(int index, Sv value);
		void sort_by_name();
		int find_index_by_name(string name);
		
		void insert(Sv valude, int index);
		void pop_back();
		void clear();

};

void Vector_Qly :: nhap(){
	if(num == cap){
		cap = cap*2;
		reload(cap);
	}
	for(int i=0; i<num; i++){
		data[i].nhap();
	}
}

void Vector_Qly :: xuat(){
	if(data == nullptr){
		cout << "khong co thong tin cua sinh vien nao trong danh sach!!\n";
	}
	else{
		for(int i=0; i<num; i++){
			cout << "thong tin sinh vien " << i+1 << ": \n" << endl;
			data[i].xuat();
			cout << "\n";
		}
	}
}

void Vector_Qly :: reload(int new_cap){
	Sv *tmp = new Sv[new_cap];
	for(int i=0; i<num; i++){
		tmp[i] = data[i];
	}

	if(data != nullptr){
		delete[] data;
	}	
	data = tmp;
}

void Vector_Qly :: push_back(Sv value){
	if(num == cap){
		cap = cap * 2;
		reload(cap);
	}
	this->data[num] = value;
	num+=1;
}

void Vector_Qly :: erese_by_index(int index){
	if(index < 0 || index > num){
		cout << "vi tri xoa khong hop le!!!";
	}
	else{
		for(int i=index;i<num-1; i++){
			data[i] = data[i+1];
		}
		num--;
	}
}

void Vector_Qly :: update_by_index(int index, Sv value){
	if(index < 0 || index > num){
		cout << "thong tin sinh vien khong co trong danh sach!! \n";
	}
	else
		data[index] = value;
}

//sort
int Vector_Qly :: pratition(int low, int hight){
	string value = Sub(data[hight].get_name());
	int i= low - 1;
	for(int j = low; j < hight; j++){
		if(Sub(data[j].get_name()) <= value){
			i++;
			Swap(data[i], data[j]);
		}
	}
	Swap(data[i+1], data[hight]);
	return i+1;
}

void Vector_Qly :: Quick_sort(int low, int hight){
	if(low < hight){
		int index = pratition(low, hight);
		Quick_sort(low, index - 1);
		Quick_sort(index +1, hight);
	}
}

void Vector_Qly :: sort_by_name(){
	return Quick_sort(0, size() - 1);
}

int Vector_Qly :: find_index_by_name(string name){
	int res = -1;
	for(int i=0; i<num; i++){
		if(name == data[i].get_name()){
			res = i;
			break;
		}
	}
	if(res < 0 || res > num){
		return -1;
	}
	else
		return res;
}

void Vector_Qly :: clear(){
	delete[] data;
	data = nullptr;
	num = 0;
	cap = 0;
}

void Vector_Qly :: insert(Sv value, int index){
	if(num == cap){
		cap = cap*2;
		reload(cap);
	}
	for(int i=num; i > index; i--){
		data[i] = data[i-1];
	}

	data[index] = value;
	num++;
}

void Vector_Qly :: pop_back(){
	if(num == 0){
		cout << "khong the xoa, phan tu khong hop le !!!";
	}
	else
		num--;
}

//giao diện hệ thống với các lựa chọn (option), sai chọn lại, nhập đúng thì đi tiếp
int interface (string request, char Option1 ,char Option2, string fb1, string fb2){
	char check_input;
	do{
		cout << request << "\n";
		cout << "[" << Option1 << "]: " << fb1 << "\n"; 
		cout << "[" << Option2 << "]: " << fb2 << "\n";
		cout << "thong tin xac nhan: ";
		if(cin >> check_input){
			cin.ignore(1000,'\n');
			if( check_input != Option1 && check_input != (Option1 + 32)  && check_input != Option2 && check_input != (Option2 + 32))
				cout << "\nban muon lam dieu gi ? \n";
		}
	}while(check_input != Option1 && check_input != (Option1 + 32) && check_input != Option2 && check_input != (Option2 + 32));
	if(check_input == Option1 || check_input == (Option1 + 32))
		return 1;
	else if(check_input == Option2 || check_input == (Option2 + 32)){
		return 0;
	}
}

int main (){
	Sv sv, sv_tmp;
	Vector_Qly a;
	char check_input = 'c';
	int index = 0, tmp, check = 0;
	string name;


//nhap du lieu
	do{
		cout << "\n=================================================================================================\n";
		cout << "Ban muon cap nhat thong tin danh sach sinh vien: \n";
		do{
			cout << "[c] : xac nhan cap nhat thong tin sinh vien\n";
			cout << "[k] : ket thuc qua trinh nhap du lieu\n";
			cout << "thong tin xac nhan: ";
			if(cin >> check_input ){
				cin.ignore(1000,'\n');
				if(check_input != 'c' && check_input != 'C' && check_input != 'k' && check_input != 'K')
					cout << "\nban muon lam dieu gi ? \n";
			}
		}while(check_input != 'c' && check_input != 'C' && check_input != 'k' && check_input != 'K');
//ktra ký tự nhập vào có hợp lệ hay khong(nhập đúng thì được qua)		
		if(check_input == 'c' || check_input == 'C'){
			cout << "nhap thong tin sinh vien thu " << index + 1 << ": \n";
			index++;
			sv.nhap();
			a.push_back(sv);
		}
	}while(check_input == 'c' || check_input == 'C');
	cout << "\nKet thuc qua trinh nhap du lieu.";
	cout << "\n=================================================================================================\n";
		
//xuat danh sach	
	cout << "danh sach sinh vien: \n";
	a.xuat();
	if(index == 0){
		return 0;
	}
	
//xoa di mot sinh vien(theo ten)
	cout << "nhap ten sinh vien muon xoa: ";
//	cin.ignore(1000,'\n');
	getline(cin, name);
	cout << "dang xoa du lieu sinh vien ...\n";
	tmp = a.find_index_by_name(name);
	if(tmp  == -1){
		cout << "khong the xoa, du lieu khong hop le !!\n";
	}
	else{
		a.erese_by_index(tmp);
		cout << "da xoa thanh cong du lieu sinh vien " << name << "\n";
		tmp = interface("ban co muon hien thi lai danh sach sinh vien", 'Y', 'N',"co", "khong");
		if(tmp == 1){
			a.xuat();
		}
	}	
	cout << "Ket thuc qua trinh xoa du lieu\n";
	cout << "\n=================================================================================================\n";
	
//sua doi thong tin cua mot sinh vien bat ky trong danh sach
	do{
		cout << "nhap ten sinh vien can sua doi thong tin: ";
		getline(cin, name);
		index = a.find_index_by_name(name);
		if(index == -1 ){// kiếm tra có tìm được tên hay không
			cout << "khong tim thay thong tin sinh vien: " << name << "\n";
		}
		else{
			cout << "da tim thay sinh vien " << name << "\n";
			cout << "nhap thong tin sinh vien thay the: \n";
			sv_tmp.nhap();
			a.update_by_index(index, sv_tmp);
			cout << "da thay doi thong tin thanh cong\n";
			if(interface("ban co muon in lai danh sach sinh vien", 'Y', 'N', "co", "khong") == 1){ // kiểm tra người dùng có muốn in dsach khong -.-
				a.xuat();
			}
		}
	}while(interface("ban co muon sua lai thong tin sinh vien", 'Y', 'N', "co", "khong") == 1);
	
//tim kiem sinh vien theo ten
	do{
		cout << "nhap ten sinh vien can tim: ";
		getline(cin, name);
		tmp = a.find_index_by_name(name);
		if(tmp == -1){// kiem
			cout << "khong tim thay thong tin sinh vien: " << name << "\n";
			if(interface("ban co muon tim lai thong tin sinh vien", 'Y', 'N', "co", "khong") == 1)
				check = 1;
			else
				check = 0;
		}
		else{
			check = 0;
			cout << "thong tin sinh vien can tim: \n";
			a.get_data(tmp).xuat();
		}
	}while(check == 1);
	cout << "ket thuc qua trinh tim kiem\n";
	cout << "\n=================================================================================================\n";	
	
//sap xep danh sach theo ten
	tmp = interface("ban co muon sap xep danh sach sinh vien theo ten khong", 'Y', 'N', "co", "khong");
	if(tmp == 1){
		a.sort_by_name();
		cout << "danh sach sinh vien sau khi sap xep: \n";
		a.xuat();
	}
	cout << "ket thuc qua trinh sap xep\n";
	cout << "\n=================================================================================================\n";	
	return 0;
}