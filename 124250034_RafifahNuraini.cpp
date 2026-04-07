#include <iostream>
#include <iomanip>

using namespace std;

struct databuku{
    char judul[100];
    int stok;
    int tahun;
};


int jmlhbuku = 0;
databuku dt[100];

void simpanData(){
    FILE *fp = fopen("data_buku.txt", "w");
    if (!fp) {
        return;
    }
    for (int i=0; i < jmlhbuku; i++){
        fprintf(fp, "%d %d %s\n", dt[i].stok, dt[i].tahun, dt[i].judul);
    }
    fclose(fp);
}


void bacaData(){
    FILE *fp = fopen("data_buku.txt", "r");
    if (!fp) return;

    while (jmlhbuku < 100) {
        if (fscanf(fp, "%d %d %[^\n]",
            &dt[jmlhbuku].stok,
            &dt[jmlhbuku].tahun,
            dt[jmlhbuku].judul) != 3) {
            break;
        }
        jmlhbuku++;
    }

    fclose(fp);
}

void tambahData() {
int input;
    
    if(jmlhbuku >= 100) {
        cout << "Data penuh! " << endl;
        return;
    }
    cout << setfill('=') << setw(44) << "" << endl;
	cout << setfill(' ') << setw(28) << "TAMBAH DATA BUKU" << endl;
	cout << setfill('=') << setw(44) << "" << endl;
	cout << setfill(' ');
    cout << "Jumlah data  : ";
    cin >> input;
    cin.ignore();


    for (int i =0; i < input; i++) {
    
    
    cout << left << setw(13) << "Judul Buku" << ": " ;
    cin.getline(dt[jmlhbuku].judul, 100);

    cout << left << setw(13) << "Stok" << ": "; 
    cin >> dt[jmlhbuku].stok;
    cin.ignore();

    cout << left << setw(13) << "Tahun" << ": "; 
    cin >> dt[jmlhbuku].tahun;
    cin.ignore();
     jmlhbuku++;
    }
    
        simpanData();
    

    cout<<"\nData berhasil disimpan ke file." << endl;
    cout << "Data berhasil ditambahkan!" << endl;
    cout << setfill('-') << setw(44) << "" << endl;


}
void bandingTahun(databuku arr[], int jmlhbuku, bool asc) {
    for (int i = 0; i < jmlhbuku - 1; i++) {
        for (int j = 0; j < jmlhbuku - 1 - i; j++){
                if ((asc && arr[j].tahun > arr[j+1].tahun) || (!asc && arr[j].tahun < arr[j+1].tahun)) {

            
                databuku db = arr[j];
                arr[j] = arr[j+1];
                arr[j+1]= db;
                }
            }
        }
    cout << setfill('=') << setw(44) << "" << endl;
	cout << setfill(' ');
    cout << left;
 
    cout << setw(24) << "Judul Buku"
		 << setw(10) << "Stok"
		 << setw(10) << "Tahun" << endl;

	cout << setfill('-') << setw(44) << "" << endl;
	
	cout << setfill(' ');
	cout << left;
	for (int i = 0; i < jmlhbuku; i++) {
		cout << left << setw(24) << arr[i].judul
			 << setw(10) << arr[i].stok
			 << setw(10) << arr[i].tahun << endl;
	}

	cout << setfill('=') << setw(44) << "" << endl;
	cout << setfill(' ');
	cout << left;
	cout << setw(24) << "Total Data Buku"
		 << ": " << jmlhbuku << endl;
}
        

