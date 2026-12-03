# Языки программирования
## Лабораторная работа 12

**Первые шесть заданий требуется выполнить на языке С++.**
### Задание 1 **(2)**

*Запишите класс* **box** *с тремя скрытыми полями типа с плавающей
точкой:* **length**, **widht**, **height**. *Добавьте в класс инициализирующий
конструктор. Найдите размер одного объекта этого класса с
использованием* **sizeof**.

## Код (box.hpp)

```
class box {
private:
    double lenght;
    double width;
    double height;

public:
    box (double l, double w, double h) :
        lenght(l), width(w), height(h) {}
};
```


## Код (main.cpp)

```
#include <iostream>
#include "box.hpp"

int main() {
    box a (10, 8, 5);
    std::cout << "object size = " << sizeof(a) << std::endl;
    return 0;
}
```
![](01_1.png)

## Пояснение

В классе box объявлены три закрытых (private) поля
типа double: lenght, width, height.

Конструктор box(double l, double w, double h) инициализирует
эти поля с помощью списка инициализации.

В функции main создается объект a класса box и выводится
его размер с помощью оператора sizeof.

Размер объекта равен 24 байтам, так как тип double занимает
8 байт в памяти, а полей три (3 * 8 = 24).



### Задание 2 **(2)**

*Добавьте в класс методы для вычисления объема коробки и
площади поверхности всех граней. Напишите программу, тестирующую
работу методов. Проверьте, изменился ли размер одного объекта этого
класса. Объясните результат*

## Код (box.hpp)

```
class box {
private:
    double lenght;
    double width;
    double height;

public:
    box (double l, double w, double h) :
        lenght(l), width(w), height(h) {}

    double volume();
    double surface();
};

double box::volume() {
    return lenght * width * height;
}

double box::surface() {
    return 2 * (lenght * width + lenght * height + width * height);
}
```


## Код (main.cpp)

```
#include <iostream>
#include "box.hpp"

int main() {
    box a (10, 8, 5);
    
    std::cout << "object size = " << sizeof(a) << std::endl;
    std::cout << "box volume = " << a.volume() << std::endl;
    std::cout << "box surface area = " << a.surface() << std::endl;
    
    return 0;
}
```
![](02_1.png)

## Пояснение

В класс добавлены два метода:
1) volume() - вычисляет объем по формуле длина * ширина * высота.
2) surface() - вычисляет площадь поверхности по формуле
   2 * (длина*ширина + длина*высота + ширина*высота).

Для коробки с параметрами 10, 8, 5:
Объем = 10 * 8 * 5 = 400.
Площадь = 2 * (80 + 50 + 40) = 2 * 170 = 340.

Размер объекта остался прежним (24 байта).
Методы класса не хранятся в каждом объекте. Они хранятся
в памяти один раз для всего класса. В объекте хранятся только
его поля (переменные), поэтому добавление методов не меняет
размер объекта.

## Вывод

Методы не влияют на размер объекта. Размер зависит только
от полей класса.



### Задание 3 **(2)**

*Создайте два объекта* **x** *и* **y** *класса* **box** *в куче. Напишите
программу, для проверки работы методов, которая будет использовать
оба объекта. Не забывайте, что объекты созданные в куче следует
освобождать.*

*В отчет запишите отличия программы на С++ от аналогичной программы на Java.*


## Код (box.hpp)

```
class box {
private:
    double lenght;
    double width;
    double height;

public:
    box (double l, double w, double h) :
        lenght(l), width(w), height(h) {}

    double volume();
    double surface();
};

double box::volume() {
    return lenght * width * height;
}

double box::surface() {
    return 2 * (lenght * width + lenght * height + width * height);
}
```


## Код (main.cpp)

```
#include <iostream>
#include "box.hpp"

int main() {
    box *x = new box(10, 8, 5);
    box *y = new box(25, 4, 4);
    
    std::cout << "box x volume = " << x->volume() << std::endl;
    std::cout << "box y volume = " << y->volume() << std::endl;
    
    std::cout << "box x surface area = " << x->surface() << std::endl;
    std::cout << "box y surface area = " << y->surface() << std::endl;
    
    delete x;
    delete y;
    
    return 0;
}
```
![](03_1.png)

