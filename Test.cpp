#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <chrono>
#include <iomanip>

using namespace std;

int linear_search(vector<int>& arr, int key) {
	for (int i = 0; i < arr.size(); i++) {
		// Сравнение элементов массива с искомым значением
		if (arr[i] == key) {
			return i; // Элемент найден
		}
	}
	return -1; // Элемент отсутствует
}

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

// Функция создает отсортированный массив случайных чисел
vector<int> generate_uniform_data(int size, int min_val, int max_val) {
	vector<int> data(size);
	// Инициализируем генератор случайных чисел
	random_device rd;
	mt19937 gen(rd());
	uniform_int_distribution<int> dist(min_val, max_val); // Равномерное распределение
	// Заполняем массив случайными числами
	for (int i = 0; i < size; i++) {
		data[i] = dist(gen);
	}
	sort(data.begin(), data.end());
	return data; // Возвращаем готовый отсортированный массив
}

void run_comprehensive_performance_test() {
	vector<size_t> test_sizes = { 10,20,50,100,200,500,1000,2000,5000,10000 };
	const int tests_per_size = 10000;
	cout << "Размер массива | Линейный (нс) | Интерполяционный (нс) | Встроенная\n";
	cout << "-------------------------------------------------------------\n";
	for (size_t size : test_sizes) {
		long long total_linear = 0;
		long long total_interpolation = 0;
		long long total_find = 0;
		for (int test = 0; test < tests_per_size; test++) {
			// Генерируем тестовые данные
			auto data = generate_uniform_data(size, 1, size * 10);
			int key = data[size / 2];

			auto start = chrono::high_resolution_clock::now();
			linear_search(data, key);
			auto end = chrono::high_resolution_clock::now();
			total_linear += chrono::duration_cast<chrono::nanoseconds>(end - start).count();

			start = chrono::high_resolution_clock::now();
			interpolation_search(data, key);
			end = chrono::high_resolution_clock::now();
			total_interpolation += chrono::duration_cast<chrono::nanoseconds>(end - start).count();
			
			start = chrono::high_resolution_clock::now();
			find(data.begin(),data.end(), key);
			end = chrono::high_resolution_clock::now();
			total_find += chrono::duration_cast<chrono::nanoseconds>(end - start).count();
		}
		double avg_linear = total_linear / tests_per_size;
		double avg_interpolation = total_interpolation / tests_per_size;
		double speedup = avg_linear / avg_interpolation;
		double avg_find = total_find / tests_per_size;
		cout << setw(13) << size << " | " << setw(13) << avg_linear << " | " << setw(20) << avg_interpolation << " | "
			<< setw(8) << fixed << setprecision(1) << avg_find << "\n";
	}
}


int main() {
	setlocale(LC_ALL, "RUS");
	run_comprehensive_performance_test();
}