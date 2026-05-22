#include <iostream>
using namespace std;

// Struct BST untuk menyimpan data lagu
struct Lagu{
    string judul,penyanyi,durasi;
    int tahun;
    Lagu *kiri,*kanan;
};

// Struct Queue untuk playlist
struct Playlist{
    string judul;
    Playlist *next;
};

// Struct Stack untuk riwayat lagu
struct Riwayat{
    string judul;
    Riwayat *next;
};

// Root BST
Lagu *root=NULL;

// Pointer depan dan belakang queue playlist
Playlist *depan=NULL,*belakang=NULL;

// Pointer atas stack riwayat
Riwayat *atas=NULL;

// Function menampilkan data lagu
void tampilData(Lagu *node){
    cout<<"=====================\n";
    cout<<"Judul    : "<<node->judul<<endl;
    cout<<"Penyanyi : "<<node->penyanyi<<endl;
    cout<<"Durasi   : "<<node->durasi<<endl;
    cout<<"Tahun    : "<<node->tahun<<endl;
}

// Function membuat node lagu baru
Lagu* buatNode(string judul,string penyanyi,string durasi,int tahun){

    Lagu *baru=new Lagu;

    baru->judul=judul;
    baru->penyanyi=penyanyi;
    baru->durasi=durasi;
    baru->tahun=tahun;

    baru->kiri=NULL;
    baru->kanan=NULL;

    return baru;
}

// Function menambahkan lagu ke BST
Lagu* tambahLagu(Lagu *root,string judul,string penyanyi,string durasi,int tahun){

    // Jika root kosong maka buat node baru
    if(root==NULL){
        return buatNode(judul,penyanyi,durasi,tahun);
    }

    // Masuk ke kiri jika judul lebih kecil
    if(judul < root->judul){
        root->kiri=tambahLagu(root->kiri,judul,penyanyi,durasi,tahun);
    }

    // Masuk ke kanan jika judul lebih besar
    else if(judul > root->judul){
        root->kanan=tambahLagu(root->kanan,judul,penyanyi,durasi,tahun);
    }

    // Jika judul sama
    else{
        cout<<"Judul sudah ada\n";
    }

    return root;
}

// Traversal inorder
void inorder(Lagu *root){

    if(root!=NULL){

        inorder(root->kiri);

        tampilData(root);

        inorder(root->kanan);
    }
}

// Traversal preorder
void preorder(Lagu *root){

    if(root!=NULL){

        tampilData(root);

        preorder(root->kiri);
        preorder(root->kanan);
    }
}

// Traversal postorder
void postorder(Lagu *root){

    if(root!=NULL){

        postorder(root->kiri);
        postorder(root->kanan);

        tampilData(root);
    }
}

// Function mencari lagu berdasarkan judul
void cariLagu(Lagu *root,string judul){

    // Jika data kosong
    if(root==NULL){
        cout<<"Lagu tidak ditemukan\n";
        return;
    }

    // Jika lagu ditemukan
    if(judul==root->judul){

        cout<<"\nLagu ditemukan\n";

        tampilData(root);
    }

    // Cari ke kiri
    else if(judul < root->judul){
        cariLagu(root->kiri,judul);
    }

    // Cari ke kanan
    else{
        cariLagu(root->kanan,judul);
    }
}

// Mencari node terkecil
Lagu* cariKecil(Lagu *root){

    while(root->kiri!=NULL){
        root=root->kiri;
    }

    return root;
}

// Function menghapus lagu
Lagu* hapusLagu(Lagu *root,string judul){

    if(root==NULL){
        return NULL;
    }

    // Cari ke kiri
    if(judul < root->judul){
        root->kiri=hapusLagu(root->kiri,judul);
    }

    // Cari ke kanan
    else if(judul > root->judul){
        root->kanan=hapusLagu(root->kanan,judul);
    }

    else{

        // Jika node tidak punya anak
        if(root->kiri==NULL && root->kanan==NULL){

            delete root;
            return NULL;
        }

        // Jika hanya punya anak kanan
        else if(root->kiri==NULL){

            Lagu *sementara=root->kanan;

            delete root;

            return sementara;
        }

        // Jika hanya punya anak kiri
        else if(root->kanan==NULL){

            Lagu *sementara=root->kiri;

            delete root;

            return sementara;
        }

        // Jika punya dua anak
        Lagu *sementara=cariKecil(root->kanan);

        root->judul=sementara->judul;
        root->penyanyi=sementara->penyanyi;
        root->durasi=sementara->durasi;
        root->tahun=sementara->tahun;

        root->kanan=hapusLagu(root->kanan,sementara->judul);
    }

    return root;
}

