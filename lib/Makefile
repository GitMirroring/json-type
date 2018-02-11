# Copyright (C) 2016, 2017, 2018  Stefan Vargyas
# 
# This file is part of Json-Type.
# 
# Json-Type is free software: you can redistribute it and/or modify
# it under the terms of the GNU General Public License as published by
# the Free Software Foundation, either version 3 of the License, or
# (at your option) any later version.
# 
# Json-Type is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
# GNU General Public License for more details.
# 
# You should have received a copy of the GNU General Public License
# along with Json-Type.  If not, see <http://www.gnu.org/licenses/>.

.PHONY: default clean allclean all depend

default:: all

GCC := gcc
GCC_STD := gnu99
CFLAGS := -Wall -Wextra \
          -std=${GCC_STD} -g -I. -I.. \
          -fPIC -fvisibility=hidden \
          -DPROGRAM=json.so
LDFLAGS := -Wl,-L${LD_LIBRARY_PATH} \
           -Wl,--rpath-link=${LD_LIBRARY_PATH} \
           -Wl,--export-dynamic -pie
MKFLAGS := --no-print-directory SILENT=yes
LIBS := -ldl

EXCP := json-type-module.c \
        test-common.c \
        test-trie.c \
        test-gen.c
SRCS := $(filter-out ${EXCP}, $(wildcard *.c))
OBJS := $(patsubst %.c, %.o, ${SRCS})
BIN  := json.so

ifdef OPT
ifeq ($(filter ${OPT}, 0 1 2 3 4),)
$(error invalid OPT=${OPT})
endif
endif

ifdef OPT
CFLAGS += -O${OPT}
endif

ifeq (${32BIT},yes)
CFLAGS += -m32
LDFLAGS += -m32
endif

JSON_DEBUG = $(shell \
	sed -nr '/^\s*\#\s*define\s+JSON_DEBUG\s*$$/{s//yes/;p;q}' json.h)

ifeq (${JSON_DEBUG},yes)
CFLAGS += -DJSON_DEBUG
endif

ifdef SANITIZE
CFLAGS += -fsanitize=${SANITIZE}
LDFLAGS += -fsanitize=${SANITIZE}
LIBS += -lubsan
endif

# dependency rules

ifeq (.depend, $(wildcard .depend))
include .depend
endif

ifeq (.depend-test-trie, $(wildcard .depend-test-trie))
include .depend-test-trie
endif

ifeq (.depend-test-gen, $(wildcard .depend-test-gen))
include .depend-test-gen
endif

ifeq (.depend-bit-set, $(wildcard .depend-bit-set))
include .depend-bit-set
endif

${BIN}: ${OBJS}

default all:: test-trie test-gen

# building rules

%.o: %.c
	${GCC} ${CFLAGS} -c $< -o $@ 

${BIN}: %.so: %.o
	${GCC} ${LDFLAGS} ${LIBS} $^ -o $@

# main targets

test-trie test-gen:
	@${MAKE} ${MKFLAGS} -f $@.mk

bit-set:
	@${MAKE} ${MKFLAGS} -f bit-set.mk $@

depend clean allclean::
	@${MAKE} ${MKFLAGS} -f test-trie.mk $@
	@${MAKE} ${MKFLAGS} -f test-gen.mk $@
	@${MAKE} ${MKFLAGS} -f bit-set.mk $@

depend::
	${GCC} ${CFLAGS} -c ${SRCS} -MM > .depend

all:: ${BIN}

clean::
	rm -f *.o

allclean:: clean
	rm -f *~ ${BIN}


