#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
#include <cstdio>
#include <cstdlib>

using namespace std;

class date {
private:
    int day, month, year;
public:
    date() : day(1), month(1), year(2000) {}
    date(int d, int m, int y) : day(d), month(m), year(y) {}
    date(const date& other) : day(other.day), month(other.month), year(other.year) {}
    void setDate(int d, int m, int y) { day = d; month = m; year = y; }
    int getDay() const { return day; }
    int getMonth() const { return month; }
    int getYear() const { return year; }
    void input() { cout << "Введите дату (день месяц год): "; cin >> day >> month >> year; }
    void show() const { printf("%02d.%02d.%04d", day, month, year); }
    bool operator>(const date& other) const {
        if (year != other.year) return year > other.year;
        if (month != other.month) return month > other.month;
        return day > other.day;
    }
    bool operator==(const date& other) const {
        return (day == other.day && month == other.month && year == other.year);
    }
    bool operator<(const date& other) const {
        if (year != other.year) return year < other.year;
        if (month != other.month) return month < other.month;
        return day < other.day;
    }
    date& operator=(const date& other) {
        if (this != &other) { day = other.day; month = other.month; year = other.year; }
        return *this;
    }
};

class fio {
private:
    char* surname;
    char* name;
public:
    fio() {
        surname = new char[1]; surname[0] = '\0';
        name = new char[1]; name[0] = '\0';
    }
    fio(const char* s, const char* n) {
        surname = new char[strlen(s) + 1]; strcpy(surname, s);
        name = new char[strlen(n) + 1]; strcpy(name, n);
    }
    fio(const fio& other) {
        surname = new char[strlen(other.surname) + 1]; strcpy(surname, other.surname);
        name = new char[strlen(other.name) + 1]; strcpy(name, other.name);
    }
    ~fio() { delete[] surname; delete[] name; }
    fio& operator=(const fio& other) {
        if (this != &other) {
            delete[] surname; delete[] name;
            surname = new char[strlen(other.surname) + 1]; strcpy(surname, other.surname);
            name = new char[strlen(other.name) + 1]; strcpy(name, other.name);
        }
        return *this;
    }
    void input() {
        char buffer[256];
        cout << "Фамилия: "; cin >> buffer;
        delete[] surname; surname = new char[strlen(buffer) + 1]; strcpy(surname, buffer);
        cout << "Имя: "; cin >> buffer;
        delete[] name; name = new char[strlen(buffer) + 1]; strcpy(name, buffer);
    }
    void show() const { printf("%s %s", surname, name); }
    const char* getSurname() const { return surname; }
    const char* getName() const { return name; }
};

class supplier {
private:
    char* firma;
    double payment;
    date delivery_date;
    static int count;

public:
    double raw_material;

    supplier() {
        firma = new char[1];
        firma[0] = '\0';
        raw_material = 0.0;
        payment = 0.0;
    }

    supplier(const char* f, double raw, double pay, int d = 1, int m = 1, int y = 2000) {
        firma = new char[strlen(f) + 1];
        strcpy(firma, f);
        raw_material = raw;
        payment = pay;
        delivery_date.setDate(d, m, y);
    }

    supplier(const supplier& other) {
        firma = new char[strlen(other.firma) + 1];
        strcpy(firma, other.firma);
        raw_material = other.raw_material;
        payment = other.payment;
        delivery_date = other.delivery_date;
    }

    ~supplier() {
        delete[] firma;
    }

    supplier& operator=(const supplier& other) {
        if (this != &other) {
            delete[] firma;
            firma = new char[strlen(other.firma) + 1];
            strcpy(firma, other.firma);
            raw_material = other.raw_material;
            payment = other.payment;
            delivery_date = other.delivery_date;
        }
        return *this;
    }

    const char* getFirma() const { return firma; }
    double getPayment() const { return payment; }
    date getDeliveryDate() const { return delivery_date; }

    static void incrementCount() { count++; }
    static void decrementCount() { count--; }
    static int getCount() { return count; }

    void setData(const char* f, double raw, double pay, int d = 1, int m = 1, int y = 2000) {
        delete[] firma;
        firma = new char[strlen(f) + 1];
        strcpy(firma, f);
        raw_material = raw;
        payment = pay;
        delivery_date.setDate(d, m, y);
    }

    void setDeliveryDate(int d, int m, int y) {
        delivery_date.setDate(d, m, y);
    }

    void display() const {
        double debt = raw_material - payment;
        printf("%-25s ", firma);
        delivery_date.show();
        printf(" %-15.2f %-15.2f %-15.2f\n", raw_material, payment, debt > 0 ? debt : 0);
    }

    friend void showUnpaid(const supplier* suppliers, int count);
    friend istream& operator>>(istream& is, supplier& s);
    friend bool operator>(const supplier& s, const date& d);
};

