#include <iostream>
#include <vector>

using namespace std;

int linear_search(vector<int>& arr, int key) {
	// ѕеребор всех элементов
	for (int i = 0; i < arr.size(); i++) {
		// —равнение элементов массива с искомым значением
		if (arr[i] == key) { 
			return i; // Ёлемент найден
		}
	}
	return -1; // Ёлемент отсутствует
}

int main() {
	setlocale(LC_ALL, "RUS");
	int n;
	cout << "¬ведите длину массива	";
	cin >> n;
	vector<int> s;
	int q;
	cout << "¬ведите элементы массива	";
	for(int i=0;i<n;i++){
		cin >> q;
		s.push_back(q);
	}
	int k;
	cout << "¬ведите искомое значение	";
	cin >> k;
	int y=linear_search(s, k);
	if (y != -1) {
		cout << "»скомый элемент находитс€ на " << y << " позиции";
	}
	else
		cout << "»скомого элемента нет в массиве";
}