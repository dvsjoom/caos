import subprocess
import re

process = subprocess.Popen(
    ["make", "check"],
    stdout=subprocess.PIPE,
    stderr=subprocess.STDOUT,
    text=True
)

res = {}
current_dir = ""

for line in process.stdout:
    print(line, end="")

    if "Entering directory" in line:
        current_dir = re.search(r"'(.*?)'", line).group(1)
        res[current_dir] = []

    match = re.search(r"Test (\d+) finished with status (\d+)", line)

    if match and current_dir:
        test_num = int(match.group(1))
        status = int(match.group(2))

        res[current_dir].append({
            f"Test {test_num}": status
        })

process.wait()
wrong = 0
wrong_lst = []
print("\nРезультаты:")
for directory, tests in res.items():
    print(directory)
    for test in tests:
        if 1 in test.values():
            wrong+=1
            wrong_lst.append(directory)
        print(test)
print("Неправильных:",wrong)
print(wrong_lst)