import sys
import random
import string

TEST_COUNT = 8

def kv_generator():
    # "тесный" пул ключей -> дубликаты -> проверка стабильности
    if random.random() < 0.3:
        key = "A {:03d} A{}".format(random.randint(0, 9), random.choice("AB"))
    else:
        key = "{} {:03d} {}{}".format(
            random.choice(string.ascii_uppercase),
            random.randint(0, 999),
            random.choice(string.ascii_uppercase),
            random.choice(string.ascii_uppercase))
    r = random.random()
    if r < 0.05:
        value = 0
    elif r < 0.10:
        value = (1 << 64) - 1
    else:
        value = random.getrandbits(64)
    return key, value

def main():
    if len(sys.argv) != 2:
        print(f"Usage: {sys.argv[0]} <test directory>")
        sys.exit(1)
    test_dir = sys.argv[1]

    lines = [0]
    lines.extend([10 ** i for i in range(TEST_COUNT)])

    for enum, test_count in enumerate(range(1, TEST_COUNT + 1)):
        test = []
        line_count = lines[enum]
        for _ in range(line_count):
            key, value = kv_generator()
            test.append((key, value))

        test_name = "{}/{:02d}".format(test_dir, test_count)
        with open(f'{test_name}.t', 'w') as ftest:
            for key, value in test:
                ftest.write(f'{key}\t{value}\n')
                if random.random() < 0.02:   # пустые строки должны исчезнуть в ответе
                    ftest.write('\n')

        answer = sorted(test, key=lambda x: x[0])   # стабильная сортировка
        with open(f'{test_name}.a', 'w') as ftest:
            for key, value in answer:
                ftest.write(f'{key}\t{value}\n')

main()