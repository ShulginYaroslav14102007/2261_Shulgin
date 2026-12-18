# Языки программирования
## Лабораторная работа 13

**Основные задания этой работы требуется выполнить на языке С++.**
### Задание 1 **(2)**

*Запишите класс* **box** *с тремя защищенными полями типа с плавающей
точкой:* **length**, **widht**, **height**. *Защищенные поля задаются с использованием ключевого
слова* **protected:**.

*В первой строке файла с определением класса запишите директиву для запрета повторного включения*

```
#pragma once
```

*Добавьте в класс инициализирующий
конструктор и метод* **volume** *для вычисления объема коробки.*

*Добавьте в класс метод* **addr** *для вывода адреса объекта и адресов всех его полей.*

*Добавьте в класс метод* **print** для вывода размеров коробки.

*Проверьте работу методов. Вызовите методы базового класса у объекта.*

*Выведите размер объекта в байтах.*

## Код (box.hpp)

```cpp
#pragma once
#include <iostream>

class box {
protected:
    double length;
    double width;
    double height;
public:
    box(double len, double wid, double hei) :
        length(len), width(wid), height(hei) {
    }

    double volume();
    void addr();
    void print();
};

double box::volume() {
    return length * width * height;
}

void box::addr() {
    std::cout << "Address of object: " << this << std::endl;
    std::cout << "&length = " << &length << std::endl;
    std::cout << "&width  = " << &width  << std::endl;
    std::cout << "&height = " << &height << std::endl;
}

void box::print() {
    std::cout << "length = " << length << std::endl;
    std::cout << "width  = " << width  << std::endl;
    std::cout << "height = " << height << std::endl;
}
```

## Код (main.cpp)

```cpp
#include "box.hpp"

int main() {
    box a(10, 8, 5);

    std::cout << "--- print() ---" << std::endl;
    a.print();

    std::cout << "--- addr() ---" << std::endl;
    a.addr();

    std::cout << "--- volume() ---" << std::endl;
    std::cout << "volume = " << a.volume() << std::endl;

    std::cout << "--- size ---" << std::endl;
    std::cout << "sizeof(box) = " << sizeof(box) << " bytes" << std::endl;
    std::cout << "sizeof(a)   = " << sizeof(a)   << " bytes" << std::endl;

    return 0;
}
```
![](01_1.png)

## Пояснение

Класс box хранит три защищенных поля типа double: length, width, height.

Методы класса:
1) volume() - вычисляет объем коробки как произведение length * width * height и возвращает значение типа double.
2) addr() - выводит адрес самого объекта (this) и адреса всех его полей (&length, &width, &height).
3) print() - выводит размеры коробки.
4) Конструктор box(len, wid, hei) - инициализирует поля через список инициализации.

Размер объекта в байтах выводится с помощью оператора sizeof(box) и sizeof(a). Для класса с тремя полями типа double размер составляет 24 байта.

### Задание 2 **(2)**

*Запишите класс* **extbox**, *наследующий класс* **box**. *Добавьте в новый класс еще одно поле*
**thickness**. *Добавьте в класс инициализирующий конструктор. Переопределите метод* **volume**,
*чтобы объем коробки считался с учетом толщины.*

*Переопределите методы* **addr** и **print** *так, чтобы они работали со всеми полями класса наследника, но при этом
использовали методы класса предка.*

*Проверьте работу методов.*

## Код (box.hpp)

```cpp
#pragma once
#include <iostream>

class box {
protected:
    double length;
    double width;
    double height;
public:
    box(double len, double wid, double hei) :
        length(len), width(wid), height(hei) {
    }
    double volume();
    void addr();
    void print();
};

double box::volume() {
    return length*width*height;
}

void box::addr() {
    std::cout << "&length = " << &length << std::endl;
    std::cout << "&width = " << &width << std::endl;
    std::cout << "&height = " << &height << std::endl;
}

void box::print() {
    std::cout << "length = " << length << std::endl;
    std::cout << "width = " << width << std::endl;
    std::cout << "height = " << height << std::endl;
}
```

## Код (extbox.hpp)