int bandingData(const char* a, const char* b) {
    int i = 0;
    while(a[i] && b[i]){
        if(a[i] != b[i]){ 
            return a[i] - b[i];
        }
        i++;
    }
    return a[i] - b[i];
}
void sortJudul(databuku arr[], int jmlhbuku) {
    for (int i=0; i < jmlhbuku - 1; i++) {
        for(int j=0; j < jmlhbuku - 1 -i; j++) {
            if(bandingData(arr[j].judul, arr[j+1].judul) > 0){
                databuku db= arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = db;
            }
        }
    }
}
void tampilData(){

    int pilih;
    if (jmlhbuku == 0) {
        cout << "Belum ada data buku" << endl;
        return;
    }
    else {
        cout << setfill('=') << setw(44) << "" << endl;
        cout << right;
		cout << setfill(' ') << setw(31) << "TAMPIL DATA BUKU" << endl;
		cout << setfill('=') << setw(44) << "" << endl;
		cout << setfill(' ');
        cout << left << setw(6) << "1." << "Tahun Terlama (Ascending)\n";
        cout << left << setw(6) << "2." << "Tahun Terbaru (Descending)\n";
        cout << "Pilih: ";
        cin >> pilih;
        cin.ignore();
        cout << endl;

        databuku db[100];
        for (int i=0; i < jmlhbuku; i++) {
            db[i] = dt[i];
        }
        
        if (pilih == 1) { // asc
            cout << "Data diurutkan dari Tahun Terlama ke Terbaru" << endl;
        }
        else if (pilih == 2) { //desc
            cout << "Data diurutkan dari Tahun Terbaru ke Terlama" << endl;
        }
        else {
         cout << "Pilihan tidak valid";
            return;
        }
        cout << endl;
        bandingTahun(db, jmlhbuku, pilih == 1);

    }

        
    }




bool samaTeks(const char* a, const char* b) {
    int i = 0;
     while (a[i] && b[i]) {
        char ca = a[i];
        char cb = b[i];
        if (ca >= 'A' && ca <= 'Z') {
			ca += 32;
		}
        if (cb >= 'A' && cb <= 'Z') {
			cb += 32;
		}
        if (ca != cb) {
			 return false;
		 }
        i++;
    }
    return a[i] == b[i];
    }

int sequentialSearch(const char* cari) {
    

    for (int i =0; i < jmlhbuku; i++) {
        if(samaTeks(dt[i].judul, cari)){
            return i;            
        }
    }
    return -1;
}
int binarySearch(databuku arr[], int jmlhbuku, const char* cari) {
    int kiri=0;
    int kanan= jmlhbuku - 1;
    
    while(kiri <= kanan) {
        int mid = (kiri + kanan) / 2;
        int banding = bandingData(arr[mid].judul, cari);

        if(banding == 0) {
            return mid;
        }
        else if(banding < 0) {
            kiri = mid + 1;
            
        }
        else {
            kanan = mid - 1;
        }
    }
    return -1;
}


void cariBuku(){
    int pilih;
    char cari[100];
    
    if (jmlhbuku == 0) {
        cout << "Belum ada buku" << endl;
        return;
    } 
        cout << setfill('=') << setw(44) << "" << endl;
        cout << right;
		cout << setfill(' ') << setw(26) << "CARI BUKU" << endl;
		cout << setfill('=') << setw(44) << "" << endl;
		cout << setfill(' ');
        cout << left << setw(6) << "1." << "Sequential Search\n";
		cout << left << setw(6) << "2." << "Binary Search\n";
		cout << "Pilih metode" << ": ";
        cin >> pilih;
        cin.ignore();
        if (pilih != 1 && pilih !=2) {
            cout << "Pilihan tidak valid" << endl;
            return;
        }

        cout << "Masukkan judul buku: ";
        cin.getline(cari,100);

        if(pilih == 1) {
            int posisi = sequentialSearch(cari);

            if (posisi == -1){
                cout << "Buku tidak ditemukan" << endl;
            }else{
            cout << setfill('=') << setw(44) << "" << endl;
			cout << setfill(' ');

			cout << left << setw(24) << "Judul"
				 << setw(10) << "Stok"
				 << setw(10) << "Tahun" << endl;

			cout << setfill('=') << setw(44) << "" << endl;
			cout << setfill(' ');

			cout << left << setw(24) << dt[posisi].judul
				 << setw(10) << dt[posisi].stok
				 << setw(10) << dt[posisi].tahun << endl;

			
            }

        }
    else if(pilih == 2) {
        databuku db[100];
        for (int i = 0; i < jmlhbuku; i++) {
            db[i]= dt[i];
        }
        sortJudul(db, jmlhbuku);
        int posisi = binarySearch(db, jmlhbuku, cari);

        
        if (posisi == -1) {
            cout << "Buku tidak ditemukan.\n";
        }
        else {
            cout << setfill('=') << setw(44) << "" << endl;
			cout << setfill(' ');

			cout << left << setw(24) << "Judul"
				 << setw(10) << "Stok"
				 << setw(10) << "Tahun" << endl;

			cout << setfill('=') << setw(44) << "" << endl;
			cout << setfill(' ');

			cout << left << setw(24) << db[posisi].judul
				 << setw(10) << db[posisi].stok
				 << setw(10) << db[posisi].tahun << endl;

			
            }
        }
    }

        
    
