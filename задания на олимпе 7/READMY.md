### 1 задание

```
n = int(input())
temps = list(map(int, input().split()))

max_len = 0
cur_len = 0

for t in temps:
    if t > 0:
        cur_len += 1
        if cur_len > max_len:
            max_len = cur_len
    else:
        cur_len = 0

print(max_len)

```

### 2 задание

```
n, m = map(int, input().split())
a = list(range(1, n + 1))

for _ in range(m):
    i, j = map(int, input().split())
    a[i - 1], a[j - 1] = a[j - 1], a[i - 1]

print(*a)

```

### 3 задание

```
n, m = map(int, input().split())
path = list(map(int, input().split()))

adj = [[0] * n for _ in range(n)]

for k in range(m - 1):
    u = path[k] - 1
    v = path[k + 1] - 1
    adj[u][v] = 1
    adj[v][u] = 1

for row in adj:
    print(*row)

```

### 4 задание

```
n = int(input())
v = list(map(int, input().split()))

ans = 0
cur = v[0]

for x in v[1:]:
    if x < cur:
        cur = x
    ans += cur

print(ans)

```

### 5 задание

```
import sys

data = sys.stdin.read().split()
t = int(data[0])
ans = []

idx = 1
for _ in range(t):
    n = int(data[idx])
    m = int(data[idx + 1])
    idx += 2
    if n % 2 == 0 or m % 2 == 0:
        ans.append("1")
    else:
        ans.append("2")

sys.stdout.write("\n".join(ans) + "\n")

```