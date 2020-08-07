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

EXTRA_DIST = m4/gnulib-cache.m4 bootstrap.sh			\
	     build-aux/gendocs.sh build-aux/gen_safe_defines.pl

# Generate ChangeLog from git history
@GENERATE_CHANGELOG_RULES@
CHANGELOG_GIT_FLAGS = --pretty=format:'%as  %an  <%ae>%n%n%B' \
		      --stat=70 -M -C --no-color --no-decorate
dist-hook: dist-ChangeLog

# Run 'distcheck' and 'gitcheck' with '--enable-Werror' passed to
# 'configure' by default. The user can still override it by putting
# '--disable-Werror' in DISTCHECK_CONFIGURE_FLAGS.
AM_DISTCHECK_CONFIGURE_FLAGS=--enable-Werror

# 'gitcheck' is like distcheck, except it runs 'distcheck' from a
# directory freshly bootstrapped from git.
gitcheck:
	-chmod -R a+w mu-git
	-rm -rf mu-git
	$(GIT) clone . mu-git
# Copy uncommitted changes as well. Copy to `dirname "mu-git/$$file"`
# rather than simply "mu-git/$$file" in order to copy symbolic links
# properly.
	for file in `$(GIT) ls-tree -r --name-only HEAD`; do		\
	    cp -fP "$$file" "`dirname "mu-git/$$file"`/" || exit;	\
	done
	mu-git/bootstrap.sh --configure='$(AM_DISTCHECK_CONFIGURE_FLAGS) $(DISTCHECK_CONFIGURE_FLAGS) $(GITCHECK_CONFIGURE_FLAGS)'
	cd mu-git && $(MAKE) $(AM_MAKEFLAGS) DISTCHECK_CONFIGURE_FLAGS='$(DISTCHECK_CONFIGURE_FLAGS)' examples distcheck
	mv -f mu-git/$(distdir).tar.* ./
	rm -rf mu-git
.PHONY: gitcheck
