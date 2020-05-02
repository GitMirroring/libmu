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

# Examples used in the Texinfo file
EXAMPLES = examples/option-callback.c \
	   examples/option-callback-wrong.c \
	   examples/option-ordered.c \
	   examples/option-help.c \
	   examples/subopts.c \
	   examples/environ.c \
	   examples/format.c

EXTRA_DIST = $(EXAMPLES)
BUILT_SOURCES = $(EXAMPLES:%=%.texi)

# You only need sed to build these, so they should be cleaned by
# default.
CLEANFILES = $(BUILT_SOURCES)

info_TEXINFOS = mu.texi
mu_TEXINFOS = gpl-3.0.texi fdl-1.3.texi $(BUILT_SOURCES)

# Generate Texinfo files from the C source for the example programs
# (shamelessly stolen from GNU Libc (well most of the sed part
# anyway)). Use a suffix rule because implicit rules are a GNU
# extension.
SUFFIXES = .c.texi
.c.c.texi: examples
# Ensure that the 'examples' directory exists (it might not for VPATH
# builds).
	$(MKDIR_P) examples
	$(SED) -e '1,/^$$/d'					\
	       -e 's,@,@@,g'					\
	       -e 's,[{}],@&,g'					\
	       -e 's,/\*\(@.*\)\*/,\1,g'			\
	       -e 's/\(@[a-z][a-z]*\)@{\([^}]*\)@}/\1{\2}/g'	\
	    $< > $@.new
	mv -f $@.new $@

# TODO: Installation of examples. The following (commented out) works,
# but I don't want examples to be installed by default. It would be
# best to have a rule, 'install-examples', to install the examples and
# have the 'uninstall' rule uninstall the examples. Unfortunately, I'm
# not sure how to do that in a non-hacky way.

# examplesdir = $(docdir)/examples
# dist_examples_DATA = examples/README $(EXAMPLES)
