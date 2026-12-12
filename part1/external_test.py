import ctypes
import random

lib = ctypes.CDLL("./libreverse.so")

solve_base = lib.solve_base
solve_mod = lib.solve_mod

solve_base.argtypes = [ctypes.c_uint32]
solve_base.restype = ctypes.c_uint32

solve_mod.argtypes = [ctypes.c_uint32]
solve_mod.restype = ctypes.c_uint32


def reference_reverse(value):
    result = 0
    for _ in range(32):
        result = (result << 1) | (value & 1)
        value >>= 1
    return result


tests = [
    0x00000000,
    0x00000001,
    0x00000002,
    0x00000003,
    0x0000000F,
    0x00000010,
    0x000000FF,
    0x00000100,
    0x0000FFFF,
    0x00010000,
    0x7FFFFFFF,
    0x80000000,
    0xFFFFFFFF,
    0xFFFF0000,
    0x0000FFFF,
    0xAAAAAAAA,
    0x55555555,
    0x12345678,
    0x87654321,
    0xDEADBEEF,
]

random.seed(42)
tests += [random.getrandbits(32) for _ in range(1000)]

for index, value in enumerate(tests, start=1):
    expected = reference_reverse(value)
    base_result = solve_base(value)
    mod_result = solve_mod(value)

    if base_result != expected or mod_result != expected:
        print(f"ОШИБКА в тесте {index}: вход=0x{value:08X}")
        print(f"Ожидалось: 0x{expected:08X}")
        print(f"solve_base: 0x{base_result:08X}")
        print(f"solve_mod:  0x{mod_result:08X}")
        raise SystemExit(1)

print(f"УСПЕХ: все {len(tests)} внешних тестов пройдены.")
print("solve_base и solve_mod совпали с независимым алгоритмом.")
