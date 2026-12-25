#include <iostream>
#include "ADUIN.h"

int main() {
    ListParent LP;
    ListChild LC;
    createListParent(LP);
    createListChild(LC);
    isiDataAwal(LP, LC);

    try {
        bool jalan = true;
        while (jalan) {
            int peran = -1;
            string kodeInstansi = "";
            bool berhasil = loginSimulasi(peran, kodeInstansi);

            if (peran == 0) {
                jalan = false;
            } else if (berhasil) {
                if (peran == PERAN_WARGA) menuWarga(LP, LC);
                else if (peran == PERAN_INSTANSI) menuInstansi(LP, LC, kodeInstansi);
                else if (peran == PERAN_ADMIN) menuAdmin(LP, LC);
            }
        }
    } catch (int) {
        cout << endl;
    }
    while (!isEmptyParent(LP)) deleteParent(LP, LP.first->info.kodeInstansi);
    while (!isEmptyChild(LC)) deleteChild(LP, LC, LC.first->info.idPengaduan);

    cout << "Terima kasih telah menggunakan ADUIN." << endl;
    return 0;
}
