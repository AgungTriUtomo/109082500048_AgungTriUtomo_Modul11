#include "multilist.h"

int main() {
    listinduk L;
    address P1, P2, P3, Q;
    address_anak A, B;

    CreateList(L);

    cout << "=== 1. Insert induk (insertLast) ===" << endl;
    insertLast(L, alokasi(1));
    insertLast(L, alokasi(2));
    insertLast(L, alokasi(3));
    printInfo(L);
    cout << "Jumlah induk : " << nbList(L) << endl << endl;

    cout << "=== 2. Insert anak pada induk 1 dan induk 3 ===" << endl;
    P1 = findElm(L, 1);
    insertLastAnak(P1->lanak, alokasiAnak(11));
    insertLastAnak(P1->lanak, alokasiAnak(12));
    insertLastAnak(P1->lanak, alokasiAnak(13));
    P3 = findElm(L, 3);
    insertLastAnak(P3->lanak, alokasiAnak(31));
    insertLastAnak(P3->lanak, alokasiAnak(32));
    printInfo(L);
    cout << endl;

    cout << "=== 3. insertFirstAnak dan insertAfterAnak pada induk 1 ===" << endl;
    insertFirstAnak(P1->lanak, alokasiAnak(10));
    A = findElm(P1->lanak, 11);
    insertAfterAnak(P1->lanak, alokasiAnak(111), A);
    printInfoAnak(P1->lanak);
    cout << "Jumlah anak induk 1 : " << nbListAnak(P1->lanak) << endl << endl;

    cout << "=== 4. Pencarian ===" << endl;
    P2 = findElm(L, 2);
    cout << "Induk 2 " << (P2 != Nil ? "ditemukan" : "tidak ditemukan") << endl;
    cout << "Induk 9 " << (findElm(L, 9) != Nil ? "ditemukan" : "tidak ditemukan") << endl;
    A = findElm(P1->lanak, 12);
    cout << "Anak 12 di induk 1 " << (A != Nil ? "ditemukan" : "tidak ditemukan") << endl;
    B = findBeforeAnak(P1->lanak, 12, A);
    if (B != Nil) cout << "Elemen sebelum anak 12 : " << B->info << endl;
    Q = findBefore(L, P3);
    if (Q != Nil) cout << "Induk sebelum induk 3 : " << Q->info << endl;
    cout << endl;

    cout << "=== 5. Delete anak pada induk 1 ===" << endl;
    delLastAnak(P1->lanak, B);
    cout << "delLastAnak -> " << B->info << " dihapus" << endl;
    dealokasiAnak(B);
    delFirstAnak(P1->lanak, B);
    cout << "delFirstAnak -> " << B->info << " dihapus" << endl;
    dealokasiAnak(B);
    delPAnak(P1->lanak, 12);
    cout << "delPAnak(12) -> anak 12 dihapus" << endl;
    printInfo(L);
    cout << endl;

    cout << "=== 6. Delete induk 1 (anaknya ikut terhapus) ===" << endl;
    delP(L, 1);
    printInfo(L);
    cout << "Jumlah induk : " << nbList(L) << endl << endl;

    cout << "=== 7. insertFirst dan delLast induk ===" << endl;
    insertFirst(L, alokasi(0));
    delLast(L, Q);
    cout << "delLast -> induk " << Q->info << " dihapus beserta anak-anaknya" << endl;
    dealokasi(Q);
    printInfo(L);
    cout << endl;

    cout << "=== 8. delAll ===" << endl;
    delAll(L);
    printInfo(L);
    return 0;
}
