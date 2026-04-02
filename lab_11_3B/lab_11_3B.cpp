#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <Windows.h>

using namespace std;


enum Spec { ME, MF, FI, IM, KN };
const char* SpecStr[] = { "МЕ", "МФ", "ФІ", "ІМ", "КН" };

struct Student {
    char prizv[64]; 
    unsigned kurs;
    Spec spec;
    unsigned phys;
    unsigned math;
    union {
        unsigned program;    // для КН
        unsigned nummethtod; // для ІМ
        unsigned pedagogy;   // для інших спеціальностей
    };
};


void Create(const char* fName);
void Print(const char* fName);
unsigned GetThirdGrade(const Student& s);
bool IsGreater(const Student& a, const Student& b);
void Sort(const char* fName);
void IndexSort(const char* fName, const char* idxName);
void PrintIndexed(const char* fName, const char* idxName);
int BinSearch(const char* fName, const char* prizv, Spec spec, unsigned thirdGrade);

int main() {
  
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    char fName[100];
    char idxName[] = "index.dat";
    cout << "Введіть ім'я файлу даних: "; cin >> fName;

    int menuItem;
    do {
        cout << "\nМеню:" << endl;
        cout << "[1] Створити/Доповнити файл" << endl;
        cout << "[2] Вивести вміст файлу" << endl;
        cout << "[3] Фізичне впорядкування (у файлі)" << endl;
        cout << "[4] Індексне впорядкування та вивід" << endl;
        cout << "[5] Бінарний пошук" << endl;
        cout << "[0] Вихід" << endl;
        cout << "Вибір: ";

        if (!(cin >> menuItem)) { 
            cin.clear();
            cin.ignore(MAXSHORT, '\n');
            menuItem = -1;
        }

        switch (menuItem) {
        case 1: Create(fName); break;
        case 2: Print(fName); break;
        case 3: Sort(fName); cout << "Файл впорядковано фізично." << endl; break;
        case 4:
            IndexSort(fName, idxName);
            PrintIndexed(fName, idxName);
            break;
        case 5: {
            char searchPrizv[64];
            int s;
            unsigned searchGrade;
            cin.ignore(MAXSHORT, '\n'); 
            cout << "Прізвище: "; cin.getline(searchPrizv, 64);
            cout << "Спеціальність (0-ME, 1-MF, 2-FI, 3-IM, 4-KN): "; cin >> s;
            cout << "Оцінка з 3-ї дисципліни: "; cin >> searchGrade;
            cout << endl;
            int res = BinSearch(fName, searchPrizv, (Spec)s, searchGrade);
            if (res != -1) cout << "Знайдено в позиції: " << res + 1 << endl;
            else cout << "Студента не знайдено." << endl;
            break;
        }
        }
    } while (menuItem != 0);

    return 0;
}

unsigned GetThirdGrade(const Student& s) {
    if (s.spec == KN) return s.program;
    if (s.spec == IM) return s.nummethtod;
    return s.pedagogy;
}

void Create(const char* fName) {
    ofstream f(fName, ios::binary | ios::app); 
    char ch;
    do {
        Student s;
        cin.ignore(MAXSHORT, '\n');
		cout << "Студент #" << (f.tellp() / sizeof(Student)) + 1 << endl;   
        cout << "Прізвище: "; cin.getline(s.prizv, 64);
        cout << "Курс: "; cin >> s.kurs;
        int spec;
        cout << "Спеціальність (0-ME, 1-MF, 2-FI, 3-IM, 4-KN): "; cin >> spec;
        s.spec = (Spec)spec;
        cout << "Оцінка з фізики: "; cin >> s.phys;
        cout << "Оцінка з математики: "; cin >> s.math;

        if (s.spec == KN) { cout << "Оцінка з програмування: "; cin >> s.program; }
        else if (s.spec == IM) { cout << "Оцінка з чис. методів: "; cin >> s.nummethtod; }
        else { cout << "Оцінка з педагогіки: "; cin >> s.pedagogy; }

        f.write((char*)&s, sizeof(Student));
        cout << "Продовжити? (y/n): "; cin >> ch;
    } while (ch == 'y' || ch == 'Y');
    f.close();
}

void Print(const char* fName) {
    ifstream f(fName, ios::binary);
    if (!f) { cout << "Файл не знайдено!" << endl; return; }

    Student s;
    int i = 1;
    cout << "\n" << string(65, '=') << endl;
    cout << "| # |   Прізвище   | Кур | Спец | Фіз | Мат | Прог | Числ | Пед |" << endl;
    cout << string(65, '-') << endl;

    while (f.read((char*)&s, sizeof(Student))) { 
        cout <<  "|" << setw(2) << i++ 
             << " | " << setw(12) << s.prizv 
             << " | " << setw(3) << s.kurs 
             << " | " << setw(4) << SpecStr[s.spec] 
             << " | " << setw(3) << s.phys 
             << " | " << setw(3) << s.math 
             << " | ";

        if (s.spec == KN) 
                cout << setw(4) << s.program 
            << " | " << setw(4) << "-" 
            << " | " << setw(4) << "-" << "|";
        else if (s.spec == IM) 
            cout << setw(4) << "-" 
                 << " | " << setw(4) << s.nummethtod 
                 << " | " << setw(4) << "-" << "|";
        else 
                cout << setw(4) << "-" 
                     << " | " << setw(4) << "-"
                     << " | " << setw(4) << s.pedagogy << "|";
        cout << endl;
    }
    cout << string(65, '=') << endl;
    f.close();
}