void updateStok(){
    int stokBaru;
    char cari[100];
    if(jmlhbuku == 0) {
        cout << "Belum ada data buku" << endl;
        return;

    }
    
        cout << setfill('=') << setw(44) << "" << endl;
        cout << right;
		cout << setfill(' ') << setw(26) << "UPDATE STOK" << endl;
		cout << setfill('=') << setw(44) << "" << endl;
		cout << setfill(' ');
        cout << "Masukkan judul Buku: ";
        cin.getline(cari,100);
        cout << endl;

        int posisi = sequentialSearch(cari);
        if (posisi == -1) {
            cout << "Buku tidak ditemukan" ;
            return;
        }
        cout << "Data Saat Ini : " << endl;
        cout << "Judul         : " << dt[posisi].judul << endl;
        cout << "Stok          : " << dt[posisi].stok << endl;
        cout << "Tahun         : " << dt[posisi].tahun << endl;
        cout << endl;
        cout << "Masukkan stok baru : ";
        cin >> stokBaru;
        cin.ignore();
        cout << "Data berhasil disimpan ke file." << endl;
		cout << endl;
        if (stokBaru < 0) {
            cout << "Stok tidak boleh kurang dari 0" << endl;

            return;
    }
        dt[posisi].stok = stokBaru;
        simpanData();
        cout << "Stok berhasil diupdate!" << endl;
        cout << "Stok baru: " << stokBaru<< endl;
        cout << endl;
    


    
}
void keluar(){
        cout << setfill('=') << setw(44) << "" << endl;
		cout << setfill(' ') << setw(36) << "Terimakasih telah menggunakan" << endl;
		cout << setw(36) << "Sistem Manajemen Buku Sekolah" << endl;
		cout << setfill('=') << setw(44) << "" << endl;
		cout << setfill(' ');
    return;

}

int main() {
    int pilih;
    bacaData();
    do{
        cout << "\n============================================\n";
        cout << "         SISTEM MANAJEMEN DATA BUKU\n";
        cout << "============================================\n";
        cout << "  1. Tambah Buku\n";
        cout << "  2. Tampilkan Buku\n";
        cout << "  3. Cari Buku\n";
        cout << "  4. Update Stok\n";
        cout << "  5. Keluar\n";
        cout << "============================================\n";
        cout << "Pilih Menu :";
        cin >> pilih ;
        cin.ignore();
        cout << endl;

        if (pilih == 1) {
            tambahData();
        }
        else if (pilih == 2) {
            tampilData();
        } 
        else if (pilih == 3) {
            cariBuku();
        }
        else if (pilih == 4) {
            updateStok();
        }
        else if (pilih == 5){
            keluar();
        }
        else {
            cout << "Pilihan tidak valid" << endl;
        }
    } while (pilih != 5);
}
