#include <windows.h>
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

string azbuka = "абвгдѓежзѕијклљмнњопрстќуфхцчџш";

string golemi = "АБВГДЃЕЖЗЅИЈКЛЉМНЊОПРСТЌУФХЦЧЏШ";

string mkd(int i) {
    return azbuka.substr(2 * i, 2);
}

int rmkd(string c) {
    for (int i = 0; i < 31; i++) {
        if (c == mkd(i) || c == golemi.substr(2 * i, 2))
            return i;
    }
    return -1;
}

struct Node {
    Node* p[31];
    bool last;
    int broj;

    Node() {
        for (int i = 0; i < 31; i++)
            p[i] = nullptr;
        last = false;
        broj = 0;
    }

    ~Node() {
        for (int i = 0; i < 31; i++)
            delete p[i];
    }
};

void funk(Node* R, const string& s) {
    Node* curr = R;

    for (size_t i = 0; i < s.size(); i += 2) {
        int k = rmkd(s.substr(i, 2));
        if (k == -1)
            return;
    }

    for (size_t i = 0; i < s.size(); i += 2) {
        int k = rmkd(s.substr(i, 2));
        if (curr->p[k] == nullptr)
            curr->p[k] = new Node();
        curr = curr->p[k];
    }

    if (curr->last)
        return;

    curr->last = true;
    curr = R;
    curr->broj++;

    for (size_t i = 0; i < s.size(); i += 2) {
        int k = rmkd(s.substr(i, 2));
        curr = curr->p[k];
        curr->broj++;
    }
}

bool vnes(string& bukva) {
    HANDLE h = GetStdHandle(STD_INPUT_HANDLE);
    DWORD mode, n;
    if (!GetConsoleMode(h, &mode)) {
        if (!(cin >> bukva)) return false;
        if (bukva.size() == 1 && (unsigned char)bukva[0] >= 128) {
            wchar_t c;
            char buf[8];
            if (MultiByteToWideChar(1251, 0, bukva.data(), 1, &c, 1)) {
                int len = WideCharToMultiByte(CP_UTF8, 0, &c, 1, buf, 8, nullptr, nullptr);
                bukva.assign(buf, len);
            }
        }
        return true;
    }

    wchar_t red[128];
    cout.flush();
    if (!ReadConsoleW(h, red, 128, &n, nullptr))
        return false;

    while (n > 0 && (red[n-1] == L'\r' || red[n-1] == L'\n'))
        n--;

    char tekst[512];
    int len = WideCharToMultiByte(CP_UTF8, 0, red, n, tekst, 512, nullptr, nullptr);
    bukva.assign(tekst, len);
    return true;
}

void print(Node* R) {
    Node* curr = R;
    string bukva, zbor = "";

    while (true) {
        cout << "Внеси буква (0 за крај): ";
        if (!vnes(bukva) || bukva == "0")
            return;

        int k = rmkd(bukva);
        if (k == -1) {
            cout << "Внеси една буква со македонска тастатура." << endl;
            continue;
        }
        if (curr->p[k] == nullptr) {
            cout << "Пробај друга буква." << endl;
            continue;
        }

        curr = curr->p[k];
        zbor += mkd(k);

        if (curr->broj == 1) {
            while (!curr->last) {
                for (int i = 0; i < 31; i++) {
                    if (curr->p[i] != nullptr) {
                        zbor += mkd(i);
                        curr = curr->p[i];
                        break;
                    }
                }
            }
            cout << "Зборот е: " << zbor << endl;
            return;
        }

        cout << "Внесено: " << zbor << endl;
        if (curr->last)
            cout << "Ова е и цел збор." << endl;

        cout << "Следни букви: ";
        for (int i = 0; i < 31; i++) {
            if (curr->p[i] != nullptr)
                cout << mkd(i) << " ";
        }
        cout << endl;
    }
}

int main() {
    UINT stara = GetConsoleOutputCP();
    SetConsoleOutputCP(CP_UTF8);
    cout << "МК Речник | Кирилица" << endl;
    ifstream fajl("dictionary.txt");
    if (!fajl) {
        cout << "Не можам да го отворам dictionary.txt" << endl;
        return 1;
    }

    Node R;
    string s;
    while (fajl >> s) {
        if (s.substr(0, 3) == "\xEF\xBB\xBF")
            s.erase(0, 3);
        if (!s.empty())
            funk(&R, s);
    }

    if (R.broj == 0) {
        cout << "Нема зборови. Провери дали фајлот е UTF-8." << endl;
        return 1;
    }

    print(&R);
    DWORD mode;
    if (GetConsoleMode(GetStdHandle(STD_INPUT_HANDLE), &mode)) {
        cout << "Притисни Enter за излез." << endl;
        string kraj;
        vnes(kraj);
    }
    SetConsoleOutputCP(stara);
    return 0;
}
