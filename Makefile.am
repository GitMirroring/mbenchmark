# Makefile.am --- Build configuration for MicroBenchmark.
#
# Copyright © 2023 Miguel Ángel Arruga Vivas <rosen644835@gmail.com>
#
# This file is part of MicroBenchmark.
#
# MicroBenchmark is free software; you can redistribute it and/or
# modify it under the terms of the GNU Lesser General Public License
# as published by the Free Software Foundation; either version 3 of
# the License, or (at your option) any later version.
#
# MicroBenchmark is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
# Lesser General Public License for more details.
#
# You should have received a copy of the GNU Lesser General Public
# License along with MicroBenchmark.  If not, see
# <http://www.gnu.org/licenses/>.
#
ACLOCAL_AMFLAGS = -I m4
SUBDIRS = po

include $(srcdir)/build-aux/maintainer.am
include $(srcdir)/doc/doc.am
include $(srcdir)/etc/extra.am
include $(srcdir)/include/headers.am
include $(srcdir)/lib/libraries.am
include $(srcdir)/po/common.am
include $(srcdir)/src/main.am
include $(srcdir)/tests/tests.am

if ENABLE_GUILE
include $(srcdir)/guile/binding.am
endif

# Local Variables:
# mode: makefile-automake
# End:
