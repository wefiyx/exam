#include <iostream>
#include <fstream>
#include <string>
#include <windows.h>

constexpr std::size_t N = 3;

struct Order {
    std::string name;
    int quantity;
    double price;
};

bool readOrders(Order* orders, std::size_t size, const char* filename) {
    std::ifstream file(filename);
    if (file.is_open() == 0) {
        return false;
    }
    for (std::size_t i = 0; i < size; i++) {
        if (!(file >> orders[i].name >> orders[i].quantity >> orders[i].price)) {
            return false;
        }
    }
    file.close();
    return true;
}

double totalSum(Order* orders, std::size_t size) {
    int sum = 0;
    for (std::size_t i = 0; i < size; i++) {
        sum += orders[i].quantity * orders[i].price;
    }
    return sum;
}

void sortOrders(Order* orders, std::size_t size) {
    if (size == 0) {
        return;

    }
    for (std::size_t i = 0; i < size - 1; i++) {
        for (std::size_t j = 0; j < size - i - 1; j++) {
            if (orders[j].quantity * orders[j].price < orders[j + 1].quantity) {
                Order temp = orders[j];
                orders[j] = orders[j + 1];
                orders[j + 1] = temp;
            }
        }
    }
}
bool writeOrders(Order* orders, std::size_t size, const char* filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        return false;
    }
    for (std::size_t i = 0; i < size; i++) {
        file << orders[i].name << " " << orders[i].quantity << " " << orders[i].price << " " << " " << orders[i].price * orders[i].quantity << "\n";


    }
    file.close();
    return true;
}
int main()
{
    SetConsoleCP(35000);
    SetConsoleOutputCP(35000);

    Order orders[N];
    if (!readOrders(orders, N, "input.txt")) {
        std::cout << "Ошибка чтения файла" << std::endl;
        return 1;
    }
    std::cout << "Общая сумма: " << totalSum(orders, N) << "\n";
    sortOrders(orders, N);
    if (!writeOrders(orders, N, "output.txt")) {
        std::cout << "Ошибка записи файла" << std::endl;
        return 1;

    }
    std::cout << "Размер массива: " << sizeof(orders) << "\n";
    std::cout << "Размер указателя" << sizeof(Order*) << "\n";
    return 0;
}