## Отличия C++ от Java

1) Управление памятью.
   В C++ объекты в куче создаются через оператор new, а удаляются
   вручную через delete. В Java используется сборщик мусора
   (Garbage Collector), который автоматически освобождает память,
   поэтому оператора delete в Java нет.

2) Обращение к объекту.
   В C++ указатель на объект разыменовывается стрелкой (->).
   В Java объекты всегда являются ссылками, и обращение к методам
   происходит через точку (x.volume()).

3) Создание объекта.
   В C++ можно создать объект на стеке (box a(10,8,5);)
   или в куче (new box(...)). В Java все объекты создаются
   только в куче через new.



### Задание 4 **(2)**

*Добавьте в класс одно статическое поле и метод для вывода
адресов всех четырех полей. Создайте три объекта этого класса в
куче, в статической памяти и на стеке. Выведите адреса полей.
Объясните результат.*

## Код (box.hpp)

```
class box {
private:
    double lenght;
    double width;
    double height;
    static int count;
public:
    box (double l, double w, double h) :
        lenght(l), width(w), height(h) {
        count++;
    }
    double volume();
    double surface();
    void addr();
};

int box::count = 0;

double box::volume() {
    return lenght * width * height;
}

double box::surface() {
    return 2 * (lenght * width + lenght * height + width * height);
}

void box::addr() {
    std::cout << "object " << this << "----" << this+1 << std::endl;
    std::cout << "-------------------" << std::endl;
    std::cout << "Lenght " << &lenght << std::endl;
    std::cout << "width " << &width << std::endl;
    std::cout << "height " << &height << std::endl;
    std::cout << "count " << &count << std::endl;
    std::cout << "-------------------" << std::endl;
}
```

## Код (main.cpp)

```
#include <iostream>
#include "box.hpp"

box b(10, 8, 5);

int main() {
    box a(10, 8, 5);
    std::cout << "object size = " << sizeof(a) << std::endl;
    box *c = new box(10, 8, 5);
    
    a.addr();
    b.addr();
    c->addr();
    
    delete c;
    return 0;
}
```
![](04_1.png)

## Пояснение

В программе создаются три объекта класса box:
- a - на стеке (локальная переменная в main)
- b - в статической памяти (глобальная переменная)
- c - в куче (через new)

Метод addr() выводит адрес самого объекта (this), а также
адреса его полей (lenght, width, height) и статического поля count.

1) Адреса полей внутри объекта идут подряд с шагом 8 байт
   (размер типа double).
2) Адрес объекта b находится в сегменте данных (глобальная память).
3) Адрес объекта a находится в стеке.
4) Адрес объекта c находится в куче.
5) Поле count является статическим. Оно одно на весь класс,
   поэтому его адрес одинаковый для всех объектов (и для a, и для b, и для c).



### Задание 5 **(2)**

*Напишите программу, которая продемонстрирует разницу между
присваиванием* ```x=y``` *и* ```*x=*y```.

## Код (box.hpp)

```
class box {
private:
    double lenght;
    double width;
    double height;

public:
    box (double l, double w, double h) :
        lenght(l), width(w), height(h) {}

    double volume() { 
        return lenght * width * height; 
    }
    
    double surface() { 
        return 2 * (lenght * width + lenght * height + width * height); 
    }
};
```


## Код (main.cpp)

