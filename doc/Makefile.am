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

include examples/examples.mk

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

# Unfortunately, since implicit rules are a GNU extension, we have to
# use separate regular rules here. :-( We depend on the *.c files and
# run-example.sh.in, because we wan't to avoid rebuilding these if we
# don't need to. Since run-example.sh is produced by configure, if we
# depended on that, we would rebuild these every time we are
# configured, which is not what we want. So depend on
# run-example.sh.in instead.
examples/option-callback.output.texi: examples/option-callback.run examples/option-callback.c examples/run-example.sh.in
	cd examples && $(MAKE) $(AM_MAKEFLAGS) $(@:examples/%=%)
examples/option-ordered.output.texi: examples/option-ordered.run examples/option-ordered.c examples/run-example.sh.in
	cd examples && $(MAKE) $(AM_MAKEFLAGS) $(@:examples/%=%)
examples/option-help.output.texi: examples/option-help.run examples/option-help.c examples/run-example.sh.in
	cd examples && $(MAKE) $(AM_MAKEFLAGS) $(@:examples/%=%)
examples/option-enum.output.texi: examples/option-enum.run examples/option-enum.c examples/run-example.sh.in
	cd examples && $(MAKE) $(AM_MAKEFLAGS) $(@:examples/%=%)
examples/option-negatable.output.texi: examples/option-negatable.run examples/option-negatable.c examples/run-example.sh.in
	cd examples && $(MAKE) $(AM_MAKEFLAGS) $(@:examples/%=%)
examples/subopts.output.texi: examples/subopts.run examples/subopts.c examples/run-example.sh.in
	cd examples && $(MAKE) $(AM_MAKEFLAGS) $(@:examples/%=%)
examples/environ.output.texi: examples/environ.run examples/environ.c examples/run-example.sh.in
	cd examples && $(MAKE) $(AM_MAKEFLAGS) $(@:examples/%=%)
examples/format.output.texi: examples/format.run examples/format.c examples/run-example.sh.in
	cd examples && $(MAKE) $(AM_MAKEFLAGS) $(@:examples/%=%)
