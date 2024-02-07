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

SUBDIRS = examples

EXTRA_DIST = gendocs_template

GENDOCS = MAKEINFO='$(MAKEINFO) $(AM_MAKEINFOFLAGS)'	\
	  $(top_srcdir)/build-aux/gendocs.sh
AM_GENDOCS_FLAGS = --source 'examples/*.texi'		\
		   --email $(PACKAGE_BUGREPORT)		\
		   -I $(srcdir)				\
		   --common '$(MAKEINFOFLAGS)'		\
		   --tex '-t @finalout --build=tidy'	\
--html '--css-ref=/libmu/mu.css -c TOP_NODE_UP_URL=/libmu/manual'\
		   $(PACKAGE) '$(PACKAGE_NAME)'

info_TEXINFOS = mu.texi
mu_TEXINFOS = gpl-3.0.texi fdl-1.3.texi $(EXAMPLE_TEXIS:%=examples/%)

SUFFIXES = .c .c.texi
.c.c.texi:
	cd examples && $(MAKE) $(AM_MAKEFLAGS) $(@:examples/%=%)

# Create the manual directory for putting on the webpage.
manual: $(info_TEXINFOS) $(mu_TEXINFOS) $(srcdir)/version.texi
	$(AM_V_GEN)$(GENDOCS) $(AM_GENDOCS_FLAGS) $(GENDOCS_FLAGS) -o $@ -s $<
clean-local:
	-rm -rf manual

web-manual-local: manual

# Generate output from the examples.
@EXAMPLE_RULES_DOC@

$(srcdir)/examples/run-example.sh.in: $(srcdir)/examples/run-example.as
	cd examples && $(MAKE) $(AM_MAKEFLAGS) $(@:examples/%=%)

uninstall-hook:
	if test -e $(docdir); then rmdir $(docdir); fi