```cpp
#pragma once
#include "box.hpp"

class extbox : public box {
private:
    double thickness;
public:
    extbox(double len, double wid, double hei, double thick) :
        box(len, wid, hei), thickness(thick) {
    }
    double volume();
    void addr();
    void print();
};

double extbox::volume() {
    return (length - 2*thickness) * (width - 2*thickness) * (height - 2*thickness);
}

void extbox::addr() {
    box::addr();
    std::cout << "&thick = " << &thickness << std::endl;
}

void extbox::print() {
    box::print();
    std::cout << "thick = " << thickness << std::endl;
}
```

## Код (main.cpp)

```cpp
#include "extbox.hpp"

int main() {
    extbox a(10, 8, 5, 2);
    a.print();
    a.addr();
    std::cout << "volume = " << a.volume() << std::endl;

    std::cout << "box method" << std::endl;
    a.box::print();
    a.box::addr();
    std::cout << "volume = " << a.box::volume() << std::endl;

    return 0;
}
```
![](02_1.png)


## Пояснение

Класс extbox наследует класс box с открытым наследованием (`: public box`). Базовый класс указывается после двоеточия.

В классе добавлено новое скрытое поле thickness (private).

В конструкторе наследника используется конструктор базового класса: `box(len, wid, hei)`.

Переопределены три метода: volume, addr, print. В методах addr и print вызываются методы базового класса `box::addr()` и `box::print()`, после чего добавляется работа с полем thickness.

Метод volume считает объем с учетом толщины: из каждого размера вычитается 2*thickness.



### Задание 3 **(2)**

*Создайте по два объекта классов* **box** и **extbox** *на стеке и в куче. Выведите адреса 
самих объектов и адреса их полей. Проверьте работу метода* **volume**.
*Найдите размер объектов. Нарисуйте расположение полей объектов в памяти.*

*В отчет запишите выводы.*

## Код (box.hpp)

```cpp
#pragma once
#include <iostream>

class box {
protected:
    double length;
    double width;
    double height;
public:
    box(double len, double wid, double hei) :
        length(len), width(wid), height(hei) {
    }
    double volume();
    void addr();
    void print();
};

double box::volume() {
    return length*width*height;
}

void box::addr() {
    std::cout << "&length = " << &length << std::endl;
    std::cout << "&width = " << &width << std::endl;
    std::cout << "&height = " << &height << std::endl;
}

void box::print() {
    std::cout << "length = " << length << std::endl;
    std::cout << "width = " << width << std::endl;
    std::cout << "height = " << height << std::endl;
}
```

## Код (extbox.hpp)

```cpp
#pragma once
#include "box.hpp"

class extbox : public box {
private:
    double thickness;
public:
    extbox(double len, double wid, double hei, double thick) :
        box(len, wid, hei), thickness(thick) {
    }
    double volume();
    void addr();
    void print();
};

double extbox::volume() {
    return (length - 2*thickness) * (width - 2*thickness) * (height - 2*thickness);
}

void extbox::addr() {
    box::addr();
    std::cout << "&thick = " << &thickness << std::endl;
}

void extbox::print() {
    box::print();
    std::cout << "thick = " << thickness << std::endl;
}
```

## Код (main.cpp)

```cpp
#include "extbox.hpp"

int main() {
    box a(10, 8, 5);
    extbox b(10, 8, 5, 2);
    box *x = new extbox(10, 8, 5, 2);
    extbox *y = new extbox(10, 8, 5, 2);

    std::cout << "&a = " << &a << " size = " << sizeof(a) << std::endl;
    a.addr();

    std::cout << "&b = " << &b << " size = " << sizeof(b) << std::endl;
    b.addr();

    std::cout << "&x = " << x << " size = " << sizeof(*x) << std::endl;
    x->addr();

    std::cout << "&y = " << y << " size = " << sizeof(*y) << std::endl;
    y->addr();

    std::cout << "a.volume = " << a.volume() << std::endl;
    std::cout << "b.volume = " << b.volume() << std::endl;
    std::cout << "x->volume = " << x->volume() << std::endl;
    std::cout << "y->volume = " << y->volume() << std::endl;

    delete x;
    delete y;
    return 0;
}
```
![](03_1.png)


