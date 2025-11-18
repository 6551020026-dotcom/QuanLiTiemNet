// H? TH?NG QU?N LÍ TI?M NET
#include <iostream>
#include <string>
using namespace std;

//..............................LIST MÁY..................................
// T?O MÁY
struct May{
    string id;
    string tinhTrang;
    int gioBatdau;
    float giaTheogio;
};
struct nodeMay{
    May data;
    nodeMay *next;
};
// DANH SÁCH MÁY 
class listMay{
    public: 
        nodeMay *head, *tail;
        int size;
        listMay();
        nodeMay *createnodeMay(May n);
        void themDau(May &n);
        void themCuoi(May &n);
        void themBatky(May &n, int pos);
        bool xoaTheoid(string &id);
        nodeMay *timTheoid(string &id);
        nodeMay *timMaytrong();
        void hienthiMay();
        void doiTinhtrang(string &id, string &tt);
};
// KH?I T?O MÁY  
listMay::listMay(){
    head = tail = NULL;
    size = 0;
}
// T?O NODE MÁY M?I
nodeMay *listMay::createnodeMay(May n){
    nodeMay *p = new nodeMay;
    p->data = n;
    p->next = NULL;
    return p;
}
// THÊM MÁY VÀO Ð?U 
void listMay::themDau(May &n){
    if (head == NULL) {
        head = tail = createnodeMay(n);
    } else {
        nodeMay *p = createnodeMay(n);
        p->next = head;
        head = p;
    }    
    size++;
}
// THÊM MÁY VÀO CU?I 
void listMay::themCuoi(May &n){
    if (head == NULL){
       head = tail = createnodeMay(n);
    } else {
        nodeMay *p = createnodeMay(n);
        tail->next = p;
        tail = p;
    }
    size++;    
}
// THÊM MÁY VÀO B?T KÌ 
void listMay::themBatky(May &n, int pos){
    if(pos <= 0){
        themDau(n);
        return;
    }
    if(pos >= size){
        themCuoi(n);
        return;
    }
    nodeMay *p = head;
    for(int i = 0; i < pos - 1; i++)
        p = p->next;

    nodeMay *h = createnodeMay(n);
    h->next = p->next;
    p->next = h;
    size++;
}
// XÓA MÁY THEO ID 
bool listMay::xoaTheoid(string &id){
    if(head == NULL) return false;

    if(head->data.id == id){
        nodeMay* p = head;
        head = head->next;
        if(head == NULL) tail = NULL;
        delete p;
        size--;
        return true;
    }
    nodeMay* p = head;
    while(p->next && p->next->data.id != id)
        p = p->next;

    if(p->next == NULL) return false;

    nodeMay* h = p->next;
    p->next = h->next;
    if(h == tail) tail = p;
    delete h;
    size--;
    return true;
}
// TÌM MÁY THEO ID 
nodeMay *listMay::timTheoid(string &id){
    for(nodeMay *p = head; p != NULL; p = p->next){
        if(p->data.id == id)
            return p;
    }
    return NULL;
}
// TÌM MÁY TR?NG
nodeMay *listMay::timMaytrong(){
    for(nodeMay *p = head; p != NULL; p = p->next){
        // ch?p nh?n các giá tr? TR?NG, Trong, tr?ng, "TRONG", "Trong"
        string tt = p->data.tinhTrang;
        if(tt == "TR?NG" || tt == "TRONG" || tt == "Trong" || tt == "tr?ng" || tt == "Trong" || tt == "Trong " || tt == "TR?NG ")
            return p;
        // n?u dùng "Trong" nhu tru?c thì:
        if(p->data.tinhTrang == "Trong")
            return p;
    }
    return NULL;
}
// HI?N TH? MÁY RA MÀN HÌNH 
void listMay::hienthiMay(){
    cout << "\n DANH SÁCH MÁY \n";
    if(head == NULL){
        cout << "CHUA CÓ MÁY NÀO \n" << endl;
        return;
    }
    for(nodeMay *p = head; p != NULL; p = p->next){
        cout << " MÁY: " << p->data.id
             << " | TÌNH TR?NG: " << p->data.tinhTrang
             << " | GIÁ/H: " << p->data.giaTheogio;
        if(p->data.tinhTrang == "Dang choi" || p->data.tinhTrang == "ÐANG CHOI")
            cout << " | B?T Ð?U: " << p->data.gioBatdau;
        cout << endl;
    }
}
// Ð?I TÌNH TR?NG C?A MÁY 
void listMay::doiTinhtrang(string &id, string &tt){
    nodeMay *p = timTheoid(id);
    if(p)
        p->data.tinhTrang = tt;
}

