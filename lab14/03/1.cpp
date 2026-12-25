#include <iostream>
#include <tuple>

int main () {
	std::tuple<int, int, double, double> t = {1, 2, 3.5, 4.5};
	std::apply([](auto... x) { ((std::cout << x << " "), ...); }, t);
	std::cout << std::endl;
	return 0;
}
