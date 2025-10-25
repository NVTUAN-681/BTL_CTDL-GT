#include <iostream>
#include <vector>

using namespace std;

int interface(string request, char Option1, char Option2, string fb1, string fb2){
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

class Book{
	private:
		string ma_sach, name_book, name_author;
		int NXB, sl;
		
		
	public: 
		Book(string ma_sach = " ", string name_book = " ", string name_author = " ",int NXB = 0, int sl = 0){
			this->ma_sach = ma_sach;
			this->name_book = name_book;
			this->name_author = name_author;
			this->NXB = NXB;
			this->sl = sl;
		}
		
		~Book(){
			
		}
		
		friend istream &operator >> (istream &is, Book &data){
			cout << " nhap ma san pham: ";
			getline(is, data.ma_sach);
			cout << " nhap ten tac pham: ";
			getline(is, data.name_book);
			cout << " nhap ten tac gia: ";
			getline(is, data.name_author);
			cout << " nhap nam xuat ban tac pham: ";
			is >> data.NXB;
			cout << " nhap so luong: ";
			is >> data.sl;
			return is;
		}
		
		friend ostream &operator << (ostream &os,const Book &data){
			os  << " Ma san pham: " << data.ma_sach << "\n"
			 	<< " Ten tac pham: " << data.name_book << "\n"
			 	<< " Ten tac gia: " << data.name_author << "\n"
			 	<< " Nam xuat ban: " << data.NXB << "\n"
			 	<< " So luong sach: " << data.sl << endl;
			return os;
		}

//getter:
		string get_ma_sach(){
			return ma_sach;
		}		
		string get_name_book(){
			return name_book;
		}
		string get_ten_tac_gia(){
			return name_author;
		}
		int get_NXB(){
			return NXB;
		}
		int get_sl(){
			return sl;
		}
		
//setter:	
		void set_sl(int value){
			this->sl = value;
		}
			
};

class Book_invoice {
	private:
		string name_customer, name_book, code_invoice, ngay_muon, ngay_tra;
		int sl;

	public:
		Book_invoice(string name_customer = " ",string code_invoice = " ", string name_book = " ", string ngay_muon = " ", string ngay_tra = " ", int sl = 0){
			this->name_customer = name_customer;
			this->name_book = name_book;
			this->code_invoice = code_invoice;
			this->ngay_muon = ngay_muon;
			this->ngay_tra = ngay_tra;
			this->sl = sl;
		}

		~Book_invoice(){

		}

//getter:
		string get_name_customer(){
			return name_customer;
		}
		string get_name_book(){
			return name_book;
		}
		string get_code_invoice(){
			return code_invoice;
		}
		int get_sl(){
			return sl;
		}
		string get_ngay_muon(){
			return ngay_muon;
		}
		string get_ngay_tra(){
			return ngay_tra;
		}

//setter:
		void set_code_invoice(string data){
			this->code_invoice = data;
		}
		
		friend istream &operator >> (istream &is, Book_invoice &data){
			cout << "Nhap ma hoa don: ";
			getline(is, data.code_invoice);
			cout << "Nhap ten khach hang: ";
			getline(is, data.name_customer);
			cout << "Nhap ten sach: ";
			getline(is, data.name_book);
			cout << "Nhap so luong: ";
			is >> data.sl;
			cin.ignore(1000, '\n');
			cout << "Nhap ngay muon: ";
			getline(is, data.ngay_muon);
			cout << "Nhap ngay tra: ";
			getline(is, data.ngay_tra);

			return is;
		}
		
		friend ostream &operator << (ostream &os, Book_invoice &data){
			os << "Ma hoa don: " << data.code_invoice << "\n"
			   << "Ten khach hang: " << data.name_customer << "\n"
			   << "Ten sach: " << data.name_book << "\n"
			   << "Ngay muon: " << data.ngay_muon << "\n"
			   << "Ngay tra: " << data.ngay_tra << endl;
			   return os;
		}

};


// sort
template <class Type>
void Swap(Type &value1, Type &value2){
	Type tmp = value1;
	value1 = value2;
	value2 = tmp;
}

template <class Type, class Compare>
int pratition(vector<Type> &arr, int low, int high, Compare compare){
	Type pivot = arr[high];
	int i = low -1;
	for(int j = low; j < high; j++){
		if(compare(arr[j], pivot)){
			i++;
			Swap(arr[i], arr[j]);
		}
	}
	Swap(arr[i+1], arr[high]);
	return i+1;
}

template <class Type, class Compare>
void Quick_sort(vector <Type> &arr, int low, int high, Compare compare){
	if(low < high){
		int index = pratition(arr, low, high, compare);
		Quick_sort(arr, low, index - 1, compare);
		Quick_sort(arr, index + 1, high, compare);
	}
}
// khoi tao dieu kien so sanh
bool compare_book_by_name(Book &a, Book &b){
	return a.get_name_book() < b.get_name_book();
}
bool compare_book_by_sl(Book &a, Book &b){
	return a.get_sl() < b.get_sl();
}
bool compare_invoice_by_name_customer(Book_invoice &a, Book_invoice &b){
	return Sub(a.get_name_customer()) < Sub(b.get_name_customer());
}
bool compare_invoice_by_code_invoice(Book_invoice &a, Book_invoice &b){
	return a.get_code_invoice() < b.get_code_invoice();
}

class E_library{
	private:
		vector<Book> book;
		vector<Book_invoice> invoice; 
		int sl;
		
	public:
		E_library(int sl = 0){
			this->sl = sl;
		}

		
//getter:
		int get_size_book(){
			return book.size();
		}
		int get_size_invoice(){
			return invoice.size();
		}
		vector<Book>  &get_book(){
			return book;
		}
		
		
		void nhap_sach();
		void nhap_hoa_don();
		void xuat_sach();
		void xuat_hoa_hon();

		int find_max_sl_book();
		int find_min_sl_book();
		void show_request_max_min_book();
		void sort_by_book();
		void sort_by_invoice();

		int find_index_by_name_book(string name);
		void update_book_by_index( int index, Book data);

};

void E_library :: nhap_sach(){
	Book tmp;
	char check_input;
	do{
		cout << "\n=================================================================================================\n";
		cout << "Ban muon cap nhat thong tin tac pham trong thu vien: \n";
		do{
			cout << "[Y] : xac nhan cap nhat thong tin tac pham\n";
			cout << "[N] : ket thuc qua trinh cap nhat thong tin\n";
			cout << "Thong tin xac nhan: ";
			if(cin >> check_input){
				cin.ignore(1000, '\n');
				if(check_input != 'y' && check_input != 'Y' && check_input != 'n' && check_input != 'N')
					cout << "Ban muon lam dieu gi ?\n";
			}
		}while(check_input != 'y' && check_input != 'Y' && check_input != 'n' && check_input != 'N');
		if(check_input == 'y' || check_input == 'Y'){
			cout << " nhap thong tin tac pham thu " << book.size() + 1 << ": \n";
			cin >> tmp;
			book.push_back(tmp);
		}
	}while(check_input == 'y' || check_input == 'Y');
	cout << "ket thuc qua trinh nhap lieu\n";
	cout << "\n=================================================================================================\n";
}


void E_library :: nhap_hoa_don(){
	Book_invoice tmp;
	Book tmp2;
	char check_input;
	int check;
	do{
		cout << "\n=================================================================================================\n";
		cout << "Ban muon cap nhat thong tin hoa don: \n";
		do{
			cout << "[Y] : xac nhan cap nhat thong tin hoa don\n";
			cout << "[N] : ket thuc qua trinh cap nhat thong tin\n";
			cout << "Thong tin xac nhan: ";
			if(cin >> check_input){
				cin.ignore(1000, '\n');
				if(check_input != 'y' && check_input != 'Y' && check_input != 'n' && check_input != 'N')
					cout << "Ban muon lam dieu gi ?\n";
			}
		}while(check_input != 'y' && check_input != 'Y' && check_input != 'n' && check_input != 'N');
		if(check_input == 'y' || check_input == 'Y'){
			check = interface("Ban muon lam gi", 'M', 'T', "Muon sach", "Tra sach");
			cout << " nhap thong tin hoa don thu " << invoice.size() + 1 << ": \n";
			cin >> tmp;
			int index = find_index_by_name_book(tmp.get_name_book()), check_2 ;
			if(check == 1){
				if(index == -1){
					cout << "Khong tim thay sach o trong thu vien !!!\n";
				}
				else if(index != -1){
					if(book[index].get_sl() - tmp.get_sl() < 0){
						cout << "Khong du sach trong thu vien";
					}
					else{
						tmp.set_code_invoice("MUN" + tmp.get_code_invoice());
						invoice.push_back(tmp);
						book[index].set_sl(book[index].get_sl() - tmp.get_sl());
						cout << "Cap nhat hoa don thanh cong\n";
					}
				}
			}
			else if(check == 0){
				if(index == -1){
					cout << "Trong thu vien khong co quyen sach nay, vui long nhap thong tin day du:";
					cin >> tmp2;
					book.push_back(tmp2);
				}
				else{
					tmp.set_code_invoice("TRA" + tmp.get_code_invoice());
					invoice.push_back(tmp);
					book[index].set_sl(book[index].get_sl() + tmp.get_sl());
				}
				cout << "Cap nhat danh sach thanh cong\n";
			}
		}
	}while(check_input == 'y' || check_input == 'Y');
	cout << "ket thuc qua trinh nhap lieu\n";
	cout << "\n=================================================================================================\n";
}

void E_library :: xuat_sach(){
	int size = book.size();
	for(int i=0; i< size; i++){
		cout << "\n Thong tin tac pham " << i+1 << "\n"; 
		cout << book[i] << endl;
	}
	cout << "Ket thuc qua trinh xuat du lieu\n";
	cout << "\n=================================================================================================\n";	
}

void E_library :: xuat_hoa_hon(){
	int size = invoice.size();
	for(int i=0; i<size; i++){
		cout << "\n Thong tin hoa don " << i+1 << "\n";
		cout << invoice[i] << endl;
	}
	cout << "Ket thuc qua trinh xuat du lieu\n";
	cout << "\n=================================================================================================\n";
}

int E_library :: find_max_sl_book(){
	int max = 0, size = book.size();
	for(int i=0; i<size; i++){
		if(max < book[i].get_sl()){
			max = book[i].get_sl();
		}
	}
	return max;
}

int E_library :: find_min_sl_book(){
	int min = book[0].get_sl(), size = book.size();
	for(int i=0; i<size; i++){
		if(min > book[i].get_sl()){
			min = book[i].get_sl();
		}
	}
	return min;
}

void E_library :: show_request_max_min_book(){
	int tmp, value, size;
	tmp = interface("ban muon xem loai sach nao", '1', '0', "tac pham co so luong nhieu nhat", "tac pham co so luong it nhat");
	if(tmp == 1){
		value = find_max_sl_book();
		size = get_size_book();
	}
	else if(tmp == 0){
		value = find_min_sl_book();
		size = get_size_book();
	}

	for(int i=0; i<size; i++){
		cout << "\n Thong tin tac pham " << i+1 << "\n"; 
		if(book[i].get_sl() == value){
			cout << book[i] << endl;
		}
	}
	cout << "Ket thua qua trinh xuat du lieu\n";
	cout << "\n=================================================================================================\n";
}

void E_library :: sort_by_book(){
	int check = interface("Ban muon sap xep danh sach theo cach nao", '1', '0', "sap xep theo ten sach", "sap xep theo so luong sach");
	if(check == 1){
		Quick_sort(book, 0, book.size() - 1, compare_book_by_name);
	}
	else if(check == 0){
		Quick_sort(book, 0, book.size() - 1, compare_book_by_sl);
	}
	cout << "Da sap xep danh sach thanh cong\n";
	cout << "Ket thuc qua trinh sap xep";
	cout << "\n=================================================================================================\n";	
}

void E_library :: sort_by_invoice(){
	int check = interface("Ban muon sap xep danh sach theo cach nao", '1', '0', "sap xep theo ten khach hang", "sap xep theo ma hoa don");
	if(check == 1){
		Quick_sort(invoice, 0, invoice.size() - 1, compare_invoice_by_name_customer);
	}
	else if(check == 0){
		Quick_sort(invoice, 0, invoice.size() - 1, compare_invoice_by_code_invoice);
	}
	cout << "Da sap xep thanh cong";
	cout << "Ket thuc qua trinh sap xep";
	cout << "\n=================================================================================================\n";
}

int E_library :: find_index_by_name_book(string name){
	int size = book.size(), res = -1;
	for(int i=0; i<size; i++){
		if(book[i].get_name_book() == name){
			res = i;
			break;
		}
	}
	return res;
}

void E_library :: update_book_by_index(int index, Book data){
	book[index] = data; 
}

class App{
	private:
		E_library KHMT;
		
	public:
		void menu(){
			int option;
			do{
				cout << "\n";
			    cout << "	=  =   ===   ===    = \n";
			    cout << "	= =    ==    = =    = \n";
			    cout << "	==     ===   ===    = \n";
			    cout << "	= =    = =   = =    = \n";
			    cout << "	=  =   ===   ===   ===\n";
				cout << "\n==================MENU=======================\n";
				cout << "1| Them sach vao thu vien\n";
				cout << "2| Them don muon/tra\n";
				cout << "3| Xuat danh sach tac pham trong thu vien\n";
				cout << "4| Xuat danh sach thong tin don muon/tra\n";
				cout << "5| Xuat danh sach tac pham co so luong it(nhieu) nhat trong thu vien\n";
				cout << "6| Sap xep danh sach tac pham co trong thu vien\n";
				cout << "7| Sap xep danh sach hoa don\n";
				cout << "8| Tim ten sach\n";
				cout << "9| Cap nhat thong tin sach trong thu vien\n";
				cout << "10| thoat\n";
				cout << "thong tin xac nhan: ";
				cin >> option;
				
				switch(option){
					case 1:{
						KHMT.nhap_sach();
						break;
					}
					case 2:{
						KHMT.nhap_hoa_don();
						break;
					}
					case 3:{
						KHMT.xuat_sach();
						break;
					}
					case 4:{
						KHMT.xuat_hoa_hon();
						break;
					}
					case 5:{
						KHMT.show_request_max_min_book();
						break;
					}
					case 6:{
						KHMT.sort_by_book();
						break;
					}
					case 7:{
						KHMT.sort_by_invoice();
						break;
					}
					case 8:{
						string name;
						int index;
						do{
							cout << "nhap ten sach can tim: ";
							cin.ignore(1000,'\n');
							getline(cin, name);
							index = KHMT.find_index_by_name_book(name);
							if(index == -1){
								cout << "Khong co quyen sach ban can tim trong thu vien";
							}
							else if(index != -1){
								cout << "Quyen sach ban can tim: \n";
								cout << KHMT.get_book()[index];
							}
						}while(interface("Ban co muon tim sach khong", '1', '0', "co", "khong"));
						break;
					}
					case 9:{
						string name;
						int index;
						Book tmp;
						do{
							cout << "Nhap ten sach can sua: ";
							cin.ignore(1000, '\n');
							getline(cin, name);
							index = KHMT.find_index_by_name_book(name);
							if(index == -1){
								cout << "Khong the cap nhat thong tin\n";
							}
							else if(index != -1){
								cout << "Nhap thong tin moi: \n";
								cin >> tmp;
								KHMT.update_book_by_index(index, tmp);
								cout << "Cap nhat thong tin thanh cong\n";
							}
						}while(interface("Ban co muon sua thong tin khong", 'Y', 'N', "co", "khong"));
						break;
					}
					case 10:{
						cout << "Ket thuc chuong trinh -.-";
						break;
					}
					default :{
						cout << "lua chon khong hop le !!!\n";
						break;
					}
				}
			}while(option!= 10 );
		}
};

int main(){
	App main;
	main.menu();
}

/*
test_book:
1
y
MS003
Cong nghe phan mem
Nguyen van a
2020
15
y
MS001
Lap trinh huong doi tuong
Le thi B
2018
25
y
MS005
Co so du lieu
Tran van C
2023
10
y
MS002
Mang may tinh
Pham thi D
2021
50
y
MS004
Cau truc du lieu va giai thuat
Hoang van E
2019
30
n
*/
