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

# We can't use substituted variables for EXTRA_PROGRAMS, so we define
# EXAMPLES here. 'configure' also parses the definitions of
# EXAMPLES_OUT and EXAMPLES_NOOUT in order to generate rules and
# variables for building Texinfo files from examples.
EXAMPLES_OUT = option-callback option-ordered-callback	\
	       option-help option-enum option-negatable	\
	       negation-prefixes subopts environ format
EXAMPLES_NOOUT = option-callback-wrong option-ordered
EXAMPLES = $(EXAMPLES_OUT) $(EXAMPLES_NOOUT)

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

# Generate output from the examples.
@EXAMPLE_RULES_EXAMPLES@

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