```
#include <iostream>
#include "box.hpp"

int main() {
    box *x = new box(10, 8, 5);
    box *y = new box(20, 5, 5);
    
    std::cout << "Before:" << std::endl;
    std::cout << "x volume = " << x->volume() << std::endl;
    std::cout << "y volume = " << y->volume() << std::endl;
    std::cout << "x address = " << x << std::endl;
    std::cout << "y address = " << y << std::endl;
    
    x = y;
    
    std::cout << "\nAfter x = y:" << std::endl;
    std::cout << "x volume = " << x->volume() << std::endl;
    std::cout << "y volume = " << y->volume() << std::endl;
    std::cout << "x address = " << x << std::endl;
    std::cout << "y address = " << y << std::endl;
    
    box *x2 = new box(10, 8, 5);
    box *y2 = new box(20, 5, 5);
    
    std::cout << "\nBefore *x2 = *y2:" << std::endl;
    std::cout << "x2 volume = " << x2->volume() << std::endl;
    std::cout << "y2 volume = " << y2->volume() << std::endl;
    std::cout << "x2 address = " << x2 << std::endl;
    std::cout << "y2 address = " << y2 << std::endl;
    
    *x2 = *y2;
    
    std::cout << "\nAfter *x2 = *y2:" << std::endl;
    std::cout << "x2 volume = " << x2->volume() << std::endl;
    std::cout << "y2 volume = " << y2->volume() << std::endl;
    std::cout << "x2 address = " << x2 << std::endl;
    std::cout << "y2 address = " << y2 << std::endl;
    
    delete x2;
    delete y2;
    delete y;
    
    return 0;
}
```
![](05_1.png)

## Пояснение

1) x = y - это присваивание указателей.
   Указатель x начинает смотреть на ту же область памяти,
   что и y. Теперь оба указателя хранят один и тот же адрес.
   Значение, на которое они смотрят, одинаковое (объем 500).
   Старый объект, на который смотрел x, теряется (утечка памяти).

2) *x2 = *y2 - это присваивание значений (копирование объектов).
   Значения полей объекта y2 копируются в поля объекта x2.
   Указатели остаются на своих местах (адреса x2 и y2 разные).
   Но теперь x2 имеет такие же размеры, как y2 (объем 500).



### Задание 6 **(3)**

*Запишите класс* **rational** *(рациональное число, представленное в
виде дроби).*
```
class rational {
private :
    long long nom;
    unsigned long long denom;
};
```
*Добавьте в класс конструкторы так, чтобы:*

* *по умолчанию дробь инициализировалась как* ```0/1```;
* *работала инициализация* ```rational r = 3;```
* *работала инициализация* ```rational r(-2, 3);```
* *работала инициализация* ```rational t = r;```

## Код (rational.hpp)

```
class rational {
private:
    long long nom;
    unsigned long long denom;

public:
    rational() {
        nom = 0;
        denom = 1;
    }

    rational(long long n) {
        nom = n;
        denom = 1;
    }

    rational(long long n, unsigned long long d) {
        nom = n;
        denom = d;
    }
};
```


## Код (main.cpp)

```
#include <iostream>
#include "rational.hpp"
using namespace std;

int main() {
    rational r1;
    rational r2 = 3;
    rational r3(-2, 3);
    rational r4 = r3;

    cout << "Object size = " << sizeof(rational) << endl;

    return 0;
}
```
![](06_1.png)

## Пояснение

В классе добавлены три конструктора:

1) rational() - конструктор по умолчанию.
   Инициализирует дробь как 0/1.

2) rational(long long n) - конструктор с одним параметром.
   Позволяет записать rational r = 3; (целое число как дробь 3/1).

3) rational(long long n, unsigned long long d) - конструктор
   с двумя параметрами.
   Позволяет записать rational r(-2, 3); (числитель -2, знаменатель 3).

Для конструкции rational t = r; (копирование) отдельный
конструктор писать не нужно. Компилятор автоматически
создает конструктор копирования, который копирует все поля
из одного объекта в другой.



### Задание 7 **(2)**

*Напишите программу на Python в которой будет определяться
класс* **Point** *с двумя полями* **x** *и* **y**. *Класс должен содержать
конструктор и метод* **__str__** *для создания текстового представления
точки.*

*Напишите программу для проверки работы методов.*

*Выведите словарь полей объекта и ссылку на класс объекта, используя*
**__dict__** *и* **__class__**.

