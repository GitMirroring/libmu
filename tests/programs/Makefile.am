######################################################################
# Mu (Miscellaneous Utilities) is a general convenience library.     #
# Copyright (C) 2020  Asher Gordon <AsDaGo@posteo.net>               #
#                                                                    #
# This file is part of Mu.                                           #
#                                                                    #
# Mu is free software: you can redistribute it and/or modify it      #
# under the terms of the GNU General Public License as published by  #
# the Free Software Foundation, either version 3 of the License, or  #
# (at your option) any later version.                                #
#                                                                    #
# Mu is distributed in the hope that it will be useful, but WITHOUT  #
# ANY WARRANTY; without even the implied warranty of MERCHANTABILITY #
# or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public   #
# License for more details.                                          #
#                                                                    #
# You should have received a copy of the GNU General Public License  #
# along with Mu.  If not, see <https://www.gnu.org/licenses/>.       #
######################################################################

EXTRA_PROGRAMS = options format safety compat
CLEANFILES = $(EXTRA_PROGRAMS)

options_SOURCES = options.c test.c test.h
format_SOURCES = format.c test.c test.h
safety_SOURCES = safety.c test.c test.h
compat_SOURCES = compat.c test.c test.h

# Make sure we can include the Mu headers.
AM_CPPFLAGS = -I$(top_srcdir)/src

LDADD = $(top_builddir)/src/libmu.la

# Build the test programs for the testsuite. The
# {install,}check-no-valgrind rules are always built, even for
# {install,}check-valgrind. That's because {install,}check-valgrind
# just calls 'make {install,}check-no-valgrind' with the appropriate
# variables set up.
check-no-valgrind-local: $(EXTRA_PROGRAMS)
installcheck-no-valgrind-local: $(EXTRA_PROGRAMS)
