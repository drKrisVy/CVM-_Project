import time

start = time.perf_counter()

i = 0
sum_val = 0
while i < 1000000:
    heavy_math = 10 * 10 * 10 * 10 * 10
    sum_val = sum_val + i
    i = i + 1

end = time.perf_counter()
print(f"Final Sum: {sum_val}")
print(f"[Python Execution Time: {(end - start) * 1000:.2f}ms]")