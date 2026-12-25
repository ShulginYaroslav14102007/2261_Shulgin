#include <iostream>
#include <vector>

template <typename T>
class numerator {
public:
	static int count;
	numerator(T v) : id(count++), value(v) {}
	int getid() const { return id; }
	T getval() const { return value; }
private:
	int id;
	T value;
};

template <typename T>
int numerator<T>::count = 0;

int main() {
	numerator x = 10, y = 20;
	std::cout << "x " << x.getid() << " " << x.getval() << std::endl;
	std::cout << "y " << y.getid() << " " << y.getval() << std::endl;
	std::vector<numerator<int>> v = {5, 4, 3, 2, 1};
	for (const auto &e : v)
		std::cout << e.getid() << " " << e.getval() << std::endl;

	numerator a = 1.5, b = 2.5;
	std::cout << "a " << a.getid() << " " << a.getval() << std::endl;
	std::cout << "b " << b.getid() << " " << b.getval() << std::endl;
	return 0;
}