## Расположение полей в памяти

![](03_2.jpg)
            

## Пояснение

Размер объекта `box` — 24 байта (три поля `double` по 8 байт). Размер объекта `extbox` — 32 байта (три унаследованных поля `double` плюс своё поле `thickness` — 8 байт).

Поля объекта располагаются в памяти последовательно. У объекта `extbox` сначала идут поля базового класса (`length`, `width`, `height`), затем поле наследника (`thickness`).

Для объекта `x` тип указателя — `box*`, поэтому при вызове `x->volume()` вызывается метод базового класса `box::volume()`, и объём считается без учёта толщины. Для объекта `y` тип указателя — `extbox*`, поэтому вызывается переопределённый метод `extbox::volume()` с учётом толщины.



### Задание 4 **(2)**

*Измените создание одного из объектов* **extbox** *так, чтобы он создавался в куче в куче через указатель на* **box**.
```
box *y = new extbox(10, 6, 3, 1);
```
*Найдите объемы коробок, используя метод* **volume**. *Проверьте, какие из методов были вызваны.*

*Как компилятор определяет из какого класса следует вызвать метод?*

*В отчет запишите выводы.*

## Код (box.hpp)

```cpp
#pragma once
#include <iostream>

class box {
protected:
    double length;
    double width;
    double height;
public:
    box(double len, double wid, double hei) :
        length(len), width(wid), height(hei) {
    }
    double volume();
    void addr();
    void print();
};

double box::volume() {
    return length*width*height;
}

void box::addr() {
    std::cout << "&length = " << &length << std::endl;
    std::cout << "&width = " << &width << std::endl;
    std::cout << "&height = " << &height << std::endl;
}

void box::print() {
    std::cout << "length = " << length << std::endl;
    std::cout << "width = " << width << std::endl;
    std::cout << "height = " << height << std::endl;
}
```

## Код (extbox.hpp)

```cpp
#pragma once
#include "box.hpp"

class extbox : public box {
private:
    double thickness;
public:
    extbox(double len, double wid, double hei, double thick) :
        box(len, wid, hei), thickness(thick) {
    }
    double volume();
    void addr();
    void print();
};

double extbox::volume() {
    return (length - 2*thickness) * (width - 2*thickness) * (height - 2*thickness);
}

void extbox::addr() {
    box::addr();
    std::cout << "&thick = " << &thickness << std::endl;
}

void extbox::print() {
    box::print();
    std::cout << "thick = " << thickness << std::endl;
}
```

## Код (main.cpp)

```cpp
#include "extbox.hpp"

int main() {
    box *x = new box(10, 8, 5);
    box *y = new extbox(10, 8, 5, 2);

    std::cout << "&x = " << x << " size = " << sizeof(*x) << std::endl;
    x->addr();

    std::cout << "&y = " << y << " size = " << sizeof(*y) << std::endl;
    y->addr();

    std::cout << "x->volume = " << x->volume() << std::endl;
    std::cout << "y->volume = " << y->volume() << std::endl;

    delete x;
    delete y;
    return 0;
}
```
![](04_1.png)


## Пояснение

Оба объекта созданы в куче через указатели типа `box*`. Для `x` выделяется объект `box`, для `y` — объект `extbox`, но указатель имеет тип `box*`.

Размер `sizeof(*x)` равен 24 байтам (объект `box`), размер `sizeof(*y)` также равен 24 байтам, потому что `sizeof` определяется статическим типом указателя (`box`), а не фактическим типом объекта в куче.

Метод `y->volume()` вызывает `box::volume()`, а не `extbox::volume()`, потому что методы не объявлены виртуальными. Компилятор определяет, какой метод вызвать, по статическому типу указателя: для `box*` всегда вызывается метод класса `box`. Объем для `y` считается без учета толщины.

Метод `y->addr()` также вызывает `box::addr()`, поэтому выводит только адреса полей базового класса.

При `delete y` вызывается деструктор `box`, так как деструктор не виртуальный (в данной работе деструкторы не определялись).



### Задание 5 **(2)**

*Измените класс* **box** *из предыдущего задания, сделав метод* **volume** *виртуальным.*

