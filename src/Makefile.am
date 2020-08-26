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

GEN_SAFE_DEFINES = $(top_srcdir)/build-aux/gen_safe_defines.pl

lib_LTLIBRARIES = libmu.la
libmu_la_SOURCES = compat.c compat.h format.c format.h		\
		   format-internal.h options.c options.h	\
		   options-internal.h safe.c safe.h safe_defs.h
libmu_la_LDFLAGS = -version-info $(VERSION_INFO) \
		   -export-symbols-regex '^_?mu_'
pkginclude_HEADERS = compat.h format.h options.h safe.h safe_defs.h

BUILT_SOURCES = safe_defs.h

gen_safe_defs_v = $(gen_safe_defs_v_@AM_V@)
gen_safe_defs_v_ = $(gen_safe_defs_v_@AM_DEFAULT_V@)
gen_safe_defs_v_0 = --quiet

safe_defs.h: safe.h $(GEN_SAFE_DEFINES)
	$(AM_V_GEN)$(PERL) $(GEN_SAFE_DEFINES) $(gen_safe_defs_v) $< $@

# Gnulib stuff
AM_CPPFLAGS = -I$(top_builddir)/lib -I$(top_srcdir)/lib
libmu_la_LIBADD = $(top_builddir)/lib/libgnu.la

# In case the user tries to build Mu before building Gnulib.
$(top_builddir)/lib/libgnu.la:
	cd $(top_builddir)/lib && $(MAKE) libgnu.la
