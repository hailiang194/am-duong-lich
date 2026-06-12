#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include "am-duong-lich.h"

namespace py = pybind11;

PYBIND11_MODULE(am_duong_lich, m) {
    m.doc() = R"pbdoc(
        Vietnamese lunar calendar conversion.

        Returns a tuple of (lunar_day, lunar_month, lunar_year, is_leap_month).
    )pbdoc";

    m.def(
        "convertToLunarCalendar",
        &convertToLunarCalendar,
        py::arg("dd"),
        py::arg("mm"),
        py::arg("yyyy"),
        py::arg("timezone"),
        R"pbdoc(
            Convert a solar (Gregorian) date to the Vietnamese lunar calendar.

            Args:
                dd: Day of month (1-31).
                mm: Month (1-12).
                yyyy: Year.
                timezone: UTC offset in hours (e.g. 7.0 for Vietnam).

            Returns:
                tuple: (lunar_day, lunar_month, lunar_year, is_leap_month)
                       where is_leap_month is 0 or 1.
        )pbdoc");
}
