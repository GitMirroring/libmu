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

ACLOCAL_AMFLAGS = -I m4

SUBDIRS = lib src doc tests

EXTRA_DIST = m4/gnulib-cache.m4 bootstrap.sh

# Generate ChangeLog from git history
@GENERATE_CHANGELOG_RULES@
CHANGELOG_GIT_FLAGS = --pretty=format:'%as  %an  <%ae>%n%n%B' \
		      --stat=70 -M -C --no-color --no-decorate
dist-hook: dist-ChangeLog

# 'gitcheck' is like distcheck, except it runs 'distcheck' from a
# directory freshly bootstrapped from git.
gitcheck:
	-rm -rf mu-git
	$(GIT) clone . mu-git
# Copy uncommitted changes as well.
	for file in `$(GIT) ls-tree -r --name-only HEAD`; do	\
	    test -d "$$file" || cp -f "$$file" "mu-git/$$file";	\
	done
	mu-git/bootstrap.sh -c
	cd mu-git && $(MAKE) $(AM_MAKEFLAGS) distcheck
	mv -f mu-git/$(PACKAGE_TARNAME)-$(PACKAGE_VERSION).tar.* ./
	rm -rf mu-git
.PHONY: gitcheck
