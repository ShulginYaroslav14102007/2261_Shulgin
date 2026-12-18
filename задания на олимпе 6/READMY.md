### 1 ÇÀÄÀÍÈÅ

```
n = int(input())
heights = list(map(int, input().split()))

for i in range(n):
    if heights[i] >= 270:
        print(f"Crash {i + 1}")
        break
else:
    print("No crash")

```
### 2 ÇÀÄÀÍÈÅ

```
n = int(input())
names = [input().strip() for _ in range(n)]

ans = []
for i in range(1, n - 1):
    if names[i - 1] == names[i + 1]:
        ans.append(i + 1)

if ans:
    print(*ans)
else:
    print(-1)

```
### 3 ÇÀÄÀÍÈÅ

```
import sys

data = sys.stdin.read().split()
n = int(data[0])
nums = map(int, data[1:n + 1])

max_val = -10**18
count = 0
ans = []

for x in nums:
    if x > max_val:
        max_val = x
        count = 1
    elif x == max_val:
        count += 1
    ans.append(f"{max_val} {count}")

sys.stdout.write(" ".join(ans) + "\n")

```
### 4 ÇÀÄÀ×À

```
import sys

data = sys.stdin.read().split()
n = int(data[0])
a = [0] + list(map(int, data[1:n + 1]))

path = []
curr = 1

while curr != 0:
    path.append(curr)
    curr = a[curr]

full_path = path + path[-2::-1]
print(*full_path)

```
### 5 ÇÀÄÀ×À

```
board = [input().strip() for _ in range(8)]

white_moves = 0
black_moves = 0

for r in range(8):
    for c in range(8):
        if board[r][c] == 'w':
            if r - 1 >= 0 and board[r - 1][c] == '.':
                white_moves += 1
                if r == 6 and board[r - 2][c] == '.':
                    white_moves += 1
            for dc in (-1, 1):
                if r - 1 >= 0 and 0 <= c + dc < 8 and board[r - 1][c + dc] == 'b':
                    white_moves += 1

        elif board[r][c] == 'b':
            if r + 1 < 8 and board[r + 1][c] == '.':
                black_moves += 1
                if r == 1 and board[r + 2][c] == '.':
                    black_moves += 1
            for dc in (-1, 1):
                if r + 1 < 8 and 0 <= c + dc < 8 and board[r + 1][c + dc] == 'w':
                    black_moves += 1

print(white_moves, black_moves)

```