* *Проверьте, как изменились адреса объектов* **box** и **extbox** *и адреса их полей. 
Изменился ли размер объектов?*

* *Нарисуйте расположение полей объектов в памяти.*

* *Проверьте изменился ли вызываемый метод* **volume**.

*В отчет запишите выводы.*


## Код (box.hpp)

```cpp
#pragma once
#include <iostream>

class box {
protected:
    double length;
    double width;
    double height;
public:
    box(double len, double wid, double hei) :
        length(len), width(wid), height(hei) {
    }
    virtual double volume();
    virtual void addr();
    virtual void print();
};

double box::volume() {
    return length*width*height;
}

void box::addr() {
    std::cout << "&length = " << &length << std::endl;
    std::cout << "&width = " << &width << std::endl;
    std::cout << "&height = " << &height << std::endl;
}

void box::print() {
    std::cout << "length = " << length << std::endl;
    std::cout << "width = " << width << std::endl;
    std::cout << "height = " << height << std::endl;
}
```

## Код (extbox.hpp)

```cpp
#pragma once
#include "box.hpp"

class extbox : public box {
private:
    double thickness;
public:
    extbox(double len, double wid, double hei, double thick) :
        box(len, wid, hei), thickness(thick) {
    }
    double volume();
    void addr();
    void print();
};

double extbox::volume() {
    return (length - 2*thickness) * (width - 2*thickness) * (height - 2*thickness);
}

void extbox::addr() {
    box::addr();
    std::cout << "&thick = " << &thickness << std::endl;
}

void extbox::print() {
    box::print();
    std::cout << "thick = " << thickness << std::endl;
}
```

## Код (main.cpp)

```cpp
#include "extbox.hpp"

int main() {
    box *x = new box(10, 8, 5);
    box *y = new extbox(10, 8, 5, 2);

    std::cout << "&x = " << x << " size = " << sizeof(*x) << std::endl;
    x->addr();

    std::cout << "&y = " << y << " size = " << sizeof(*y) << std::endl;
    y->addr();

    std::cout << "x->volume = " << x->volume() << std::endl;
    std::cout << "y->volume = " << y->volume() << std::endl;

    delete x;
    delete y;
    return 0;
}
```
![](05_1.png)


## Расположение полей в памяти

![](05_2.jpg)


## Пояснение

Методы `volume`, `addr`, `print` в классе `box` объявлены виртуальными (`virtual`). В классе `extbox` они переопределены.

При наличии виртуальных функций в объект добавляется скрытый указатель на таблицу виртуальных функций (vptr), который занимает 8 байт. Поэтому размер объекта `box` увеличился с 24 до 32 байт (vptr + три double). Фактический объект `extbox` занимает 40 байт (vptr + четыре double), но `sizeof(*y)` выводит 32, потому что статический тип указателя `y` — `box*`, и `sizeof` вычисляется по статическому типу.

Адреса полей сместились: поля начинаются после vptr (смещение +8 байт от начала объекта). Адреса объектов в куче также изменились.

Вызов `y->volume()` теперь вызывает `extbox::volume()` через таблицу виртуальных функций, поэтому объём считается с учётом толщины (24, а не 400). Метод `y->addr()` вызывает `extbox::addr()` и выводит адрес `thickness`.




### Задание 6 **(3)**

*Напишите программу, в которой будет создаваться вектор из 8 объектов классов* **box** и **extbox**. 
*В векторе должны храниться указатели на объекты различных классов. Далее требуется упорядочить коробки
в векторе по возрастанию их объема.* *После сортировки программа должна выводить размеры коробок.*


## Код (box.hpp)

```cpp
#pragma once
#include <iostream>

class box {
protected:
    double length;
    double width;
    double height;
public:
    box(double len, double wid, double hei) :
        length(len), width(wid), height(hei) {
    }
    virtual double volume();
    virtual void addr();
    virtual void print();
    virtual ~box() {}
};

double box::volume() {
    return length*width*height;
}

void box::addr() {
    std::cout << "&length = " << &length << std::endl;
    std::cout << "&width = " << &width << std::endl;
    std::cout << "&height = " << &height << std::endl;
}

void box::print() {
    std::cout << "length = " << length << std::endl;
    std::cout << "width = " << width << std::endl;
    std::cout << "height = " << height << std::endl;
}
```

