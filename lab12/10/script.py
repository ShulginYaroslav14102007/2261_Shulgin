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