# test-lunar

Sample project for converting Gregorian (solar) dates to the Vietnamese lunar calendar using the [`am-duong-lich`](https://github.com/hailiang194/am-duong-lich) library.

## Requirements

- **Python 3.12** (required — the package ships as a native extension built for CPython 3.12)
- **Windows** (for the prebuilt binary workflow below) or a C++ toolchain if building from source
- **Git** (only if installing from source)

To build from source on Windows you also need:

- [CMake](https://cmake.org/download/) (on `PATH`)
- [Visual Studio Build Tools](https://visualstudio.microsoft.com/visual-cpp-build-tools/) with the **Desktop development with C++** workload

Check installed Python versions:

```bash
py -0p
```

## Installation

### 1. Create a virtual environment with Python 3.12

Do **not** use Python 3.10 or another version — the `am_duong_lich` extension is compiled for Python 3.12 only.

```bash
py -3.12 -m venv .venv
```

### 2. Activate the virtual environment

**Command Prompt**

```bat
.venv\Scripts\activate.bat
```

**PowerShell**

```powershell
.venv\Scripts\Activate.ps1
```

**Git Bash**

```bash
source .venv/Scripts/activate
```

### 3. Install `am-duong-lich`

#### Option A — Build from source (recommended)

With CMake and MSVC installed:

```bash
python -m pip install --upgrade pip
pip install git+https://github.com/hailiang194/am-duong-lich.git
```

#### Option B — Use a prebuilt wheel

If you have a prebuilt Windows wheel (for example `am_duong_lich.cp312-win_amd64.pyd`), copy it into the virtual environment:

```bash
copy am_duong_lich.cp312-win_amd64.pyd .venv\Lib\site-packages\
```

The filename must match your Python version (`cp312` = Python 3.12).

### 4. Verify the installation

```bash
python -c "import am_duong_lich; print(am_duong_lich.convertToLunarCalendar(7, 6, 2022, 7.0))"
```

Expected output:

```text
[9, 5, 2022, 0]
```

Meaning: 7 June 2022 (solar) → day 9, month 5, year 2022 (lunar), not a leap month.

## Run

Always use the virtual environment’s Python:

```bash
python main.py
```

Or without activating the venv:

```bash
.venv\Scripts\python main.py
```

## Usage

```python
import am_duong_lich

lunar_day, lunar_month, lunar_year, is_leap = am_duong_lich.convertToLunarCalendar(
    7,    # day
    6,    # month
    2022, # year
    7.0,  # UTC offset (7.0 for Vietnam)
)

print(lunar_day, lunar_month, lunar_year, is_leap)
```

| Return value   | Meaning                          |
| -------------- | -------------------------------- |
| `lunar_day`    | Day of the lunar month (1–30)    |
| `lunar_month`  | Lunar month (1–12)               |
| `lunar_year`   | Lunar year                       |
| `is_leap`      | `1` if leap month, otherwise `0` |

## Troubleshooting

### `ModuleNotFoundError: No module named 'am_duong_lich'`

1. **Virtual environment not activated** — System Python does not include this package. Run with `.venv\Scripts\python` or activate `.venv` first.
2. **Wrong Python version** — The venv must be created with Python 3.12 (`py -3.12 -m venv .venv`). A `cp312` extension cannot be loaded by Python 3.10.
3. **Package not installed** — Repeat step 4 above and run the verify command.

### Build fails with `error: [WinError 2] The system cannot find the file specified`

CMake or MSVC is missing or not on `PATH`. Install Visual Studio Build Tools and CMake, then open a new terminal and retry the pip install.

## References

- [am-duong-lich on GitHub](https://github.com/hailiang194/am-duong-lich)
- [Hồ Ngọc Đức — Vietnamese lunar calendar algorithm](https://www.informatik.uni-leipzig.de/~duc/amlich/)