// .......................QUEUE KHÁCH CH?.............................
// T?O NODE KHÁCH 
struct Khach{
    int stt;
    string ten;
};
struct nodeKhach{
    Khach data;
    nodeKhach *next;
};
// DANH SÁCH KHÁCH 
class queueKhach{
    public: 
        nodeKhach *headQ, *tailQ;
        int count;
        queueKhach();
        nodeKhach *createnodeKhach(Khach n);
        void enqueue(string &ten);
        string dequeue();
        void hienthiKhach();
        bool rong();
};
// T?O M?I CHO KHÁCH 
queueKhach::queueKhach(){
    headQ = tailQ = NULL;
    count = 0;
}
// T?O NODE M?I CHO KHÁCH 
nodeKhach *queueKhach::createnodeKhach(Khach n){
    nodeKhach *p = new nodeKhach;
    p->data = n;
    p->next = NULL;
    return p;
}
// CHÈN KHÁCH VÀO CU?I 
void queueKhach::enqueue(string &ten){
    Khach n;
    n.stt = ++count;
    n.ten = ten;

    nodeKhach *p = createnodeKhach(n);
    if(headQ == NULL){
        headQ = tailQ = p;
    }
    else{
        tailQ->next = p;
        tailQ = p;
    }
    cout << ten << " (stt " << n.stt << ") dã vào hàng ch?.\n";
}
// XÓA KHÁCH ? V? TRÍ Ð?U VÀ TR? TÊN KHÁCH V? HÀM 
string queueKhach::dequeue(){
    if(headQ == NULL) return "";

    nodeKhach *p = headQ;
    string ten = p->data.ten;

    headQ = headQ->next;
    if(headQ == NULL) tailQ = NULL;

    delete p;
    return ten;
}
// HI?N TH? KHÁCH RA MÁY 
void queueKhach::hienthiKhach(){
    cout << "\n HÀNG CH? KHÁCH \n";
    if(headQ == NULL){
        cout << "( không có khách dang ch?) \n "; 
        return ;
    }
    for(nodeKhach *p = headQ; p != NULL; p = p->next){
        cout << "STT " << p->data.stt << " | Ten: " << p->data.ten << endl;
    }
}
bool queueKhach::rong(){
    return headQ == NULL;
}

//...........................STACK HÓA ÐON..........................
// T?O NODE HÓA ÐON 
struct hoaDon{
    string tenKhach;
    string idMay;
    int gioChoi;
    float tien;
};
struct nodeHD{
    hoaDon data;
    nodeHD *next;
};
// DANH SÁCH HÓA ÐON 
class stackHD{
    public:
        nodeHD *top;
        stackHD();
        nodeHD *createnodeHD(hoaDon n);
        void push(string ten, string id, int gio, float tien);
        bool pop();
        void hienthiHD();
        bool rong();
};
// KH?I T?O M?I HÓA ÐON 
stackHD::stackHD(){
    top = NULL;
}
// T?O NODE M?I CHO HÓA ÐON 
nodeHD *stackHD::createnodeHD(hoaDon n){
    nodeHD *p = new nodeHD;
    p->data = n;
    p->next = NULL;
    return p;
}
// CHÈN HÓA ÐON VÀO Ð?U (stack LIFO)
void stackHD::push(string ten, string id, int gio, float tien){
    hoaDon n;
    n.tenKhach = ten;
    n.idMay = id;
    n.gioChoi = gio;
    n.tien = tien;

    nodeHD *p = createnodeHD(n);
    p->next = top;
    top = p;
}
// XÓA HÓA ÐON ? Ð?U VÀ TR? TRUE N?U CÓ 
bool stackHD::pop(){
    if(top == NULL){
        cout << "KHÔNG CÓ HÓA ÐON NÀO\n";
        return false;
    }
    cout << "\n HÓA ÐON M?I NH?T \n";
    cout << "Khách: " << top->data.tenKhach << endl;
    cout << "Máy: " << top->data.idMay << endl;
    cout << " Gi? Choi: " << top->data.gioChoi << endl;
    cout << " Ti?n: " << top->data.tien << " VND" << endl;
    nodeHD *p = top;
    top = top->next;
    delete p;
    return true;
}
void stackHD::hienthiHD(){
    cout << "\n T?T C? HÓA ÐON (m?i và cu) \n";
    if (top == NULL){
        cout << " KHÔNG CÓ HÓA ÐON \n";
        return;
    }
    int stt = 1;
    for(nodeHD *p = top; p != NULL; p = p->next){
        cout << stt++ << ") Tên: " << p->data.tenKhach
             << " | Máy: " << p->data.idMay
             << " | Gi?: " << p->data.gioChoi
             << " | Ti?n: " << p->data.tien << " VND\n";
    }
}
bool stackHD::rong(){
    return top == NULL;
}

//.....................MENU CHÍNH NANG CHÍNH .....................
listMay dsMay;
queueKhach hangCho;
stackHD dsHoadon;

