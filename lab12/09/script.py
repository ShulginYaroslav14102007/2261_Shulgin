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