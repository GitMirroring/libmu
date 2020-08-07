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

include examples.mk

# These aren't built by default, but they're built by the 'examples'
# recursive target.
EXTRA_PROGRAMS = $(EXAMPLES)
CLEANFILES = $(EXAMPLES)

LDADD = $(top_builddir)/src/libmu.la

# In case the user tries to build examples before the source.
$(top_builddir)/src/libmu.la:
	cd $(top_builddir)/src && $(MAKE) $(AM_MAKEFLAGS)

# Build all examples.
examples-local: $(LDADD) $(EXAMPLES)

# Generate Texinfo files from the C source for the example programs
# (shamelessly stolen from GNU Libc (well most of the sed part
# anyway)). Use a suffix rule because implicit rules are a GNU
# extension.
SUFFIXES = .c.texi
.c.c.texi:
	$(AM_V_GEN)$(SED)					\
		-e '1,/^$$/d'					\
		-e 's,@,@@,g'					\
		-e 's,[{}],@&,g'				\
		-e 's,/\*\(@.*\)\*/,\1,g'			\
		-e 's/\(@[a-z][a-z]*\)@{\([^}]*\)@}/\1{\2}/g'	\
	    $< > $@.new
	$(AM_V_at)mv -f $@.new $@

# Generate output from the examples. Unfortunately, since implicit
# rules are a GNU extension, we have to use separate regular rules
# here. :-(
option-callback.output.texi: option-callback.run option-callback run-example.sh
	$(AM_V_GEN)./run-example.sh $< $@
option-ordered.output.texi: option-ordered.run option-ordered run-example.sh
	$(AM_V_GEN)./run-example.sh $< $@
option-help.output.texi: option-help.run option-help run-example.sh
	$(AM_V_GEN)./run-example.sh $< $@
option-enum.output.texi: option-enum.run option-enum run-example.sh
	$(AM_V_GEN)./run-example.sh $< $@
option-negatable.output.texi: option-negatable.run option-negatable run-example.sh
	$(AM_V_GEN)./run-example.sh $< $@
subopts.output.texi: subopts.run subopts run-example.sh
	$(AM_V_GEN)./run-example.sh $< $@
environ.output.texi: environ.run environ run-example.sh
	$(AM_V_GEN)./run-example.sh $< $@
format.output.texi: format.run format run-example.sh
	$(AM_V_GEN)./run-example.sh $< $@

EXTRA_DIST = run-example.as $(EXAMPLE_RUNS) mu

# Clean built Texinfo files.
MAINTAINERCLEANFILES = $(EXAMPLE_TEXIS)

# run-example.sh.in is usually built by ../../bootstrap.sh, but this
# is in case run-example.as is modified.
$(srcdir)/run-example.sh.in: $(srcdir)/run-example.as
	$(top_srcdir)/bootstrap.sh run-example

# TODO: Installation of examples. The following (commented out) works,
# but I don't want examples to be installed by default. It would be
# best to have a rule, 'install-examples', to install the examples and
# have the 'uninstall' rule uninstall the examples. Unfortunately, I'm
# not sure how to do that in a non-hacky way.

# examplesdir = $(docdir)/examples
# dist_examples_DATA = README $(EXAMPLE_CS)
