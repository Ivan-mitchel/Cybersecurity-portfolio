#!/usr/bin/env python3
"""Smoke/regression test for AgriculturalIS. Usage: python tests/smoke_test.py PATH_TO_EXECUTABLE"""
from pathlib import Path
import subprocess
import sys
import tempfile


def run(exe: Path, cwd: Path, commands: str) -> str:
    result = subprocess.run(
        [str(exe)], input=commands, text=True, capture_output=True,
        cwd=cwd, timeout=15, check=False
    )
    if result.returncode != 0:
        raise AssertionError(
            f"Program returned {result.returncode}.\n{result.stdout}\n{result.stderr}"
        )
    return result.stdout + result.stderr


def require(output: str, text: str) -> None:
    if text not in output:
        raise AssertionError(f"Expected text not found: {text!r}\nOutput:\n{output}")


def main() -> int:
    if len(sys.argv) != 2:
        print("Usage: python tests/smoke_test.py PATH_TO_EXECUTABLE", file=sys.stderr)
        return 2
    exe = Path(sys.argv[1]).resolve()
    if not exe.is_file():
        print(f"Executable not found: {exe}", file=sys.stderr)
        return 2

    with tempfile.TemporaryDirectory(prefix="ais_smoke_") as temp:
        cwd = Path(temp)
        first = run(exe, cwd, """6
14
1
1
7
10
Тестовое поле
abc
5.5
Суглинок
7
1
Дубликат
1
Грунт
9
2
1
2
1
Вспашка
2026-02-30
1
9
2
1
2
1
Вспашка
2026-10-15
50
5
6
10
0
""")
        for expected in (
            "Не удалось загрузить сохранённые данные; загружен демонстрационный набор.",
            "Ожидаемый валовой сбор: 178.5 т.",
            "Ошибка: введите конечное число",
            "Поле с таким ID уже существует.",
            "Дата должна существовать и иметь формат ГГГГ-ММ-ДД.",
            "Обработанная площадь не может превышать площадь выбранного поля.",
            "Техника: 3", "Сотрудники: 2", "Поля: 2", "Культуры: 2", "Записи о работах: 1",
            "Данные успешно сохранены.",
        ):
            require(first, expected)

        # A normal restart must restore the saved set and its object counts.
        second = run(exe, cwd, "6\n0\n")
        require(second, "Сохранённые данные успешно загружены.")
        for expected in ("Техника: 3", "Сотрудники: 2", "Поля: 2", "Культуры: 2", "Записи о работах: 1"):
            require(second, expected)

        # Corrupt one file, start with the demo set, and request a manual load.
        # The failed load must not partially replace the currently active set.
        records_file = cwd / "data" / "work_records.txt"
        records_file.write_text("wrong|header\n1|bad\n", encoding="utf-8")
        third = run(exe, cwd, "11\n6\n0\n")
        require(third, "загружен демонстрационный набор.")
        require(third, "Ошибка загрузки:")
        for expected in ("Техника: 3", "Сотрудники: 2", "Поля: 1", "Культуры: 2", "Записи о работах: 1"):
            require(third, expected)

    print("PASS: startup/demo data, harvest calculation, invalid numeric input, duplicate ID,")
    print("      invalid calendar date, work-area constraint, save/reload, and failed-load safety.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
