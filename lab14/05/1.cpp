#include <algorithm>
#include <fstream>
#include <string>
#include <tuple>
#include <vector>

int main () {
	std::ifstream in("input.txt");
	std::ofstream out("output.txt");
	int n;
	in >> n;
	std::vector<std::tuple<std::string, int, int, int>> cars;
	for (int i = 0; i < n; i++) {
		std::string name;
		int year, run, price;
		std::getline(in >> std::ws, name);
		in >> year >> run >> price;
		cars.push_back({name, year, run, price});
	}

	std::sort(cars.begin(), cars.end(), [](const auto &a, const auto &b) {
		return std::get<3>(a) < std::get<3>(b);
	});

	out << n << '\n';
	for (const auto &[name, year, run, price] : cars) {
		out << name << '\n' << year << ' ' << run << ' ' << price << '\n';
	}
	return 0;
}
