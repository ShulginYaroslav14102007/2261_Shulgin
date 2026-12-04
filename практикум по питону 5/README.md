# Решения: Практикум Python, часть 5

## 1 задание


```python
n, m = map(int, input().split())
a = list(map(float, input().split()))
for step in range(m):
    b = []
    b.append((2 * a[0] + a[1]) / 3)
    for i in range(1, n - 1):
        b.append((a[i - 1] + a[i] + a[i + 1]) / 3)
    b.append((2 * a[n - 1] + a[n - 2]) / 3)
    a = b
print(*a)
```

## 2 задание


```python
n = int(input())
numbers = list(map(int, input().split()))

pairs = []
for x in numbers:
    pairs.append((abs(x), x))
pairs.sort()

result = []
for p in pairs:
    result.append(p[1])
print(*result)
```

## 3 задание


```python
word = input().strip()
n = int(input())
replace = {}
for i in range(n):
    a = input().strip()
    b = input().strip()
    replace[a] = b

for i in range(1, len(word)):
    left = word[:i]
    right = word[i:]
    if left in replace and right in replace:
        print(replace[left] + replace[right])
        break
```

## 4 задание



```python
n, m = map(int, input().split())
matrix = []
for i in range(n):
    matrix.append(input().split())

for j in range(m):
    row = []
    for i in range(n):
        row.append(matrix[i][j])
    print(" ".join(row))
```

## 5 задание


```python
import sys
input = sys.stdin.readline

w, h, s = map(int, input().split())
n = int(input())

strips = []
for k in range(w // s + 1):
    strips.append([])

for i in range(n):
    x, y = map(float, input().split())
    k = int(x // s)
    if k % 2 == 0:
        strips[k].append((y, x))
    else:
        strips[k].append((-y, x))

total = 0
prev_x = None
prev_y = None
for k in range(len(strips)):
    strips[k].sort()
    for tree in strips[k]:
        y = tree[0]
        x = tree[1]
        if k % 2 == 1:
            y = -y
        if prev_x is not None:
            total += ((x - prev_x) ** 2 + (y - prev_y) ** 2) ** 0.5
        prev_x = x
        prev_y = y
print(total)
```