## Код (extbox.hpp)

```cpp
#pragma once
#include "box.hpp"

class extbox : public box {
private:
    double thickness;
public:
    extbox(double len, double wid, double hei, double thick) :
        box(len, wid, hei), thickness(thick) {
    }
    double volume();
    void addr();
    void print();
};

double extbox::volume() {
    return (length - 2*thickness) * (width - 2*thickness) * (height - 2*thickness);
}

void extbox::addr() {
    box::addr();
    std::cout << "&thick = " << &thickness << std::endl;
}

void extbox::print() {
    box::print();
    std::cout << "thick = " << thickness << std::endl;
}
```

## Код (main.cpp)

```cpp
#include <vector>
#include <algorithm>
#include "extbox.hpp"

bool cmp(box *a, box *b) {
    return a->volume() < b->volume();
}

int main() {
    std::vector<box*> v;

    v.push_back(new box(2, 2, 2));
    v.push_back(new extbox(10, 8, 5, 2));
    v.push_back(new box(3, 3, 3));
    v.push_back(new extbox(6, 6, 6, 1));
    v.push_back(new box(4, 4, 4));
    v.push_back(new extbox(5, 5, 5, 1));
    v.push_back(new box(1, 1, 1));
    v.push_back(new extbox(8, 8, 8, 2));

    std::sort(v.begin(), v.end(), cmp);

    std::cout << "Sorted boxes:" << std::endl;
    for (box *p : v) {
        p->print();
        std::cout << "volume = " << p->volume() << std::endl;
        std::cout << "size = " << sizeof(*p) << std::endl;
        std::cout << "---" << std::endl;
    }

    for (box *p : v) {
        delete p;
    }
    return 0;
}
```
![](06_1.png)


## Пояснение

Вектор `std::vector<box*>` хранит указатели на объекты классов `box` и `extbox`. Благодаря виртуальному методу `volume()` при вызове `p->volume()` определяется фактический тип объекта и вызывается соответствующий метод: для `extbox` объём считается с учётом толщины.

Сортировка выполняется `std::sort` с компаратором `cmp`, сравнивающим объёмы: `a->volume() < b->volume()`.

После сортировки выводятся размеры коробок (метод `print()`), объём (`volume()`) и размер объекта (`sizeof(*p)`) — всегда 32 байта, так как статический тип указателя `box*`.

При удалении объектов в конце вызывается виртуальный деструктор, поэтому корректно освобождаются объекты обоих классов.




### Задание 7 **(4)**

*Запишите класс* **contents** *с полями* **price** и
**fragility**. *Добавьте в класс инициализирующий конструктор и виртуальный метод* **delivery_price**. *Реализация 
метода может быть произвольной, но при этом она должна разумно следовать из названия.*
*Добавьте метод* **addr**, *работающий как в предыдущих заданиях*.

* *Создайте класс* **package**, *унаследовав его от классов* **extbox** и **contents**.
*Добавьте в класс инициализирующий конструктор.*
*Переопределите метод* **delivery_price**, *чтобы учесть размеры коробки.*
*Переопределите метод* **addr**, *чтобы он выводил все адреса полей посылки.*

* *Создайте объект класса* **package** *в куче и на стеке. Выведите адреса полей.
Найдите размер объекта. Нарисуйте расположение полей объекта в памяти.*

* *Создайте три указателя типа* **box**, **extbox**, **contents** *и присвойте им
указатель на созданный объект типа* **package**. *Выведите адреса, хранящиеся в указателях.*

* *Поясните, какие сложности могут возникнуть с реализацией множественного наследования в эффективном компилируемом языке, таком как С++*

*В отчет запишите выводы.*


## Код (box.hpp)