int supplier::count = 0;

istream& operator>>(istream& is, supplier& s) {
    char buffer[256];

    cout << "Название фирмы: ";
    is >> buffer;
    delete[] s.firma;
    s.firma = new char[strlen(buffer) + 1];
    strcpy(s.firma, buffer);

    cout << "Сумма поставки: ";
    is >> s.raw_material;

    cout << "Сумма оплаты: ";
    is >> s.payment;

    cout << "Дата поставки" << endl;
    s.delivery_date.input();

    return is;
}

bool operator>(const supplier& s, const date& d) {
    return s.getDeliveryDate() > d;
}

void showUnpaid(const supplier* suppliers, int count) {
    printf("\nПоставщики с неполной оплатой:\n");
    printf("========================================================================================\n");
    printf("%-25s %-12s %-15s %-15s %-15s\n", "Фирма поставщик", "Дата поставки", "Сумма поставки", "Оплата", "Долг");
    printf("========================================================================================\n");

    int found = 0;
    for (int i = 0; i < count; i++) {
        if (suppliers[i].payment < suppliers[i].raw_material) {
            double debt = suppliers[i].raw_material - suppliers[i].payment;
            printf("%-25s ", suppliers[i].firma);
            suppliers[i].delivery_date.show();
            printf(" %-15.2f %-15.2f %-15.2f\n", suppliers[i].raw_material, suppliers[i].payment, debt);
            found++;
        }
    }

    if (found == 0) {
        printf("%-30s\n", "Все поставщики оплачены полностью");
    }
    printf("========================================================================================\n\n");
}

class supplier1 {
private:
    fio seller;
    double amount;
    date sale_date;

public:
    supplier1() : amount(0.0) {}

    supplier1(const fio& s, double a, const date& d) : seller(s), amount(a), sale_date(d) {}

    supplier1(const supplier1& other) : seller(other.seller), amount(other.amount), sale_date(other.sale_date) {}

    ~supplier1() {}

    supplier1& operator=(const supplier1& other) {
        if (this != &other) {
            seller = other.seller;
            amount = other.amount;
            sale_date = other.sale_date;
        }
        return *this;
    }

    fio getSeller() const { return seller; }
    double getAmount() const { return amount; }
    date getSaleDate() const { return sale_date; }

    void input() {
        cout << "Введите данные продавца:" << endl;
        seller.input();
        cout << "Сумма поставки сырья: ";
        cin >> amount;
        cout << "Дата продажи" << endl;
        sale_date.input();
    }

    void display() const {
        char sellerStr[50];
        char dateStr[15];
        sprintf(sellerStr, "%s %s", seller.getSurname(), seller.getName());
        sprintf(dateStr, "%02d.%02d.%04d", sale_date.getDay(), sale_date.getMonth(), sale_date.getYear());
        printf("%-25s %-25s %-12s %-15.2f %-15s\n", "", sellerStr, dateStr, amount, "-");
    }

    bool operator>(const date& d) const {
        return sale_date > d;
    }

    friend istream& operator>>(istream& is, supplier1& s);
};

istream& operator>>(istream& is, supplier1& s) {
    s.input();
    return is;
}

class common {
protected:
    supplier* supp;
    supplier1* supp1;
    int suppCount;
    int supp1Count;
    int suppCap;
    int supp1Cap;

public:
    common() : supp(nullptr), supp1(nullptr), suppCount(0), supp1Count(0), suppCap(0), supp1Cap(0) {}

    virtual ~common() {
        delete[] supp;
        delete[] supp1;
    }

    virtual void addSupplier() = 0;
    virtual void addSupplier1() = 0;
    virtual void showAll() = 0;
    virtual void searchByDate() = 0;
    virtual void printMenu() = 0;

    void run() {
        int choice;
        while (true) {
            printMenu();
            scanf("%d", &choice);
            getchar();

            switch (choice) {
            case 1:
                system("cls");
                addSupplier();
                break;
            case 2:
                system("cls");
                addSupplier1();
                break;
            case 3:
                system("cls");
                showAll();
                break;
            case 4:
                system("cls");
                searchByDate();
                break;
            case 5:
                cout << "Программа завершена.\n";
                return;
            default:
                system("cls");
                cout << "Неверный номер функции! Попробуйте снова.\n";
                break;
            }
        }
    }
};

class database : public common {
public:
    void addSupplier() override {
        if (suppCount >= suppCap) {
            int newCap = (suppCap == 0) ? 4 : suppCap * 2;
            supplier* newArr = new supplier[newCap];
            for (int i = 0; i < suppCount; i++) newArr[i] = supp[i];
            delete[] supp;
            supp = newArr;
            suppCap = newCap;
        }
        cin >> supp[suppCount];
        suppCount++;
        cout << "Фирма-поставщик добавлена.\n";
    }