// Menambahkan lagu ke playlist queue
void tambahPlaylist(){

    string judul;

    cin.ignore();

    cout<<"Masukkan judul lagu: ";
    getline(cin,judul);

    Playlist *baru=new Playlist;

    baru->judul=judul;
    baru->next=NULL;

    // Jika playlist kosong
    if(depan==NULL){

        depan=belakang=baru;
    }

    // Tambah ke belakang queue
    else{

        belakang->next=baru;
        belakang=baru;
    }

    cout<<"Lagu masuk playlist\n";
}

// Menampilkan playlist
void tampilPlaylist(){

    if(depan==NULL){

        cout<<"Playlist kosong\n";
        return;
    }

    Playlist *sementara=depan;

    cout<<"\n=== Playlist ===\n";

    while(sementara!=NULL){

        cout<<"- "<<sementara->judul<<endl;

        sementara=sementara->next;
    }
}

// Menambahkan lagu ke stack riwayat
void tambahRiwayat(string judul){

    Riwayat *baru=new Riwayat;

    baru->judul=judul;
    baru->next=atas;

    atas=baru;
}

// Menampilkan riwayat lagu
void tampilRiwayat(){

    if(atas==NULL){

        cout<<"Belum ada riwayat\n";
        return;
    }

    Riwayat *sementara=atas;

    cout<<"\n=== Riwayat Lagu ===\n";

    while(sementara!=NULL){

        cout<<"- "<<sementara->judul<<endl;

        sementara=sementara->next;
    }
}

// Memutar lagu dari playlist
void putarLagu(){

    if(depan==NULL){

        cout<<"Playlist kosong\n";
        return;
    }

    cout<<"Memutar lagu: "<<depan->judul<<endl;

    // Simpan ke riwayat
    tambahRiwayat(depan->judul);

    Playlist *hapus=depan;

    depan=depan->next;

    delete hapus;

    if(depan==NULL){
        belakang=NULL;
    }
}

// Replay lagu
void replayLagu(){

    string judul;
    int replay;

    cin.ignore();

    cout<<"Masukkan judul lagu: ";
    getline(cin,judul);

    cout<<"Jumlah replay: ";
    cin>>replay;

    // Perulangan replay
    for(int i=1;i<=replay;i++){

        cout<<"Replay ke-"<<i<<" : "<<judul<<endl;
    }
}

// Main program
int main(){

    int pilih;

    do{

        cout<<"\n====== 2PLAY ======\n";
        cout<<"1. Tambah Lagu\n";
        cout<<"2. Tampilkan Lagu\n";
        cout<<"3. Cari Lagu\n";
        cout<<"4. Tambah Playlist\n";
        cout<<"5. Tampilkan Playlist\n";
        cout<<"6. Putar Lagu\n";
        cout<<"7. Replay Lagu\n";
        cout<<"8. Riwayat Lagu\n";
        cout<<"9. Hapus Lagu\n";
        cout<<"10. Keluar\n";
        cout<<"Pilih: ";

        cin>>pilih;

        // Menu tambah lagu
        if(pilih==1){

            string judul,penyanyi,durasi;
            int tahun;

            cin.ignore();

            cout<<"Judul Lagu    : ";
            getline(cin,judul);

            cout<<"Nama Penyanyi : ";
            getline(cin,penyanyi);

            cout<<"Durasi Lagu   : ";
            getline(cin,durasi);

            cout<<"Tahun Terbit  : ";
            cin>>tahun;

            root=tambahLagu(root,judul,penyanyi,durasi,tahun);

            cout<<"Lagu berhasil ditambahkan\n";
        }

        // Menu tampil lagu
        else if(pilih==2){

            int tampil;

            cout<<"\n1. Inorder\n";
            cout<<"2. Preorder\n";
            cout<<"3. Postorder\n";
            cout<<"Pilih: ";

            cin>>tampil;

            if(tampil==1){
                inorder(root);
            }

            else if(tampil==2){
                preorder(root);
            }

            else if(tampil==3){
                postorder(root);
            }
        }

        // Menu cari lagu
        else if(pilih==3){

            string judul;

            cin.ignore();

            cout<<"Masukkan judul lagu: ";
            getline(cin,judul);

            cariLagu(root,judul);
        }

        // Menu tambah playlist
        else if(pilih==4){
            tambahPlaylist();
        }

        // Menu tampil playlist
        else if(pilih==5){
            tampilPlaylist();
        }

        // Menu putar lagu
        else if(pilih==6){
            putarLagu();
        }

        // Menu replay lagu
        else if(pilih==7){
            replayLagu();
        }

        // Menu riwayat lagu
        else if(pilih==8){
            tampilRiwayat();
        }

        // Menu hapus lagu
        else if(pilih==9){

            string judul;

            cin.ignore();

            cout<<"Masukkan judul lagu: ";
            getline(cin,judul);

            root=hapusLagu(root,judul);

            cout<<"Lagu berhasil dihapus\n";
        }

    }while(pilih!=10);

    return 0;
}