```cpp
#pragma once
#include <iostream>

class box {
protected:
    double length;
    double width;
    double height;
public:
    box(double len, double wid, double hei) :
        length(len), width(wid), height(hei) {
    }
    virtual double volume();
    virtual void addr();
    virtual void print();
    virtual ~box() {}
};

double box::volume() {
    return length*width*height;
}

void box::addr() {
    std::cout << "&length = " << &length << std::endl;
    std::cout << "&width = " << &width << std::endl;
    std::cout << "&height = " << &height << std::endl;
}

void box::print() {
    std::cout << "length = " << length << std::endl;
    std::cout << "width = " << width << std::endl;
    std::cout << "height = " << height << std::endl;
}
```

## Код (extbox.hpp)

```cpp
#pragma once
#include "box.hpp"

class extbox : public box {
private:
    double thickness;
public:
    extbox(double len, double wid, double hei, double thick) :
        box(len, wid, hei), thickness(thick) {
    }
    double volume();
    void addr();
    void print();
};

double extbox::volume() {
    return (length - 2*thickness) * (width - 2*thickness) * (height - 2*thickness);
}

void extbox::addr() {
    box::addr();
    std::cout << "&thick = " << &thickness << std::endl;
}

void extbox::print() {
    box::print();
    std::cout << "thick = " << thickness << std::endl;
}
```

## Код (contents.hpp)

```cpp
#pragma once
#include <iostream>

class contents {
protected:
    double price;
    double fragility;
public:
    contents(double p, double f) : price(p), fragility(f) {}
    virtual double delivery_price();
    virtual void addr();
    virtual ~contents() {}
};

double contents::delivery_price() {
    return price * fragility;
}

void contents::addr() {
    std::cout << "&price = " << &price << std::endl;
    std::cout << "&fragility = " << &fragility << std::endl;
}
```

## Код (package.hpp)

```cpp
#pragma once
#include "extbox.hpp"
#include "contents.hpp"

class package : public extbox, public contents {
public:
    package(double len, double wid, double hei, double thick,
            double p, double f) :
        extbox(len, wid, hei, thick), contents(p, f) {
    }
    double delivery_price();
    void addr();
};

double package::delivery_price() {
    return contents::delivery_price() + volume() * 0.1;
}

void package::addr() {
    extbox::addr();
    contents::addr();
}
```

## Код (main.cpp)

```cpp
#include "package.hpp"

int main() {
    package p_stack(10, 8, 5, 2, 100, 1.5);
    package *p_heap = new package(10, 8, 5, 2, 100, 1.5);

    std::cout << "--- stack package ---" << std::endl;
    std::cout << "&p_stack = " << &p_stack << std::endl;
    std::cout << "size = " << sizeof(p_stack) << std::endl;
    p_stack.addr();
    std::cout << "delivery_price = " << p_stack.delivery_price() << std::endl;

    std::cout << "--- heap package ---" << std::endl;
    std::cout << "&p_heap = " << p_heap << std::endl;
    std::cout << "size = " << sizeof(*p_heap) << std::endl;
    p_heap->addr();
    std::cout << "delivery_price = " << p_heap->delivery_price() << std::endl;

    box *b = p_heap;
    extbox *e = p_heap;
    contents *c = p_heap;

    std::cout << "box* = " << b << std::endl;
    std::cout << "extbox* = " << e << std::endl;
    std::cout << "contents* = " << c << std::endl;

    delete p_heap;
    return 0;
}
```
![](07_1.png)


## Расположение полей в памяти

![](07_2.jpg)


## Пояснение

Класс `contents` содержит поля `price` и `fragility`, виртуальный метод `delivery_price()` и метод `addr()`.

Класс `package` наследует `extbox` (а через него `box`) и `contents` — это множественное наследование. В конструкторе `package` вызываются конструкторы обоих базовых классов.

Метод `delivery_price()` переопределён: он учитывает стоимость содержимого (`contents::delivery_price()`) и объём коробки (`volume() * 0.1`).

Метод `addr()` переопределён: вызывает `extbox::addr()` и `contents::addr()`, выводя адреса всех полей посылки.

Размер объекта `package` — 64 байта: два указателя vptr (по 8 байт) и шесть полей `double` (48 байт).

При приведении указателя `package*` к `box*` и `extbox*` адрес совпадает с адресом объекта, так как `extbox` — первая база. При приведении к `contents*` адрес смещается на +40 байт, потому что `contents` — вторая база и расположена после первой.