    void addSupplier1() override {
        if (supp1Count >= supp1Cap) {
            int newCap = (supp1Cap == 0) ? 4 : supp1Cap * 2;
            supplier1* newArr = new supplier1[newCap];
            for (int i = 0; i < supp1Count; i++) newArr[i] = supp1[i];
            delete[] supp1;
            supp1 = newArr;
            supp1Cap = newCap;
        }
        cin >> supp1[supp1Count];
        supp1Count++;
        cout << "Физическое лицо-поставщик добавлено.\n";
    }

    void showAll() override {
        if (suppCount == 0 && supp1Count == 0) {
            cout << "База данных пуста.\n";
            return;
        }

        printf("\n====================================================================================================\n");
        printf("%-25s %-25s %-12s %-15s %-15s\n", "Фирма/Продавец", "Продавец (для физ.лиц)", "Дата", "Сумма", "Оплата/Долг");
        printf("====================================================================================================\n");

        for (int i = 0; i < suppCount; i++) {
            double debt = supp[i].raw_material - supp[i].getPayment();
            char dateStr[15];
            sprintf(dateStr, "%02d.%02d.%04d", supp[i].getDeliveryDate().getDay(), supp[i].getDeliveryDate().getMonth(), supp[i].getDeliveryDate().getYear());
            printf("%-25s %-25s %-12s %-15.2f %-15.2f\n", supp[i].getFirma(), "", dateStr, supp[i].raw_material, debt > 0 ? debt : 0);
        }

        for (int i = 0; i < supp1Count; i++) {
            char sellerStr[50];
            char dateStr[15];
            sprintf(sellerStr, "%s %s", supp1[i].getSeller().getSurname(), supp1[i].getSeller().getName());
            sprintf(dateStr, "%02d.%02d.%04d", supp1[i].getSaleDate().getDay(), supp1[i].getSaleDate().getMonth(), supp1[i].getSaleDate().getYear());
            printf("%-25s %-25s %-12s %-15.2f %-15s\n", "", sellerStr, dateStr, supp1[i].getAmount(), "-");
        }

        printf("====================================================================================================\n");
    }

    void searchByDate() override {
        if (suppCount == 0 && supp1Count == 0) {
            cout << "База данных пуста!\n";
            return;
        }

        date target;
        cout << "Введите дату для сравнения (день месяц год): ";
        target.input();

        cout << "\n====================================================================================================" << endl;
        cout << "Поставщики с датой позже ";
        target.show();
        cout << ":" << endl;
        cout << "====================================================================================================" << endl;
        printf("%-25s %-25s %-12s %-15s %-15s\n", "Фирма/Продавец", "Продавец (для физ.лиц)", "Дата", "Сумма", "Оплата/Долг");
        cout << "====================================================================================================" << endl;

        int found = 0;
        for (int i = 0; i < suppCount; i++) {
            if (supp[i] > target) {
                double debt = supp[i].raw_material - supp[i].getPayment();
                char dateStr[15];
                sprintf(dateStr, "%02d.%02d.%04d", supp[i].getDeliveryDate().getDay(), supp[i].getDeliveryDate().getMonth(), supp[i].getDeliveryDate().getYear());
                printf("%-25s %-25s %-12s %-15.2f %-15.2f\n", supp[i].getFirma(), "", dateStr, supp[i].raw_material, debt > 0 ? debt : 0);
                found++;
            }
        }
        for (int i = 0; i < supp1Count; i++) {
            if (supp1[i] > target) {
                char sellerStr[50];
                char dateStr[15];
                sprintf(sellerStr, "%s %s", supp1[i].getSeller().getSurname(), supp1[i].getSeller().getName());
                sprintf(dateStr, "%02d.%02d.%04d", supp1[i].getSaleDate().getDay(), supp1[i].getSaleDate().getMonth(), supp1[i].getSaleDate().getYear());
                printf("%-25s %-25s %-12s %-15.2f %-15s\n", "", sellerStr, dateStr, supp1[i].getAmount(), "-");
                found++;
            }
        }

        if (found == 0) {
            cout << "Нет поставщиков с датой позже заданной.\n";
        }
        cout << "====================================================================================================" << endl;
    }

    void printMenu() override {
        printf("\n");
        printf("=============== База данных: поставщики сырья ===============\n");
        printf("1. Добавить фирму-поставщика (class supplier)\n");
        printf("2. Добавить физическое лицо-поставщика (class supplier1)\n");
        printf("3. Показать всех поставщиков\n");
        printf("4. Поиск по дате (оператор >)\n");
        printf("5. Выйти\n");
        printf("=============================================================\n");
        printf("Выберите действие: ");
    }
};

int main() {
    setlocale(LC_ALL, "Russian");
    system("chcp 1251 > nul");

    database db;
    db.run();

    return 0;
}