*В отчете опишите особенности объектной модели Python, которые видны из этого примера.*

## Код 

```
class Point:
    count = 0

    def __init__(self, x, y):
        Point.count += 1
        self.num = Point.count
        self.x = x
        self.y = y

    def __str__(self):
        return 'p' + str(self.num) + '(' + str(self.x) + ',' + str(self.y) + ')'

a = Point(10, 0)
b = Point(-5, 5)
c = Point(0, 10)

print(a, b, c)
print(a.__dict__, a.__class__)
```
![](07_1.png)

## Пояснение

1) Переменная count объявлена на уровне класса. Она общая
   для всех объектов и считает, сколько объектов создано.

2) В конструкторе __init__ мы увеличиваем count на 1 и
   записываем это значение в поле num текущего объекта.

3) Метод __str__ формирует строку вида "p1(10,0)", склеивая
   номер объекта и его координаты (через str() и оператор +).

4) Атрибут __dict__ содержит словарь полей конкретного объекта.
   Для объекта a это {'num': 1, 'x': 10, 'y': 0}.

5) Атрибут __class__ содержит ссылку на класс объекта
   (<class '__main__.Point'>).

## Особенности объектной модели Python

1) Поля объекта хранятся в обычном словаре (__dict__). Это
   значит, что в Python можно динамически добавлять новые
   поля прямо в объект после его создания.

2) Все данные в Python - это объекты. Даже класс Point
   является объектом.

3) Переменная count принадлежит классу, а не конкретному
   объекту. Она одна на всех.



### Задание 8 **(2)**

*Напишите программу на Python в которой будет определяться класс*
**Rectangle** *с двумя полями типа* **Point**. *Точки задают левый верхний
и правый нижний угол прямоугольника. Класс должен содержать
конструктор и метод* **__str__** *для создания текстового представления
прямоугольника.* 

*Напишите программу для проверки работы методов.*

## Код 

```
class Point:
    count = 0

    def __init__(self, x, y):
        Point.count += 1
        self.num = Point.count
        self.x = x
        self.y = y

    def __str__(self):
        return 'p' + str(self.num) + '(' + str(self.x) + ',' + str(self.y) + ')'


class Rectangle:
    def __init__(self, p1, p2):
        self.top_left = p1
        self.bottom_right = p2

    def __str__(self):
        return 'Rect[' + str(self.top_left) + ', ' + str(self.bottom_right) + ']'


p1 = Point(0, 10)
p2 = Point(10, 0)

rect = Rectangle(p1, p2)

print(rect)
```
![](08_1.png)

## Пояснение

1) Класс Point описывает точку с координатами x и y.
   Метод __str__ возвращает строку вида "p1(0,10)".

2) Класс Rectangle содержит два поля: top_left и bottom_right.
   Оба поля имеют тип Point.

3) В конструкторе Rectangle мы сохраняем переданные
   объекты Point в поля класса.

4) Метод __str__ класса Rectangle использует метод __str__
   объектов Point. Мы явно вызываем str() для каждого поля
   (top_left и bottom_right), чтобы превратить их в строку
   и склеить через плюсы.



### Задание 9 **(2)**

*Добавьте в класс функцию для вычисления площади
прямоугольника. Функцию следует добавить не в момент
определения класса, а в процессе работы программы.*

*Проверьте работоспособность функции.*

*В отчете опишите особенности объектной модели Python, которые видны из этого примера.*

## Код 

```
class Point:
    count = 0

    def __init__(self, x, y):
        Point.count += 1
        self.num = Point.count
        self.x = x
        self.y = y

    def __str__(self):
        return 'p' + str(self.num) + '(' + str(self.x) + ',' + str(self.y) + ')'


class Rectangle:
    def __init__(self, p1, p2):
        self.top_left = p1
        self.bottom_right = p2

    def __str__(self):
        return 'Rect[' + str(self.top_left) + ', ' + str(self.bottom_right) + ']'


def area_func(self):
    width = abs(self.top_left.x - self.bottom_right.x)
    height = abs(self.top_left.y - self.bottom_right.y)
    return width * height


Rectangle.area = area_func

p1 = Point(0, 10)
p2 = Point(10, 0)
rect = Rectangle(p1, p2)

print(rect)
print("Area =", rect.area())
```
![](09_1.png)