//..............NH?P M?T MÁY M?I.............
void nhapMay(){
    May m;
    cout << " Nh?p mã máy: ";
    getline(cin, m.id);
    cout << " Nh?p tình tr?ng (TR?NG / ÐANG CHOI / B?O TRÌ): ";
    getline(cin, m.tinhTrang);
    cout << " Nh?p giá theo gi?: ";
    cin >> m.giaTheogio;
    cin.ignore();
    m.gioBatdau = 0;
    dsMay.themCuoi(m);
    cout << " Ðã thêm máy " << m.id << "\n";
}
//......................XÓA MÁY............................
void xoaMay(){
    string id;
    cout << " Nh?p mã máy c?n xóa: ";
    getline(cin, id);
    bool ok = dsMay.xoaTheoid(id);
    if(ok)
        cout << " Ðã xóa máy " << id << endl;
    else cout << " Không tìm th?y máy " << id << endl;
}
//....................THÊM KHÁCH HÀNG VÀO HÀNG CH?...............
void themKhachhang(){
    string ten;
    cout << " Nh?p tên khách: ";
    getline(cin, ten);
    hangCho.enqueue(ten);
}
//..................B?T Ð?U PHIÊN CHOI (t? queue)...........................
void batDauTuQueue(){
    if(hangCho.rong()){
        cout << "Hàng ch? r?ng. Không có khách d? g?i. \n";
        return;
    }
    string ten = hangCho.dequeue();
    nodeMay *m = dsMay.timMaytrong();
    if (m == NULL){
        cout << "H?t máy tr?ng. Ðua khách " << ten << " vào hàng ch? l?i.\n";
        hangCho.enqueue(ten);
        return;
    }
    int gio;
    cout << " Khách " << ten << " du?c x?p vào máy " << m->data.id << endl;
    cout << "Nh?p gi? b?t d?u (s? nguyên, vd: 9 cho 9:00): ";
    cin >> gio;
    cin.ignore();
    m->data.tinhTrang = "ÐANG CHOI";
    m->data.gioBatdau = gio;
    cout << " B?t d?u choi t?i máy " << m->data.id << " lúc " << gio << " \n ";
}
//..............B?T Ð?U PHIÊN CHOI TR?C TI?P...................
void batDauTrucTiep(){
    string ten;
    cout << " Nh?p tên khách:  ";
    getline(cin, ten);
    nodeMay *m = dsMay.timMaytrong();
    if(m == NULL){
        cout << "H?t máy tr?ng. Ðua vào hàng ch?\n";
        hangCho.enqueue(ten);
        return;
    }
    int gio;
    cout << "Máy tr?ng tìm th?y : " << m->data.id << endl;
    cout << "Nh?p gi? b?t d?u ( s? nguyên ): ";
    cin >> gio;
    cin.ignore();
    m->data.tinhTrang = "ÐANG CHOI";
    m->data.gioBatdau = gio;
    cout << ten << " dã b?t d?u choi trên máy " << m->data.id << " lúc " << gio << endl;
}
//...........K?T THÚC PHIÊN CHOI + TÍNH TI?N...................
void ketThucChoi(){
    string id;
    cout << " Nh?p mã máy k?t thúc: ";
    getline(cin, id);
    nodeMay *m = dsMay.timTheoid(id);
    if (m == NULL){
        cout << " Không tìm th?y máy. \n";
        return;
    }
    if (m->data.tinhTrang != "ÐANG CHOI"){
        cout << " Máy không dang có ngu?i choi. \n ";
        return;
    }
    int gioKet;
    cout << " Nh?p gi? k?t thúc (s? nguyên): ";
    cin >> gioKet;
    cin.ignore();
    int giotien = gioKet - m->data.gioBatdau;
    if(giotien <= 0) giotien = 1;
    float tien = giotien * m->data.giaTheogio;
    string tenTrongHD = "Khách";
    cout << " B?n mu?n nh?p tên khách cho hóa don ? (có hay không): ";
    string resp;
    getline(cin, resp);
    if(resp == "có" || resp == "Có" || resp == "co"){
        cout << " Nh?p tên khách: ";
        getline(cin, tenTrongHD);
    }
    cout << "\n TÍNH TIÊN \n";
    cout << " Máy: " << m->data.id << " | Gi? choi: " << giotien << " | Ti?n: " << tien << " VND\n";
    //...................PUSH HÓA ÐON...................
    dsHoadon.push(tenTrongHD, m->data.id, giotien, tien);
    //...................RESET MÁY......................
    m->data.tinhTrang = "TR?NG";
    m->data.gioBatdau = 0;
    // g?i khách k? ti?p n?u có 
    if (!hangCho.rong()){
        string next = hangCho.dequeue();
        int gioStart;
        cout << " Nh?p gi? b?t d?u cho khách " << next << " (s? nguyên): ";
        cin >> gioStart;
        cin.ignore();
        // tìm l?i máy tr?ng (n?u mu?n x?p cùng máy v?a reset, dùng m)
        // ? dây ta x?p vào máy v?a tr?ng (m)
        m->data.tinhTrang = "ÐANG CHOI";
        m->data.gioBatdau = gioStart;
        cout << next << " dã du?c x?p vào máy " << m->data.id << " lúc " << gioStart << endl;
    }
}
//.................XEM DANH SÁCH HÓA ÐON(STACK)...................
void hienThiHD(){
    dsHoadon.hienthiHD();
}
//.................XEM VÀ XÓA HÓA ÐON M?I NH?T(POP) ..............
void xemVaXoaHoaDonMoiNhat(){
    dsHoadon.pop();
}
//................TÌM MÁY TR?NG.....................
void timMaytrong(){
    nodeMay *m = dsMay.timMaytrong();
    if(m){
        cout << "Máy tr?ng tìm th?y: " << m->data.id << " | Giá/h: " << m->data.giaTheogio << endl;
    } else { 
        cout << " Không có máy tr?ng. \n";  
    }
}
// ......................,MENU QU?N LÍ............................
void menuQuanLyMay(){
    while(true){
        cout << "\n QU?N LÍ MÁY \n";
        cout << "1. Thêm máy \n";
        cout << "2. Xóa máy \n";
        cout << "3. Hi?n th? danh sách máy \n";
        cout << "4. Tìm máy tr?ng \n";
        cout << "5. Ð?i tình tr?ng máy \n";
        cout << "0. Tr? v? \n";
        cout << "Ch?n: ";
        int ch; cin >> ch; cin.ignore();
        if(ch == 0) break;
        if(ch == 1) nhapMay();
        else if(ch == 2) xoaMay();
        else if(ch == 3) dsMay.hienthiMay();
        else if(ch == 4) timMaytrong();
        else if(ch == 5){
            string id, tt;
            cout << "Nh?p mã máy: "; getline(cin, id);
            cout << "Nh?p tình tr?ng m?i (TR?NG / ÐANG CHOI / B?O TRÌ ): "; getline(cin, tt);
            dsMay.doiTinhtrang(id, tt);
            cout << "Ðã c?p nh?t.\n";
        }
        else cout << "Ch?n sai.\n";
    }
}
//.................MENU CON HÀNG CH?.......................
void menuHangCho(){
    while(true){
        cout << "\n--- HÀNG CH? ---\n";
        cout << "1. Thêm vào hàng ch?\n";
        cout << "2. Hi?n th? hàng ch?\n";
        cout << "0. Tr? v?\n";
        cout << "Ch?n: ";
        int ch; cin >> ch; cin.ignore();
        if(ch == 0) break;
        if(ch == 1) themKhachhang();
        else if(ch == 2) hangCho.hienthiKhach();
        else cout << "Ch?n sai.\n";
    }
}
//................MENU CON HÓA ÐON...........................
void menuHoaDon(){
    while(true){
        cout << "\n--- HÓA ÐON ---\n";
        cout << "1. Xem và xóa hóa don m?i nh?t\n";
        cout << "2. Hi?n th? toàn b? hóa don\n";
        cout << "0. Tr? v?\n";
        cout << "Ch?n: ";
        int ch; cin >> ch; cin.ignore();
        if(ch == 0) break;
        if(ch == 1) xemVaXoaHoaDonMoiNhat();
        else if(ch == 2) hienThiHD();
        else cout << "Ch?n sai.\n";
    }
}
void menuChinh(){
    while(true){
        cout << "\n===== QU?N LÝ TI?M NET   =====\n";
        cout << "1. Qu?n lí máy\n";
        cout << "2. Hàng ch? Khách\n";
        cout << "3. B?t d?u phiên choi (tu queue)\n";
        cout << "4. B?t d?u phiên choi (walk-in)\n";
        cout << "5. K?t thúc phiên choi và tính ti?n\n";
        cout << "6. Qu?n lí hóa don\n";
        cout << "0. Thoát\n";
        cout << "Ch?n: ";
        int ch; cin >> ch; cin.ignore();
        if(ch == 0) {
            cout << "Thoát chuong trình.\n";
            break;
        }
        switch(ch){
            case 1: menuQuanLyMay(); break;
            case 2: menuHangCho(); break;
            case 3: batDauTuQueue(); break;
            case 4: batDauTrucTiep(); break;
            case 5: ketThucChoi(); break;
            case 6: menuHoaDon(); break;
            default: cout << "Ch?n sai. Th? l?i.\n";
        }
    }
}
int main(){
    cout << "=== CHUONG TRÌNH QU?N LÝ TI?M NET ===\n";
    menuChinh();
    return 0;
}

