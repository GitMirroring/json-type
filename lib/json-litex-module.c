// Copyright (C) 2016, 2017, 2018, 2019, 2020, 2021  Stefan Vargyas
// 
// This file is part of Json-Type.
// 
// Json-Type is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
// 
// Json-Type is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
// 
// You should have received a copy of the GNU General Public License
// along with Json-Type.  If not, see <http://www.gnu.org/licenses/>.

#include "config.h"

#ifdef CONFIG_DYNAMIC_LINKER
#include <stdio.h>
#include <unistd.h>
#endif

#include "json.h"
#define   JSON_LITEX_MODULE
#include "json-litex.h"
#include "int-traits.h"
#include "common.h"

#define MODULE_MAKE_NAME_(n, s) n ## _ ## s
#define MODULE_MAKE_NAME(n, s)  MODULE_MAKE_NAME_(n, s)

#define MODULE_LITEX_DEF         MODULE_MAKE_NAME(MODULE_LITEX, litex_def)
#define MODULE_LITEX_GET_DEF     MODULE_MAKE_NAME(MODULE_LITEX, litex_get_def)
#define MODULE_LITEX_GET_VERSION MODULE_MAKE_NAME(MODULE_LITEX, litex_get_version)
#define MODULE_INTERP            MODULE_MAKE_NAME(MODULE, interp)
#define MODULE_MAIN              MODULE_MAKE_NAME(MODULE, main)

#include MODULE_DEF

JSON_API size_t MODULE_LITEX_GET_VERSION(void)
{
    return JSON_LITEX_VERSION;
}

JSON_API const struct json_litex_def_t*
    MODULE_LITEX_GET_DEF(void)
{
    return &MODULE_LITEX_DEF;
}

#ifdef CONFIG_DYNAMIC_LINKER

JSON_API const char MODULE_INTERP[]
    __attribute__((section(".interp"))) =
    CONFIG_DYNAMIC_LINKER;

void MODULE_MAIN(void)
    NORETURN;

void MODULE_MAIN(void)
{
    struct json_lib_version_t v;

    v = json_lib_version(
        JSON_LITEX_VERSION);
    fprintf(stdout,
        STRINGIFY(PROGRAM)
        ": litex library version: %d.%d.%d\n",
        v.major, v.minor, v.patch);
    fflush(stdout);

    _exit(0);
}

#endif