## Пояснение

1) Сначала объявлен класс Rectangle без метода вычисления
   площади.

2) После объявления класса мы создали обычную функцию
   area_func(self), которая принимает объект (self) и
   вычисляет площадь по координатам его точек.

3) Затем мы присвоили эту функцию атрибуту класса:
   Rectangle.area = area_func. Это добавляет метод в класс
   уже после его создания.

4) При вызове rect.area() Python автоматически передает
   объект rect в качестве первого аргумента self, поэтому
   функция работает так, как будто она была объявлена внутри
   класса изначально.



### Задание 10 **(2)**

*Добавьте в программу класс* **Segment** *с двумя полями типа*
**Point**. *Точки задают концы отрезка. Класс должен содержать
конструктор, метод* **__str__** *для создания текстового представления
отрезка и метод* **length** *для нахождения длины отрезка.*

*Напишите программу для проверки работы методов.*

*Измените тип ранее созданного объекта класса* **Rectangle** *на* **Segment**.
*Объект должен создаваться с типом* **Rectangle**, *а после изменить тип
на* **Segment**.

*Проверьте работу методов до и после изменения типа.*


## Код 

```
class Point:
    count = 0

    def __init__(self, x, y):
        Point.count += 1
        self.num = Point.count
        self.x = x
        self.y = y

    def __str__(self):
        return 'p' + str(self.num) + '(' + str(self.x) + ',' + str(self.y) + ')'


class Rectangle:
    def __init__(self, p1, p2):
        self.top_left = p1
        self.bottom_right = p2

    def __str__(self):
        return 'Rect[' + str(self.top_left) + ', ' + str(self.bottom_right) + ']'


class Segment:
    def __init__(self, p1, p2):
        self.start = p1
        self.end = p2

    def __str__(self):
        return 'Seg[' + str(self.start) + ', ' + str(self.end) + ']'

    def length(self):
        dx = self.end.x - self.start.x
        dy = self.end.y - self.start.y
        return (dx**2 + dy**2) ** 0.5


p1 = Point(0, 0)
p2 = Point(3, 4)

rect = Rectangle(p1, p2)

print("Before:")
print(rect)
print("Type:", rect.__class__)

rect.__class__ = Segment
rect.start = rect.top_left
rect.end = rect.bottom_right

print("\nAfter:")
print(rect)
print("Type:", rect.__class__)
print("Length =", rect.length())
```
![](10_1.png)

## Пояснение

1) Создан объект rect класса Rectangle с двумя точками.

2) С помощью присваивания rect.__class__ = Segment мы
   изменили класс объекта "на лету". Теперь объект rect
   принадлежит классу Segment.

3) Так как у объекта были поля top_left и bottom_right,
   а классу Segment нужны поля start и end, мы просто
   скопировали значения из старых полей в новые.

4) Метод length вычисляет длину по формуле расстояния
   между двумя точками: корень из (dx^2 + dy^2).
   Для точек (0,0) и (3,4) длина равна 5.

## Особенности объектной модели Python

1) В Python тип объекта (его класс) можно изменить прямо
   во время работы программы. Для этого достаточно
   присвоить атрибуту __class__ другой класс.
2) Это возможно потому, что класс в Python - это тоже
   объект, а объекты в Python очень гибкие.
3) В C++ или Java так сделать нельзя: там тип объекта
   фиксируется при создании и не может быть изменен.



## Дополнительные задания

### Задание 1 **(20)**

*Напишите на языке С++ класс* **matrix** для работы с матрицами квадратного вида. Напишите методы для нахождения 
определителя матрицы, для сложения и умножения матриц, для умножения матрицы на число.

