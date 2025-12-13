#include <iostream>
#include <vector>

using namespace std;

int interpolation_search(vector<int>& arr, int key) {
    int l = 0;
    int r = arr.size() - 1;
    while (l <= r && key >= arr[l] && key <= arr[r]) {
        // Защита от деления на ноль при одинаковых элементах в промежутке от l до r
        if (arr[r] == arr[l]) {
            if (arr[l] == key)
                return l;
            else
                return -1;
        }
        // Формула интерполяции
        int pos = l + ((key - arr[l]) * (r - l)) / (arr[r] - arr[l]);
        if (arr[pos] == key) {
            return pos; // Возвращаем нужный элемент
        }
        else if (arr[pos] < key) {
            l = pos + 1; // Сдвигаем левую границу
        }
        else {
            r = pos - 1; // Сдвигаем правую границу
        }
    }
    return -1; // Элемент отсутствует
}

int main() {
	setlocale(LC_ALL, "RUS");
	int n;
	cout << "Введите длину массива	";
	cin >> n;
	vector<int> s;
	int q;
	cout << "Введите элементы массива	";
	for (int i = 0; i < n; i++) {
		cin >> q;
		s.push_back(q);
	}
	int k;
	cout << "Введите искомое значение	";
	cin >> k;
	int y = interpolation_search(s, k);
	if (y != -1) {
		cout << "Искомый элемент находится на " << y << " позиции";
	}
	else
		cout << "Искомого элемента нет в массиве";
}