Сложности множественного наследования в C++: необходимость хранения нескольких vptr (по одному на каждую полиморфную базу), смещение указателей при приведении типов, возможная неоднозначность при обращении к членам с одинаковыми именами из разных баз, «ромбовидное» наследование требует виртуального наследования.



### Задание 8 **(3)**

*Напишите программу, в которой объявите вектор из указателей типа* **box**. *Создайте несколько объектов разных типов*
**box**, **extbox**, **package** *и занесите указатели на них в вектор.
Напишите программу, которая найдет количество объектов каждого из типов в векторе.*

*В отчет запишите пояснения к работе программы.*

## Код (box.hpp)

```cpp
#pragma once
#include <iostream>

class box {
protected:
    double length;
    double width;
    double height;
public:
    box(double len, double wid, double hei) :
        length(len), width(wid), height(hei) {
    }
    virtual double volume();
    virtual void addr();
    virtual void print();
    virtual ~box() {}
};

double box::volume() {
    return length*width*height;
}

void box::addr() {
    std::cout << "&length = " << &length << std::endl;
    std::cout << "&width = " << &width << std::endl;
    std::cout << "&height = " << &height << std::endl;
}

void box::print() {
    std::cout << "length = " << length << std::endl;
    std::cout << "width = " << width << std::endl;
    std::cout << "height = " << height << std::endl;
}
```

## Код (extbox.hpp)

```cpp
#pragma once
#include "box.hpp"

class extbox : public box {
private:
    double thickness;
public:
    extbox(double len, double wid, double hei, double thick) :
        box(len, wid, hei), thickness(thick) {
    }
    double volume();
    void addr();
    void print();
};

double extbox::volume() {
    return (length - 2*thickness) * (width - 2*thickness) * (height - 2*thickness);
}

void extbox::addr() {
    box::addr();
    std::cout << "&thick = " << &thickness << std::endl;
}

void extbox::print() {
    box::print();
    std::cout << "thick = " << thickness << std::endl;
}
```

## Код (contents.hpp)

```cpp
#pragma once
#include <iostream>

class contents {
protected:
    double price;
    double fragility;
public:
    contents(double p, double f) : price(p), fragility(f) {}
    virtual double delivery_price();
    virtual void addr();
    virtual ~contents() {}
};

double contents::delivery_price() {
    return price * fragility;
}

void contents::addr() {
    std::cout << "&price = " << &price << std::endl;
    std::cout << "&fragility = " << &fragility << std::endl;
}
```

## Код (package.hpp)

```cpp
#pragma once
#include "extbox.hpp"
#include "contents.hpp"

class package : public extbox, public contents {
public:
    package(double len, double wid, double hei, double thick,
            double p, double f) :
        extbox(len, wid, hei, thick), contents(p, f) {
    }
    double delivery_price();
    void addr();
};

double package::delivery_price() {
    return contents::delivery_price() + volume() * 0.1;
}

void package::addr() {
    extbox::addr();
    contents::addr();
}
```

## Код (main.cpp)

```cpp
#include <vector>
#include <iostream>
#include "package.hpp"

int main() {
    std::vector<box*> v;

    v.push_back(new box(1, 1, 1));
    v.push_back(new box(2, 2, 2));
    v.push_back(new extbox(3, 3, 3, 1));
    v.push_back(new package(10, 8, 5, 2, 100, 1.5));
    v.push_back(new box(4, 4, 4));
    v.push_back(new extbox(5, 5, 5, 1));
    v.push_back(new package(6, 6, 6, 1, 50, 1.2));

    int count_box = 0;
    int count_extbox = 0;
    int count_package = 0;

    for (box *p : v) {
        if (dynamic_cast<package*>(p)) {
            count_package++;
        } else if (dynamic_cast<extbox*>(p)) {
            count_extbox++;
        } else {
            count_box++;
        }
    }

    std::cout << "box = " << count_box << std::endl;
    std::cout << "extbox = " << count_extbox << std::endl;
    std::cout << "package = " << count_package << std::endl;

    for (box *p : v) {
        delete p;
    }
    return 0;
}
```
![](08_1.png)


## Пояснение

