import sys
from datetime import datetime

import am_duong_lich

if sys.platform == "win32":
    sys.stdout.reconfigure(encoding="utf-8")

VIETNAM_UTC_OFFSET = 7.0


def solar_to_lunar(day: int, month: int, year: int, timezone: float = VIETNAM_UTC_OFFSET):
    lunar_day, lunar_month, lunar_year, is_leap = am_duong_lich.convertToLunarCalendar(
        day, month, year, timezone
    )
    return lunar_day, lunar_month, lunar_year, bool(is_leap)


def main():
    today = datetime.now()
    lunar_day, lunar_month, lunar_year, is_leap = solar_to_lunar(
        today.day, today.month, today.year
    )

    leap_label = " (leap)" if is_leap else ""
    print(f"Today (Julian day): {today.day:02d}/{today.month:02d}/{today.year}")
    print(f"Lunar day: {lunar_day:02d}/{lunar_month:02d}/{lunar_year}{leap_label}")


if __name__ == "__main__":
    main()