bool IsGreater(const Student& a, const Student& b) {
   
    unsigned g1 = GetThirdGrade(a), g2 = GetThirdGrade(b);
    if (g1 < g2) return true;
    if (g1 > g2) return false;
    if (a.spec > b.spec) return true;
    if (a.spec < b.spec) return false;
    return strcmp(a.prizv, b.prizv) > 0;
}

void Sort(const char* fName) {
    fstream f(fName, ios::binary | ios::in | ios::out);
    if (!f) return;
	f.seekg(0, ios::end); // Переміщуємо вказівник на кінець файлу, щоб визначити кількість записів 
	int size = (int)f.tellg() / sizeof(Student); // Кількість записів у файлі 

    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            Student s1, s2;
            f.seekg(j * sizeof(Student)); 
            f.read((char*)&s1, sizeof(Student));
            f.read((char*)&s2, sizeof(Student));

            if (IsGreater(s1, s2)) {
				f.seekp(j * sizeof(Student)); // Повертаємося до позиції першого запису
				f.write((char*)&s2, sizeof(Student)); // Записуємо другий запис на позицію першого
				f.write((char*)&s1, sizeof(Student)); // Записуємо перший запис на позицію другого
            }
        }
    }
    f.close();
}

void IndexSort(const char* fName, const char* idxName) {
    ifstream f(fName, ios::binary);
    if (!f) return;
    f.seekg(0, ios::end);
    int n = (int)f.tellg() / sizeof(Student);

    if (n <= 0) return; 

    int* I = new int[n];
    for (int i = 0; i < n; i++) I[i] = i;


    for (int i = 1; i < n; i++) {
        int val = I[i];
        Student si;
        f.clear();
        f.seekg(val * sizeof(Student));
        f.read((char*)&si, sizeof(Student));

        int j = i - 1;
        while (j >= 0) {
            Student sj;
            f.clear();
            f.seekg(I[j] * sizeof(Student));
            f.read((char*)&sj, sizeof(Student));

            if (IsGreater(sj, si)) { 
                I[j + 1] = I[j];
                j--;
            }
            else break;
        }
        I[j + 1] = val;
    }

    ofstream idxF(idxName, ios::binary | ios::trunc);
    idxF.write((char*)I, n * sizeof(int));

    delete[] I;
    f.close();
    idxF.close();
}

void PrintIndexed(const char* fName, const char* idxName) {
    ifstream f(fName, ios::binary);
    ifstream idxF(idxName, ios::binary);

    if (!f || !idxF)
    {
        cout << "Помилка відкриття/зчитування файлу!" << endl;
        return;
    }

    idxF.seekg(0, ios::end);
	int n = (int)idxF.tellg() / sizeof(int); // Кількість індексів
    idxF.seekg(0);

    cout << "\n--- Індексний вивід ---" << endl;
    cout << string(65, '=') << endl;
    cout << "| # |   Прізвище   | Кур | Спец | Фіз | Мат | Прог | Числ | Пед |" << endl;
    cout << string(65, '-') << endl;

    for (int i = 0; i < n; i++) 
    {
        int idx;
		idxF.read((char*)&idx, sizeof(int)); // Зчитуємо індекс з файлу індексів
        f.clear(); 
		f.seekg(idx * sizeof(Student)); // Переходимо до позиції запису в основному файлі за індексом
        Student s;
        f.read((char*)&s, sizeof(Student));
        cout << "|" << setw(2) << i+1
            << " | " << setw(12) << s.prizv
            << " | " << setw(3) << s.kurs
            << " | " << setw(4) << SpecStr[s.spec]
            << " | " << setw(3) << s.phys
            << " | " << setw(3) << s.math
            << " | ";

        if (s.spec == KN)
            cout << setw(4) << s.program
            << " | " << setw(4) << "-"
            << " | " << setw(4) << "-" << "|";
        else if (s.spec == IM)
            cout << setw(4) << "-"
            << " | " << setw(4) << s.nummethtod
            << " | " << setw(4) << "-" << "|";
        else
            cout << setw(4) << "-"
            << " | " << setw(4) << "-"
            << " | " << setw(4) << s.pedagogy << "|";
            cout << endl;
        
    }
    cout << string(65, '=') << endl;
    f.close();
    idxF.close();
}

int BinSearch(const char* fName, const char* prizv, Spec spec, unsigned thirdGrade) {
    ifstream f(fName, ios::binary);
    if (!f) return -1;

    f.seekg(0, ios::end);
    int L = 0; 
    int R = ((int)f.tellg() / sizeof(Student)) - 1; // Межі для бінарного пошуку

    while (L <= R) {
        int m = (L + R) / 2;
        f.clear();
        f.seekg(m * sizeof(Student)); // Перехід до середини поточного діпазону
        Student s;
        f.read((char*)&s, sizeof(Student));
        unsigned mG = GetThirdGrade(s);

        if (mG == thirdGrade && s.spec == spec && strcmp(s.prizv, prizv) == 0) {
            f.close();
            return m;
        }

        Student key;
        strcpy_s(key.prizv, 64, prizv);
        key.spec = spec;
		key.pedagogy = thirdGrade; // Використовуємо педагогіку для порівняння, оскільки вона є останньою за пріоритетом 

        if (IsGreater(s, key)) 
            R = m - 1;
        else
            L = m + 1;
    }
    f.close();
    return -1;
}