Вектор `std::vector<box*>` хранит указатели на базовый класс `box`, но фактически в нём находятся объекты `box`, `extbox` и `package`.

Для определения фактического типа объекта используется оператор `dynamic_cast`. Он работает только с полиморфными классами (классами, имеющими хотя бы одну виртуальную функцию). В нашем случае в `box` есть виртуальные методы `volume`, `addr`, `print` и виртуальный деструктор.

Проверка идёт в порядке от наследника к предку: сначала проверяется `package`, так как `package` наследует `extbox`, и объект `package` также успешно приводится к `extbox*`. Затем проверяется `extbox`, а все оставшиеся объекты считаются `box`.

В результате в векторе: 3 объекта `box`, 2 объекта `extbox`, 2 объекта `package`.

При удалении объектов в конце вызывается виртуальный деструктор, поэтому корректно освобождаются объекты всех типов.





## Дополнительные задания

### Задание 1 **(2)**

*Напишите программу  в которой будет объявляться объект класса* **string**
*стандартной библиотеки. Выведите адрес самого объекта и первого символа этой строки.
Сравните адреса. Дайте объяснение полученным результатам.*

### Задание 2 **(5)**

*Перепишите программу из задания с множественным наследованием на Python.*

### Задание 3 **(6)**

*Напишите любой класс с тремя виртуальными функциями. Создайте объект этого класса
в куче через указатель. Запишите вызовы этих функций. Рассмотрите ассемблерный код и опишите, как
происходит процесс вызова этих функций.*

### Задание 4 **(6)**

*Напишите пример четырех классов с множественным наследованием, 
иллюстрирующий проблему ромба. Каждый из классов должен вводить новые поля. Выведите адреса полей,
адрес объекта, размер объекта и нарисуйте расположение полей в памяти.*

* *Поясните, какие сложности могут возникнуть с реализацией множественного наследования в эффективном компилируемом языке, таком как С++
в связи с проблемой ромба.*

### Задание 5 **(6)**

*Повторите выполнение предыдущего задания, сделав наследование виртуальным.*

### Задание 6 **(15)**

*С использованием примеров сравните объектные модели языков С++ и Java. Какую роль объектной модели в Java играют интерфейсы?
Как можно задавать аналогичные интерфейсам конструкции на С++? Запишите любой пример с нсколькими
интерфейсами на Java и перепишите этот пример на C++.*

### Задание 7 **(15)**

*Числовая последовательность – последовательность значений, причем значение каждого элемента зависит от 
одного или более предыдущих членов. Например, в арифметической прогрессии значение следующего элемента 
определяется путем сложения, а в геометрической – путем умножения. В любом случае 
в последовательности должен существовать способ определения первого (первых) членов последовательности, 
а также способ определения следующих элементов.*

*Арифметическая прогрессия задается первым элементом и шагом. Геометрическая – первым элементом 
и множителем. Последовательность Фибоначчи – двумя первыми элементами. Каждый следующий элемент
в последовательности Фибоначчи равен сумме двух предыдущих.*

*Запишите класс* **progression** *с конструктором и двумя методами* **first** и **next**.
*Запишите три дочерних класса для трех видов прогрессии так, чтобы функция* **main** при работе
трижды выводила следующие последовательности.*
```
1 3 5 7 9 11 13 15 17 19 21
1 2 4 8 16 32 64 128 256 512 1024
1 1 2 3 5 8 13 21 34 55 89
```
*Функция* **main** *должна выглядеть следующим образом. Менять ее нельзя.*
```
int main() {
    progression *p[3];
    p[0] = new arithmetic_progression(1, 2);
    p[1] = new geometric_progression(1, 2);
    p[2] = new fibonacci_progression(1, 1);
    for (int i = 0; i < 3; i++) {
        for (auto x: p) {
            std::cout << x->first();
            for (int j = 0; j < 10; j++) {
                std::cout << ' ' << x->next();
            }
            std::cout << std::endl;
        } 
    }
    for (int i = 0; i < 3; i++) {
        delete p[i];
    } 
    return 0;
}
```

### Задание 8 **(15)**

*Перепишите программу из предыдущего задания на Python.*

